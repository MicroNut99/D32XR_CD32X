# fpga/doomsfx - DOOM's sound effects from the Mega EverDrive PRO's FPGA (CARTSD, design, 21 Dec 2026)

The owner (21 Dec 2026): the FPGA plays the sound effects - always, Sega CD or not (the Sega CD plays only the CD
music) - with stereo panning, room reverb, distance muffling and pitch variation. Why the FPGA: the effects in the
32X's own format are 507 KB and the 32X sees none of it during play (the game's 4 MB is full: at most ~74 KB could be
freed, by 42 walls in 16 colours; its 208 KB of SDRAM holds the level and the texture cache; measured, README "CARTSD").

## The pieces (in the order they are built, each equal to the one before)

1. `model/doomsfx.h`, `doomsfx.c` - **the definition**: the command words, the voices, the mix, the effects, 16-bit
   stereo at 44,100 Hz. A PC harness plays a command log through it into a WAV.
2. `tools/make_sfxbank.py` - SOUNDS.WAD (the owner's, at build time) -> `SFXBANK.BIN` for the SD card: every effect
   decoded (IMA ADPCM, and the Sega CD's 2-bit VOC for the 17 that use it) to 16-bit PCM at its own rate, a table of
   start / length / rate in front. ~2 MB. Game data: never in the repository.
3. `rtl/doomsfx_core.sv` + `mapper/map_doomsfx.sv` - krikzz's `map_ssf` unchanged in a wrapper (as OutRun's `orfx`),
   the core beside it, its sound on the mapper's `dac` (the cart's audio, as MD+'s). Off until a key.
4. `sim/` - Verilator: the core's samples equal the model's, word for word.
5. `quartus/` - the build on the owner's PC: `mega-pro.rbf` beside the `.32x`.
6. ares_android branch `doomsfx` - the model in the EverDrive board (owner, 21 Dec: yes).
7. The game: the Sega CD's sound driver calls (`Mars_MCDPlaySfx` / `UpdateSfx` / `StopSfx` / `FlushSfx`, six
   sources) sent to the core instead when the core answers; SFXBANK.BIN copied from the card into the PSRAM at the start.

## Decided so far

| | |
|---|---|
| Samples | `SFXBANK.BIN` in the second PSRAM (bank 16 on, cart 0x800000; the game's 4 MB never reads there), copied by the MCU's bulk copy (`CMD_F_FRD_MEM`, ~5 MB/s: ~0.4 s) at the start, the SH2s off the cart meanwhile |
| Commands | **reads** of a 256-byte window at the 4 MB's end, **0x3FFF00-0x3FFFFF** (the ROM ends at 0x3FFAB7: the build keeps the last 1 KB free); the SH2s cannot write the cart (OutRun FINDINGS) - so a read at 0x3FFF00 + 2n sends n (7 bits); a command is a few such reads, behind a key read sequence, as orfx's |
| Voices | 6 (the game's SFXCHANNELS; the Sega CD driver's sources 1-6): sample, pitch (16.16 step), left / right volume (the pan), low-pass amount, reverb send |
| Mix | 16-bit stereo, 44,100 Hz (krikzz's `dac_controller`, as MD+) |
| Reverb | a delay line in the cart's 512 KB SRAM (a few taps, feedback), its size set by the game from the room the player is in |
| Muffling | a one-pole low-pass per voice, its amount from the distance |
| Pitch variation | the game picks it per start (+-6 %, as PC DOOM 1.1), the core plays the step it is given |

## Open, to measure before building on it

- That the cart's audio is heard with only a 32X between it and the Genesis (MD+'s music was: OutRun CD32X, no Sega CD).
- That an SH2 read of 0x3FFFxx reaches the cart bus on the owner's console (OutRun's window 6 never did: run 8).
- The cost on the SH2 of a command (a few uncached reads): a few microseconds each.

## Kit 2 (21 Dec 2026): the core

`model/` (the definition), `tools/make_sfxbank.py` (93 sounds, 998,505 samples, 90.6 s: 1,998,848 bytes),
`rtl/doomsfx_core.sv` + `mapper/map_doomsfx.sv`, `sim/` (Verilator: 0 samples different, sim/README.md),
`quartus/build_doomsfx.bat`, `test/rom2/` (SFXTEST2.32x: SFXBANK.BIN copied by the MCU from `/DOOM32XSD/` into the
second PSRAM, then a round of demos: centre, left, right, near / far and muffled, a dry room and a hall, a rocket
crossing the hall, six pitches, six at once). The command window moved to 0x3FFC00 (kit 1: 0x3FFF00); ALLOFF does not
clear the reverb's line (it dies away by itself: clearing took 16,384 clocks, 14 samples).

Kit 2's first build (the owner's Quartus, 21 Dec 2026): 4,579 LEs (30 %), 376,832 memory bits (73 %), 29 multipliers;
**setup slack -7.163 ns** (mega-pro.sta.rpt: vi -> the voice arrays -> two multiplies -> accl, 27.5 ns). Kit 2b: the
voice copied into registers first, one multiply a state, narrower multipliers; Verilator again 0 samples different.

## Kit 2b on the console (21 Dec 2026): the sound core works

Core: 4,706 LEs (31 %), 376,832 memory bits (73 %), 26 multipliers, every slack positive (worst setup 7.384 ns); rbf
md5 `1ac5516ade5a47ed44ba3cfb143aaa56`. SFXTEST2B, Genesis + 32X + Mega EverDrive PRO, no Sega CD: `CORE 5346 KIT 0002`,
SFXBANK.BIN found in /DOOM32XSD/ and copied by the MCU into the second PSRAM, every demo heard, two rounds;
`CMDS 65 BAD 0 SOUNDS 94` after each. The video's sound (left / right level of the recording): the shotgun left only
(120 / 1, 162 / 1) then right only (1 / 220), the rocket crossing from the left (152 / 37) to both, six at once the loudest
(232 / 331). ("COPIED IN 16 MS" is not the copy's time: the SH2's vblank count stops while it waits with interrupts off.)
