// doomsfx_core.sv - DOOM CD32X's sound-effects core (fpga/doomsfx): six voices from the second PSRAM, a one-pole
// low-pass each, left / right volume, a reverb line in block RAM; 16-bit stereo, a sample per `tick` (44,100 Hz).
// The definition is model/doomsfx.c: every sample the same, word for word (sim/). Commands are console READS of
// cart 0x3FFC00 + 2b (the byte b); 0x3FFE00 + 2k reads status word k (doomsfx.h).
//
// MIT licence. DOOM CD32X, 2026.

module doomsfx_core(
    input             clk,
    input             rst,
    input             tick,          // one clock a sample (krikzz's dac_controller next_sample)
    // the console's bus
    input      [23:0] addr,
    input             ce_lo_n,
    input             oe_n,
    output            area_rd,       // the console reads the status words: answer with q
    output reg [15:0] q,
    // the second PSRAM (byte address in the chip; cart 0x800000 = 0)
    output reg [22:0] r_addr,
    output reg        r_oe,
    input      [15:0] rom1_do,
    // the sound
    output reg signed [15:0] snd_l,
    output reg signed [15:0] snd_r
);
    localparam [15:0] KIT = 16'h0002;
    localparam NV = 6;

//************************************************************************************* the console's reads
    wire win     = !ce_lo_n & addr[21:10] == 12'hFFF;       // 0x3FFC00-0x3FFFFF
    wire win_rd  = win & !oe_n;
    assign area_rd = win_rd & addr[9];
    reg [3:0] cst;
    wire cmd_edge = cst[2:0] == 3'b011;
    always @(posedge clk) cst <= {cst[2:0], win_rd & !addr[9]};

//************************************************************************************* the status
    reg  [15:0] n_cmds, n_bad, n_ticks, count;
    reg  [7:0]  lastop;
    reg  [NV-1:0] v_on, v_look;
    always @(posedge clk)
        case (addr[3:1])
        3'd0: q <= 16'h5346;
        3'd1: q <= KIT;
        3'd2: q <= {10'd0, v_on | v_look};
        3'd3: q <= n_cmds;
        3'd4: q <= n_bad;
        3'd5: q <= n_ticks;
        3'd6: q <= {8'd0, lastop};
        default: q <= count;
        endcase

