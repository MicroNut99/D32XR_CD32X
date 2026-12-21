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
    reg [13:0] dl1, dl2;                // the reverb's taps (2048 + 56 room, and 3/4 of it), set with ROOM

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
// Kit 2's first build (21 Dec 2026, the owner's Quartus): setup slack -7.2 ns at 50 MHz - two multiplies in a row,
// the voices' arrays read through vi, 32-bit adds into the PSRAM's address. Now: the voice copied into registers
// first, one multiply a state, every address made a state before it is used. The samples stay the model's.
    localparam S_IDLE = 0, S_CMD = 1, S_V = 2, S_LOOK = 3, S_S0 = 4, S_S1 = 5, S_M1 = 6, S_M2 = 7, S_M3 = 8,
               S_M4 = 9, S_M5 = 10, S_M6 = 11, S_M7 = 12, S_M8 = 13, S_NEXT = 14, S_TL = 15, S_TR = 16,
               S_TR2 = 17, S_O1 = 18, S_O2 = 19, S_O3 = 20, S_RD = 21, S_VA = 22, S_LA = 23, S_ROOM = 24, S_PA = 25;
    reg [4:0]  st, ret;
    reg [2:0]  vi;
    reg [2:0]  lk;
    reg [2:0]  rcnt;
    reg [15:0] rq;
    reg        pend_tick;
    reg signed [31:0] accl, accr, send;
    reg signed [16:0] s0, s1;
    reg signed [17:0] dd, x, y;
    reg signed [18:0] e;
    reg signed [27:0] pr;
    reg signed [29:0] pk;
    reg signed [26:0] pl, prr, ps;
    reg signed [31:0] ol, orr, ln, fb;
    reg signed [15:0] tl, tr;
    reg [15:0] magic;
    reg [31:0] tmp;
    reg [62:0] cw;
    // the voice being mixed, copied from the arrays
    reg [31:0] c_start, c_len, c_pos, c_idx, c_a;
    reg [13:0] c_pi;
    reg [6:0]  c_vl, c_vr, c_mu, c_se, c_id;
    reg signed [17:0] c_y;
    reg [8:0]  c_k;
    reg [7:0]  c_fr;
    reg        c_last;
    reg [31:0] ea;                      // the bank entry's first word
    assign pop = st == S_IDLE && f_n != 0 && !pend_tick;

    function signed [15:0] clamp16(input signed [31:0] v);
        clamp16 = v > 32767 ? 16'sd32767 : v < -32768 ? -16'sd32768 : v[15:0];
    endfunction

    task automatic psram(input [31:0] word, input [4:0] back);
        r_addr <= {word[21:0], 1'b0}; r_oe <= 1'b1; rcnt <= 0; ret <= back; st <= S_RD;
    endtask

    always @(posedge clk)
    if (rst) begin
        st <= S_IDLE; r_oe <= 0; l_we <= 0; pend_tick <= 0; v_on <= 0; v_look <= 0; room <= 0; mix <= 0; w <= 0;
        dl1 <= 14'd2048; dl2 <= 14'd1536;
        n_cmds <= 0; n_ticks <= 0; count <= 0; lastop <= 0; snd_l <= 0; snd_r <= 0; n_bad_inc <= 0;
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
            4'hB: begin room <= cw[54:48]; mix <= cw[47:41]; st <= S_ROOM; end
            4'hC: begin v_on <= 0; v_look <= 0; end
            default: ;
            endcase
        end
        S_ROOM: begin                   // the taps: 2048 + 56 room, and (that x 3) >> 2
            tmp <= 32'd2048 + 32'd56 * room;
            st <= S_LA;
        end
        S_LA: begin dl1 <= tmp[13:0]; dl2 <= ((tmp * 3) >> 2); st <= S_IDLE; end
        S_V:
            if (vi == NV) begin l_a <= w - dl1; st <= S_TL; end
            else begin                  // the voice into registers
                c_start <= v_start[vi]; c_len <= v_len[vi]; c_pos <= v_pos[vi]; c_pi <= v_pi[vi];
                c_vl <= v_vl[vi]; c_vr <= v_vr[vi]; c_mu <= v_mu[vi]; c_se <= v_se[vi]; c_y <= v_y[vi];
                c_id <= v_id[vi];
                if (v_look[vi]) begin lk <= 0; ea <= 32'd2 + {23'd0, v_id[vi], 2'd0}; psram(32'd0, S_LOOK); end
                else if (v_on[vi]) st <= S_VA;
                else vi <= vi + 1'd1;
            end
        S_VA: begin                     // the sample's address, its fraction, the low-pass's factor
            c_idx <= c_pos >> 16; c_fr <= c_pos[15:8]; c_k <= 9'd256 - {1'b0, c_mu, 1'b0};
            c_a <= c_start + (c_pos >> 16);
            st <= S_PA;
        end
        S_PA: begin                     // the first sample's read; is there a second?
            c_last <= c_idx + 1 >= c_len;
            psram(c_a, S_S0);
        end
        S_LOOK: begin                   // the bank's words 0, 1 and the entry's 4
            case (lk)
            3'd0: begin magic <= rq; lk <= 1; psram(32'd1, S_LOOK); end
            3'd1: begin count <= rq; lk <= 2; psram(ea, S_LOOK); end
            3'd2: begin tmp[31:16] <= rq; lk <= 3; psram(ea + 1, S_LOOK); end
            3'd3: begin c_start <= {tmp[31:16], rq}; v_start[vi] <= {tmp[31:16], rq}; lk <= 4; psram(ea + 2, S_LOOK); end
            3'd4: begin tmp[31:16] <= rq; lk <= 5; psram(ea + 3, S_LOOK); end
            default: begin
                v_look[vi] <= 0;
                v_len[vi] <= {tmp[31:16], rq}; c_len <= {tmp[31:16], rq};
                if (magic == 16'h5342 && {9'd0, c_id} < count && {tmp[31:16], rq} != 0) begin
                    v_on[vi] <= 1; st <= S_VA;             // and played at this tick (as the model)
                end else begin
                    v_on[vi] <= 0; vi <= vi + 1'd1; st <= S_V;
                end
            end
            endcase
        end
        S_S0: begin
            s0 <= $signed(rq);
            if (!c_last) psram(c_a + 1, S_S1);
            else begin s1 <= 0; st <= S_M1; end
        end
        S_S1: begin s1 <= $signed(rq); st <= S_M1; end
        S_M1: begin dd <= s1 - s0; st <= S_M2; end
        S_M2: begin pr <= dd * $signed({1'b0, c_fr}); st <= S_M3; end
        S_M3: begin x <= s0 + (pr >>> 8); st <= S_M4; end
        S_M4: begin e <= x - $signed(c_y); st <= S_M5; end
        S_M5: begin pk <= e * $signed({1'b0, c_k}); st <= S_M6; end
        S_M6: begin y <= $signed(c_y) + (pk >>> 8); st <= S_M7; end
        S_M7: begin
            v_y[vi] <= y;
            pl  <= y * $signed({1'b0, c_vl});
            prr <= y * $signed({1'b0, c_vr});
            ps  <= y * $signed({1'b0, c_se});
            c_pos <= c_pos + {14'd0, c_pi, 4'd0};
            st <= S_M8;
        end
        S_M8: begin
            accl <= accl + (pl >>> 7); accr <= accr + (prr >>> 7); send <= send + (ps >>> 7);
            v_pos[vi] <= c_pos;
            st <= S_NEXT;
        end
        S_NEXT: begin
            if ((c_pos >> 16) >= c_len) v_on[vi] <= 0;
            vi <= vi + 1'd1; st <= S_V;
        end
        S_TL: begin l_a <= w - dl2; st <= S_TR; end           // l_q: the left tap next clock
        S_TR: begin tl <= l_q; st <= S_TR2; end
        S_TR2: begin tr <= l_q; st <= S_O1; end
        S_O1: begin
            fb  <= ($signed({{16{tl[15]}}, tl}) + $signed({{16{tr[15]}}, tr})) * 32'sd45;
            ol  <= $signed({{16{tl[15]}}, tl}) * $signed({25'd0, mix});
            orr <= $signed({{16{tr[15]}}, tr}) * $signed({25'd0, mix});
            st <= S_O2;
        end
        S_O2: begin
            ln  <= (send >>> 2) + (fb >>> 7);
            ol  <= accl + (ol >>> 7);
            orr <= accr + (orr >>> 7);
            st <= S_O3;
        end
        S_O3: begin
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
