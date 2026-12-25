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

## Kit 6 (24 Dec 2026): the music at the disc's own rate (the owner: "how close can we get without effecting fps?")

- A music file's header word 1 **bit 1: 44,100 Hz**. The core decodes a frame every output sample and makes none in
  between (a 22,050 Hz file, bit 1 clear, plays as before: a sample, then the one halfway). `tools/make_music.py` writes
  44,100 Hz files now - every sample of the track, nothing filtered away (`--22k`: kit 5's files). 4-bit IMA ADPCM as
  before: a stereo track is 44,100 bytes a second, a quarter of the disc's.
- **Status word 9** (cart 0x3FFE12): the samples the stream held because its queue was empty, since the track began
  (to 65535). 0 when the game feeds in time and the MCU's copies are shorter than the queue lasts (128 words: 5.8 ms
  of a 44,100 Hz stereo track, 11.6 ms of a 22,050 Hz one).
- In Verilator the core equals the model: 0 samples different for a 44,100 Hz stereo file streamed (with and without
  the starved feeder), the same file beside the bank, and kit 5's 22,050 Hz file streamed; the status words equal.
  **Not built with Quartus yet, not on the console.**

## Kit 4 and kit 5 (24 Dec 2026): stereo music, and a track of any length

- **Kit 4**: a stereo music file (its header's word 1 bit 0: a byte a frame, the left sample's nibble high, the right
  one's low; a decoder a side), and MUSIC's flags bit 1: the file at the chip's start (cart 0x800000, 6 MB) for a game
  with no effects bank (OpenLara32X_SDFX). Built by the owner's Quartus (kit 4: 5,809 LEs 38 %, 376,832 bits, every
  slack positive, the tightest 0.142 ns).
- **Kit 5**: MUSIC's flags bit 2 - **the stream**. The file is not in the PSRAM: the game feeds it, in order, into the
  cart's 512 KB SRAM chip (the MCU's address 0x1000000; krikzz's `map_ssf` uses rom0, rom1 and bram, not this chip) as
  a ring. The core reads the ring a word a sample into a queue of 128 words (registers: with 512 words meant for block RAM the first build did not fit), and not while the MCU has the
  chip (`map_doomsfx.sv`: the MCU's bus at that chip - krikzz's `mem_ctrl` gives it the chip then); the header and the
  samples come from the queue; an empty queue holds the last sample; at the file's end with loop the decoders start
  again and the samples go on with the ring's next word. Status word 8: the ring's word the core fetches next, / 4 -
  the game writes up to just behind it. The effects' bank is never touched by a piece's copy, so the voices play on.
  `model/doomsfx.h` "the stream" is the definition. **Not built with Quartus yet, not on the console.**

## Kit 3 (22 Dec 2026): the music voice (the owner: "Go on SPCM")
With no disc in a Sega CD (or no Sega CD), the CD audio tracks come from the SD card and the core plays them:
- `tools/make_music.py <the disc's .cue> <folder>`: each AUDIO track as `MUSnn.BIN` (nn = the track's number on the disc):
  mono, a 95-tap low-pass at 10 kHz, 22,050 Hz, IMA ADPCM (`tools/ima_enc.c`, whose decoder is the model's), header
  `'MU' 0 <count:32>`, padded to 4 KB, at most 4 MB. The IDKFA disc: 25 tracks, 47 MB, the longest (13, 22) 3.3 MB.
  `build.sh` makes them from the build's own disc; the owner's IDKFA tracks are made from his cue the same way.
- The 68000 (`src-md/sd_fs.c`): at the SD probe it counts `MUS02.BIN` on (`sd_mus_tracks`, given to the SH2 as the disc's
  track count by `read_cdstate`); `start_cd` with no disc copies the asked track into the second PSRAM at 0xA00000 (word
  0x100000) with the MCU's bulk copy, the SH2s parked (~5 MB/s: 0.4-0.7 s at a level's start), and answers COMM2 = 0x4D55.
- The SH2 (`marssound.c` `S_PlayCDTrack`): MUSOFF before the copy, MUSIC (volume, loop) after it; the music volume
  option as MUSVOL; a resume of the track already playing loads nothing.
- The core: MUSIC 0xD0 (vol, flags bit 0 loop), MUSOFF 0xE0, MUSVOL 0xF0 (vol); the voice decodes one nibble every
  second output sample and outputs the halfway value between (22,050 -> 44,100 Hz), `m*vol>>7` into both sides, not into
  the echo. Status word 2 bit 8: the music plays. Kit word 3.
- Verilator (`sim/`, a MUSnn.BIN as the 5th argument, random music commands among the effects'): 0 samples different over
  441,000 ticks with 6 music starts, and over the burst test. The model decodes a 440 Hz track at 41 dB SNR.
- ares (branch `doomsfx`, the model): V7 with 25 test tones as MUSnn.BIN - the title's track 24 for its 10 s (not
  looping), then the demo's track 6, then track 12: each the right tone.
- The console (22 Dec 2026, the owner: "Works on both. Perfect"): V7 with no Sega CD - the title's track 24, the demos'
  tracks 7 and 2, E1M1's 2, the intermission's 13, E1M2's 3, each matched against MUSnn.BIN in the recording, effects over
  them; its intermission in wrong colours (the palette read from the cart while the music was copied: fixed in V8,
  `marshw.c` `pri_vbi_handler`). V8 with the Sega CD and the burned disc (`tools/make_audio_disc.py`), and without it: the
  title's music, the menus, E1M1 started; no squeak in either recording. V8's intermission (a photo, E1M1 "Hangar Finished",
  no Sega CD attached: the music copied from the SD card): the grey picture in its right colours, the red text - the fix seen on the console.
- The console (22 Dec 2026, V10, the owner: "that completely passes the function and stability test. I couldn't find any
  immediate issues"): the 9 games of the menu (DOOM ULTIMATE, DOOM II, DEMONFEAR, DOOM2 TWID, PLUTONIA, RESURRECTION,
  REVOLUTION, SCYTHE, TNT EVILUTION) and the sound packs (Audio: Sfx default / perk / brutal). Not yet played through:
  every level of the new games (ares loaded and played each for ~25 s).
