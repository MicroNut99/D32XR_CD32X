# Credits

D32XR-FX is DOOM CD32X Fusion v3.0 moved onto a Sega CD + 32X + RAM cart. Almost everything you see and hear in it
was made by other people. This page names them. Where a name or a part is uncertain, it says so.

## DOOM

**id Software** made DOOM (1993) and DOOM II (1994), and released the Atari Jaguar DOOM source code on which this engine
rests (`d32xr/license.txt`, id's Limited Use Software License). The game's own credits (`d32xr/content/files/dcredits1`):

- Programmers: John Carmack, John Romero, Dave Taylor, Shawn Green
- Artists: Adrian Carmack, Kevin Cloud
- Designer: Sandy Petersen
- Level design: Sandy Petersen, John Romero, American McGee
- Biz: Jay Wilbur
- Software support: Shawn Green, American McGee
- Music and sound effects: Robert "Bobby" Prince

DOOM and DOOM II are trademarks of id Software / ZeniMax Media. The WADs are not in this repository: they come from your own
disc and files at build time.

## The engine: DOOM 32X Resurrection and DOOM CD32X Fusion

The engine is **D32XR** ([viciious/d32xr](https://github.com/viciious/d32xr), tag `fusion_v3.0`), in `d32xr/` with its
own README and licence. Its credits (`d32xr/README.md` and the game's `dcredits2`):

- Programming: **Victor Luchits** (Vic, viciious), **Joseph Fenton** (Chilly Willy)
- Maps: **Wavy**; for Fusion also **Mittens0407** and **Vic**
- VGM music: **Spoony Bard**
- Testing: **Matt B** (MatteusBeus), **TrekkiesUnite118**
- Additional support: **Barone**, **Polonium**
- Special thanks (theirs): id Software, Songbird Productions, RetroRGB

DOOM CD32X Fusion (2024) is the D32XR team's Sega CD + 32X version: its WADs (DOOM, DOOM II, RESURRECTION, TNT MINI), its
FMV intro, its Mega Drive (VGM) music arrangements, the Plutonia MIDI Pack's arrangement included. Everything of Fusion's
in this build is theirs, unchanged unless the README says otherwise.

**Calico DOOM** ([team-eternity/calico-doom](https://github.com/team-eternity/calico-doom)), the C translation of Jaguar
DOOM that D32XR is built from:

- Programming and reverse engineering: **James Haley**
- Additional code: **Samuel Villarreal**, **Rebecca Heineman** (Olde Skuul: code from the 3DO DOOM source)
- Code derived from **Doom 64 EX** (Samuel Villarreal), used under MIT by permission

Other copyright holders in the engine's source headers: **Derek John Evans** (DMAPINFO, drawing), **Mikael Kalms** (the
ADPCM decoders, `src-md/cd/adpcm_ima.s`, `adpcm_voc2.s`). The RoQ video decoder is **Dr. Tim Ferguson**'s
(`roq_read.c`); RoQ is id Software's video format.

The MIT-licensed parts keep their notices in their files. The parts from Jaguar DOOM stay under id's licence
(`d32xr/license.txt`), which allows educational use only and is not a free software licence. See the D32XR README.

## The games added from your files

- **The Plutonia Experiment** (Final Doom, 1996): **Dario Casali** and **Milo Casali**, published by id Software.
- **TNT: Evilution** (Final Doom, 1996): **TeamTNT**. TNT MINI is Fusion's selection of its maps.
- **SIGIL** (2019) and **SIGIL II** (2023): **John Romero** (Romero Games).

## Music

- **IDKFA** (the DOOM disc's CD audio, Fusion's IDKFA soundtrack): **Andrew Hulshult**'s arrangements of **Bobby Prince**'s
  DOOM music.
- **SIGIL** soundtrack: **Buckethead**. **SIGIL II** soundtrack: **THORR**.
- SIGIL's and SIGIL II's MIDI soundtracks: **James Paddock** (Jimmy). SIGIL II's MIDIs are rendered here through an OPL3
  emulator (`tools/oplrender.c`). SIGIL's FM-style tracks are cut from an OPL soundtrack video: who recorded that video is
  not written down in this repository, so credit them where you got it.
- **Plutonia MIDI Pack** (2013): **James Paddock** (Jimmy) and the Doomworld community, arranged for the Mega Drive by the
  Fusion team.

## Graphics

- PLUTONIA's walls come from a **1K texture pack** you supply (`data/hires/*.pk3`), shrunk to the game's sizes. Its name
  is not written down in this repository. The best guess is **hoover1979**'s UltraHD Doom Texture Pack, 1K version,
  which has a Plutonia override. Credit the pack you actually use.
- The loader's font: from **Steph's Mini DevKit**, as the file says (`cd32x/subcpu/font.s`).
- SIGIL's titles and tally screens: the pictures you supply (`sigil.jpg`, `Sigil2_1.jpg`, `sigil-wallpaper_1.jpg`),
  Romero Games' artwork for SIGIL and SIGIL II.

## The Sega CD and 32X side

- **Chilly Willy** (Joseph Fenton): the Sega MD / CD / 32X devkit (`chillys-sega-devkit`, via
  [viciious/32XDK](https://github.com/viciious/32XDK)), and the 68000 start-up and command code
  (`cd32x/subcpu/crt0.s`, `hw_md.s`, `d32xr/src-md/crt0.s`, `main.c`, `d32xr/crt0.s`) and the SH-2 drawing routines
  (`d32xr/sh2_draw*.s`).
- The **Kosinski** decompression routine (`kos.s`): Kosinski is the compression format of Sega's Sonic games. The routine
  comes with D32XR's and Chilly Willy's Sega CD code.
- The SH-2 CD boot table (`cd32x/sh2/cdl_crt0.s`): from a disassembly of the 32X's SH-2 boot ROMs posted on the **Mega
  Drive Developers Collective** forum, and **Sega**'s own 32X DDK sample header.
- The CD32X boot stack, the RAM cart loader and this port: **MicroNut99**
  ([CD32X BootCamp](https://github.com/MicroNut99/CD32X-BootCamp); `cd32x/` is the copy from his Hurrican CD32X P2a2).

## Tools used to build and test

- **libADLMIDI**: Vitaly Novichkov (Wohlstand) ([github.com/Wohlstand/libADLMIDI](https://github.com/Wohlstand/libADLMIDI)).
  It uses **Nuked OPL3** by Alexey Khokholov (Nuke.YKT), and **DMX**'s instrument bank and volume model (DOOM's sound
  library, by Paul Radek / Digital Expressions).
- **FFmpeg**, for the CD audio.
- **ares** (Near and the ares team), in MicroNut99's [ares_android](https://github.com/MicroNut99/ares_android) build,
  for every test run.

## This repository

**MicroNut99**: the project, the builds and the console tests. Much of the code and the notes were written with
**Claude** (Anthropic's AI), as the commit history shows.

If you made something used here and are not named, or are named wrongly, open an issue and it will be put right.