//************************************************************************************* the parser -> a 4-deep queue
    reg [7:0]  p_op;
    reg [2:0]  p_need, p_got;
    reg [6:0]  p_a [0:6];
    reg [62:0] fifo [0:3];              // op (8) + 7 x 7 bits = 57; kept 63
    reg [1:0]  f_wr, f_rd;
    reg [2:0]  f_n;
    wire [7:0] b = addr[8:1];
    function [2:0] nargs(input [7:0] op);
        case (op[7:4])
        4'h8: nargs = 3'd7;
        4'h9: nargs = 3'd6;
        4'hB: nargs = 3'd2;
        default: nargs = 3'd0;
        endcase
    endfunction
    wire op_ok = b[7:4] == 4'h8 || b[7:4] == 4'h9 || b[7:4] == 4'hA || b[7:4] == 4'hB || b[7:4] == 4'hC;
    reg        push;
    reg [62:0] push_w;
    wire       pop;
    reg n_bad_inc;                      // (from the sequencer: a voice number of 6-15 in a command)
    always @(posedge clk)
    if (rst) begin
        p_need <= 0; p_got <= 0; n_bad <= 0; push <= 0;
    end else begin : parse
        reg [1:0] inc;
        inc = {1'b0, n_bad_inc};
        push <= 1'b0;
        if (cmd_edge) begin
            if (b[7]) begin
                if (p_need != 0) inc = inc + 1'd1;
                p_need <= 0;
                if (!op_ok) inc = inc + 1'd1;
                else begin
                    p_op <= b; p_got <= 0;
                    if (nargs(b) == 0) begin push <= 1'b1; push_w <= {b, 55'd0}; end
                    else p_need <= nargs(b);
                end
            end else if (p_need == 0) inc = inc + 1'd1;
            else begin
                p_a[p_got] <= b[6:0];
                p_got <= p_got + 1'd1;
                if (p_got + 1'd1 == p_need) begin
                    p_need <= 0; push <= 1'b1;
                    push_w <= {p_op,
                               p_got == 3'd0 ? b[6:0] : p_a[0],
                               p_got == 3'd1 ? b[6:0] : p_a[1],
                               p_got == 3'd2 ? b[6:0] : p_a[2],
                               p_got == 3'd3 ? b[6:0] : p_a[3],
                               p_got == 3'd4 ? b[6:0] : p_a[4],
                               p_got == 3'd5 ? b[6:0] : p_a[5],
                               p_got == 3'd6 ? b[6:0] : p_a[6], 6'd0};
                end
            end
        end
        n_bad <= n_bad + inc;
    end
    always @(posedge clk)
    if (rst) begin f_wr <= 0; f_rd <= 0; f_n <= 0; end
    else begin
        if (push && f_n != 3'd4) begin fifo[f_wr] <= push_w; f_wr <= f_wr + 1'd1; end
        if (pop) f_rd <= f_rd + 1'd1;
        f_n <= f_n + (push && f_n != 3'd4) - pop;
    end

//************************************************************************************* the voices
    reg [6:0]  v_id [0:NV-1], v_vl [0:NV-1], v_vr [0:NV-1], v_mu [0:NV-1], v_se [0:NV-1];
    reg [13:0] v_pi [0:NV-1];
    reg [31:0] v_start [0:NV-1], v_len [0:NV-1], v_pos [0:NV-1];
    reg signed [17:0] v_y [0:NV-1];
    reg [6:0]  room, mix;

//************************************************************************************* the reverb line (block RAM)
    reg  [15:0] line [0:16383];
    reg  [13:0] l_a;
    reg  [15:0] l_q, l_d;
    reg         l_we;
    always @(posedge clk) begin
        if (l_we) line[l_a] <= l_d;
        l_q <= line[l_a];
    end
    reg [13:0] w;

//************************************************************************************* the sequencer
    localparam S_IDLE = 0, S_CMD = 1, S_V = 2, S_LOOK = 3, S_S0 = 4, S_S1 = 5, S_MIX1 = 6, S_MIX2 = 7, S_NEXT = 8,
               S_TL = 9, S_TR = 10, S_TR2 = 11, S_OUT = 12, S_RD = 13;
    reg [3:0]  st, ret;
    reg [2:0]  vi;
    reg [2:0]  lk;                      // the lookup's word
    reg [2:0]  rcnt;
    reg [15:0] rq;
    reg        pend_tick;
    reg signed [31:0] accl, accr, send;
    reg signed [16:0] s0, s1;
    reg signed [17:0] x;
    reg signed [15:0] tl, tr;
    reg [15:0] magic;
    reg [31:0] tmp;
    reg [62:0] cw;
    assign pop = st == S_IDLE && f_n != 0 && !pend_tick;

    function signed [15:0] clamp16(input signed [31:0] v);
        clamp16 = v > 32767 ? 16'sd32767 : v < -32768 ? -16'sd32768 : v[15:0];
    endfunction

    wire [31:0] idx = v_pos[vi] >> 16;
    wire [7:0]  fr  = v_pos[vi][15:8];
    wire [31:0] d1  = 32'd2048 + 32'd56 * room;
    wire [31:0] d2  = (d1 * 3) >> 2;

    // a PSRAM read: r_addr, r_oe for 6 clocks, the word in rq (OutRun's orfx: 6 clocks at 50 MHz)
    task automatic psram(input [31:0] word, input [3:0] back);
        r_addr <= {word[21:0], 1'b0}; r_oe <= 1'b1; rcnt <= 0; ret <= back; st <= S_RD;
    endtask

    integer i;
    always @(posedge clk)
    if (rst) begin
        st <= S_IDLE; r_oe <= 0; l_we <= 0; pend_tick <= 0; v_on <= 0; v_look <= 0; room <= 0; mix <= 0; w <= 0;
        n_cmds <= 0; n_ticks <= 0; count <= 0; lastop <= 0; snd_l <= 0; snd_r <= 0;
    end else begin
        l_we <= 1'b0; n_bad_inc <= 1'b0;
        if (tick) pend_tick <= 1'b1;
        case (st)
        S_IDLE:
            if (f_n != 0 && !pend_tick) begin cw <= fifo[f_rd]; st <= S_CMD; end
            else if (pend_tick) begin
                pend_tick <= tick; n_ticks <= n_ticks + 1'd1;
                accl <= 0; accr <= 0; send <= 0; vi <= 0; st <= S_V;
            end
        S_CMD: begin                    // a command (doomsfx.c run)
            n_cmds <= n_cmds + 1'd1; lastop <= cw[62:55]; st <= S_IDLE;
            case (cw[62:59])
            4'h8: if (cw[58:55] < NV) begin
                      v_on[cw[57:55]] <= 0; v_look[cw[57:55]] <= 1;
                      v_id[cw[57:55]] <= cw[54:48]; v_vl[cw[57:55]] <= cw[47:41]; v_vr[cw[57:55]] <= cw[40:34];
                      v_pi[cw[57:55]] <= {cw[33:27], cw[26:20]}; v_mu[cw[57:55]] <= cw[19:13]; v_se[cw[57:55]] <= cw[12:6];
                      v_pos[cw[57:55]] <= 0; v_y[cw[57:55]] <= 0;
                  end else n_bad_inc <= 1'b1;
            4'h9: if (cw[58:55] < NV) begin
                      v_vl[cw[57:55]] <= cw[54:48]; v_vr[cw[57:55]] <= cw[47:41];
                      v_pi[cw[57:55]] <= {cw[40:34], cw[33:27]}; v_mu[cw[57:55]] <= cw[26:20]; v_se[cw[57:55]] <= cw[19:13];
                  end else n_bad_inc <= 1'b1;
            4'hA: if (cw[58:55] < NV) begin v_on[cw[57:55]] <= 0; v_look[cw[57:55]] <= 0; end else n_bad_inc <= 1'b1;
            4'hB: begin room <= cw[54:48]; mix <= cw[47:41]; end
            4'hC: begin v_on <= 0; v_look <= 0; end
            default: ;
            endcase
        end
        S_V:
            if (vi == NV) begin l_a <= w - d1[13:0]; st <= S_TL; end
            else if (v_look[vi]) begin lk <= 0; psram(32'd0, S_LOOK); end
            else if (v_on[vi]) psram(v_start[vi] + idx, S_S0);
            else vi <= vi + 1'd1;
        S_LOOK: begin                   // the bank's words 0, 1 and the entry's 4
            case (lk)
            3'd0: begin magic <= rq; lk <= 1; psram(32'd1, S_LOOK); end
            3'd1: begin count <= rq; lk <= 2; psram(32'd2 + 4 * v_id[vi], S_LOOK); end
            3'd2: begin tmp[31:16] <= rq; lk <= 3; psram(32'd3 + 4 * v_id[vi], S_LOOK); end
            3'd3: begin v_start[vi] <= {tmp[31:16], rq}; lk <= 4; psram(32'd4 + 4 * v_id[vi], S_LOOK); end
            3'd4: begin tmp[31:16] <= rq; lk <= 5; psram(32'd5 + 4 * v_id[vi], S_LOOK); end
            default: begin
                v_look[vi] <= 0;
                v_len[vi] <= {tmp[31:16], rq};
                if (magic == 16'h5342 && v_id[vi] < count && {tmp[31:16], rq} != 0) begin
                    v_on[vi] <= 1; st <= S_V;              // and played at this tick (as the model)
                end else begin
                    v_on[vi] <= 0; vi <= vi + 1'd1; st <= S_V;
                end
            end
            endcase
        end
        S_S0: begin
            s0 <= $signed(rq);
            if (idx + 1 < v_len[vi]) psram(v_start[vi] + idx + 1, S_S1);
            else begin s1 <= 0; st <= S_MIX1; end
        end
        S_S1: begin s1 <= $signed(rq); st <= S_MIX1; end
        S_MIX1: begin : mix1
            reg signed [31:0] a0, a1, f;
            a0 = s0; a1 = s1; f = {24'd0, fr};
            x <= a0 + (((a1 - a0) * f) >>> 8);
            st <= S_MIX2;
        end
        S_MIX2: begin : mix2
            reg signed [31:0] y, xx, yy, k, vl, vr, se;
            xx = x; yy = v_y[vi]; k = 32'sd256 - 2 * {25'd0, v_mu[vi]};
            vl = {25'd0, v_vl[vi]}; vr = {25'd0, v_vr[vi]}; se = {25'd0, v_se[vi]};
            y = yy + (((xx - yy) * k) >>> 8);
            v_y[vi] <= y[17:0];
            accl <= accl + ((y * vl) >>> 7);
            accr <= accr + ((y * vr) >>> 7);
            send <= send + ((y * se) >>> 7);
            v_pos[vi] <= v_pos[vi] + {14'd0, v_pi[vi], 4'd0};
            st <= S_NEXT;
        end
        S_NEXT: begin
            if ((v_pos[vi] >> 16) >= v_len[vi]) v_on[vi] <= 0;
            vi <= vi + 1'd1; st <= S_V;
        end
        S_TL: begin l_a <= w - d2[13:0]; st <= S_TR; end         // l_q: the left tap next clock
        S_TR: begin tl <= l_q; st <= S_TR2; end
        S_TR2: begin tr <= l_q; st <= S_OUT; end
        S_OUT: begin : out
            reg signed [31:0] fb, a, c, m, ol, orr, ln;
            a = tl; c = tr; m = {25'd0, mix};
            fb = ((a + c) * 32'sd45) >>> 7;
            ln = (send >>> 2) + fb;
            ol = accl + ((a * m) >>> 7);
            orr = accr + ((c * m) >>> 7);
            l_a <= w; l_d <= clamp16(ln); l_we <= 1'b1;
            w <= w + 1'd1;
            snd_l <= clamp16(ol);
            snd_r <= clamp16(orr);
            st <= S_IDLE;
        end
        S_RD: begin
            rcnt <= rcnt + 1'd1;
            if (rcnt == 3'd6) begin rq <= rom1_do; r_oe <= 1'b0; st <= ret; end
        end
        default: st <= S_IDLE;
        endcase
    end


endmodule
