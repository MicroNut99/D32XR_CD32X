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

## Kit 1 on the console (21 Dec 2026): both questions answered yes

Core built by the owner (Quartus 25.1 Lite: 2,172 LEs, 14 %; every slack positive, the least 0.155 ns; rbf md5
`27ddba26b5ca2f669cbdea565f60a8cf`). Genesis + 32X + Mega EverDrive PRO, no Sega CD:

| | On the screen | In the video's sound (the recording's left / right level) |
|---|---|---|
| 1 | `CORE 5346 KIT 0001 FOUND` | |
| 2 | 8 commands counted, the last 17, 8 tones (green) | eight tones from 5.5 s |
| 3 | 10 counted, the last 63 (green) | **the left only (103 / 1), then the right only (1 / 127): true stereo** |
| 4 | **1000 of 1000 back to back, in 0 vblanks** (green) | |
| 5 | 14 status reads; 999 commands while a tone played | a tone a second after DONE |

So: an SH2 read of cart 0x3FFF00-0x3FFFFF reaches the core every time, at full speed; the cart's audio reaches the
TV through the 32X, in stereo.
