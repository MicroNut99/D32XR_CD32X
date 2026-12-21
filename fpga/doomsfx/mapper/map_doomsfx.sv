// map_doomsfx.sv - DOOM CD32X's sound core: krikzz's SSF mapper (map_ssf.sv, unchanged) and the sound-effects core
// (rtl/doomsfx_core.sv) beside it.
//
// map_ssf runs as always (the .bat copies krikzz's own file in). This module takes over only:
//   - the console's reads of cart 0x3FFE00-0x3FFFFF (the core's status words); reads of 0x3FFC00-0x3FFDFF are its
//     commands and still answered by map_ssf (the game's ROM has nothing there);
//   - the second PSRAM's pins (banks 16-31: DOOM's 4 MB never maps them), the core's alone: the bank of sounds
//     the MCU copied there from the SD card (SFXBANK.BIN). The MCU's own copies take the chip ahead of any mapper
//     (krikzz's everdrive.sv: mio_ce), so the copy needs nothing from here;
//   - the mapper's sound (mout.dac): the core's, through krikzz's dac_controller at 44,100 Hz, as MD+'s.
//
// MIT licence (as krikzz's mega-ed-pub, beside which it sits). DOOM CD32X, 2026. See fpga/doomsfx/README.md.

module map_doomsfx(

    input  MapIn mai,
    output MapOut mout
);

    wire clk = mai.clk;
    CpuBus cpu;
    assign cpu = mai.cpu;

    MapOut mout_ssf;
    map_ssf ssf_inst(mai, mout_ssf);

    DacBus dac;
    wire signed [15:0] snd_l, snd_r;
    dac_controller dac_inst(
        .clk(clk),
        .rst(mai.map_rst),
        .snd_on(1'b1),
        .rate(16'd44100),
        .snd_l(snd_l),
        .snd_r(snd_r),
        .dac(dac)
    );

    wire        fx_rd, fx_oe;
    wire [15:0] fx_q;
    wire [22:0] fx_addr;
    doomsfx_core fx(
        .clk(clk),
        .rst(mai.map_rst | mai.sys_rst),
        .tick(dac.next_sample),
        .addr(cpu.addr),
        .ce_lo_n(cpu.ce_lo),
        .oe_n(cpu.oe),
        .area_rd(fx_rd),
        .q(fx_q),
        .r_addr(fx_addr),
        .r_oe(fx_oe),
        .rom1_do(mai.rom1_do),
        .snd_l(snd_l),
        .snd_r(snd_r)
    );

    always_comb begin
        mout = mout_ssf;
        mout.dac = dac;
        mout.rom1.addr  = fx_addr;
        mout.rom1.dati  = 16'h0000;
        mout.rom1.oe    = fx_oe;
        mout.rom1.we_lo = 1'b0;
        mout.rom1.we_hi = 1'b0;
        if (fx_rd) begin
            mout.map_oe = 1'b1;
            mout.map_do = fx_q;
        end
    end

endmodule
