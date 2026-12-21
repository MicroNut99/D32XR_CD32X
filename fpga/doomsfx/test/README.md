# fpga/doomsfx/test - kit 1: the two console questions before the sound engine (21 Dec 2026)

- `mapper/map_sfxtest.sv` (+ `hub.sv`): krikzz's map_ssf unchanged, and beside it a window at cart 0x3FFF00-0x3FFFFF:
  a read at 0x3FFF00 + 2n (n 0-63) is a command - counted, and a 0.15 s square tone of 200 + 20n Hz on the cart's
  audio (n 62 left only, n 63 right only); 0x3FFF80 + 2k status words (0 'SF', 1 commands, 2 the last n, 3 the kit,
  4 tones, 5 status reads, 6 commands during a tone). Verilator (a bench with krikzz's dac_controller stubbed): the
  status, the count, the right-only tone.
- `quartus/build_sfxtest.bat`: the build on the owner's PC (as OutRun's `build_orfx.bat`): `quartus\mega-pro.rbf`.
- `rom/`: SFXTEST.32x - SDCard-DeepStorage's probe framework, a new SH2 `main()`: the core found, eight rising tones,
  left then right, 1000 commands back to back counted, then a tone a second. Build: `make ROOTDIR=<toolchain>
  PACK_NONCE=0x1234` (the devkit's older binutils: drop `--no-warn-rwx-segments` from `src-md/Makefile`).

On the SD card: `SFXTEST.32x` and `mega-pro.rbf` in one folder, no `.cue`; the 32X without a Sega CD.
