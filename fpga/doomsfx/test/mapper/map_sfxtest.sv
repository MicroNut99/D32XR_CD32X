// map_sfxtest.sv - DOOM CD32X's sound test core (fpga/doomsfx/test, 21 Dec 2026): krikzz's SSF mapper (map_ssf.sv,
// unchanged) and, beside it, the two things the sound engine (fpga/doomsfx) needs answered on the console:
//   1. the console's reads of cart 0x3FFF00-0x3FFFFF reach the core: 0x3FFF00 + 2n (n 0-63) is a command, counted,
//      0x3FFF80 + 2k a status word (k 0 'SF', 1 the commands counted, 2 the last n, 3 the kit, 4 tones started,
//      5 the reads of the status words, 6 the reads seen while a tone played);
//   2. the cart's own audio is heard: each command n starts a square tone of 200 + 20n Hz for 0.15 s (n 62: the left
//      only, n 63: the right only), on the mapper's DacBus (krikzz's dac_controller, 44,100 Hz, as MD+).
// Every console output outside the window is map_ssf's. The answer comes from a register, set from the address the
// clock before (OutRun CD32X FINDINGS: answers from registers).
//
// MIT licence (as krikzz's mega-ed-pub, beside which it sits).

module map_sfxtest(

    input  MapIn mai,
    output MapOut mout
);

    wire clk = mai.clk;
    CpuBus cpu;
    assign cpu = mai.cpu;

    MapOut mout_ssf;
    map_ssf ssf_inst(mai, mout_ssf);

    localparam [15:0] KIT = 16'h0001;

//************************************************************************************* the window
    wire win     = !cpu.ce_lo & cpu.addr[21:8] == 14'h3FFF;
    wire win_rd  = win & !cpu.oe;
    wire cmd_rd;
    sync_edge cmd_edge(.clk(clk), .ce(win_rd & !cpu.addr[7]), .sync(cmd_rd));
    wire st_rd;
    sync_edge st_edge(.clk(clk), .ce(win_rd & cpu.addr[7]), .sync(st_rd));

    reg [15:0] n_cmds, n_tones, n_strd, n_busyrd;
    reg [5:0]  last_n;
    reg [15:0] q;

    always @(posedge clk) begin
        case (cpu.addr[3:1])
        3'd0: q <= 16'h5346;            // 'SF'
        3'd1: q <= n_cmds;
        3'd2: q <= {10'd0, last_n};
        3'd3: q <= KIT;
        3'd4: q <= n_tones;
        3'd5: q <= n_strd;
        3'd6: q <= n_busyrd;
        default: q <= 16'hA55A;
        endcase
    end

//************************************************************************************* the tone
    wire dac_next;
    reg  [31:0] ph, step;
    reg  [15:0] left_s;                 // samples of the tone left
    reg         lr_l, lr_r;
    reg  signed [15:0] snd_l, snd_r;

    always @(posedge clk)
    if (mai.map_rst | mai.sys_rst) begin
        n_cmds <= 0; n_tones <= 0; n_strd <= 0; n_busyrd <= 0; last_n <= 0;
        left_s <= 0; ph <= 0; step <= 0; lr_l <= 1; lr_r <= 1; snd_l <= 0; snd_r <= 0;
    end else begin
        if (st_rd) n_strd <= n_strd + 1'd1;
        if (cmd_rd) begin
            n_cmds <= n_cmds + 1'd1;
            last_n <= cpu.addr[6:1];
            if (left_s != 0) n_busyrd <= n_busyrd + 1'd1;
            // f = 200 + 20n Hz: step = f * 2^32 / 44100 = f * 97391.5 (a 32-bit phase)
            step   <= (32'd200 + 32'd20 * cpu.addr[6:1]) * 32'd97392;
            left_s <= 16'd6615;         // 0.15 s
            lr_l   <= cpu.addr[6:1] != 6'd63;
            lr_r   <= cpu.addr[6:1] != 6'd62;
            n_tones <= n_tones + 1'd1;
        end else if (dac_next) begin
            if (left_s != 0) begin
                left_s <= left_s - 1'd1;
                ph     <= ph + step;
                snd_l  <= lr_l ? (ph[31] ? 16'sd6000 : -16'sd6000) : 16'sd0;
                snd_r  <= lr_r ? (ph[31] ? 16'sd6000 : -16'sd6000) : 16'sd0;
            end else begin
                snd_l <= 0; snd_r <= 0;
            end
        end
    end

    DacBus dac;
    dac_controller dac_inst(
        .clk(clk),
        .rst(mai.map_rst),
        .snd_on(1'b1),
        .rate(16'd44100),
        .snd_l(snd_l),
        .snd_r(snd_r),
        .dac(dac)
    );
    assign dac_next = dac.next_sample;

//************************************************************************************* the outputs
    always_comb begin
        mout = mout_ssf;
        mout.dac = dac;
        if (win_rd) begin
            mout.map_oe = 1'b1;
            mout.map_do = q;
        end
    end

endmodule
