# MD+ command probe (21 Dec 2026)

SDCard-DeepStorage's `medpro/probe` (MicroNut99/SDCard-DeepStorage), its 68000 side given one more command (0x12cc,
`src-md/edio.c` `cmd_mdp`) and a new SH2 `main()`. Question: with MD+ on (a `.cue` beside the ROM), krikzz's `mdp.sv`
takes the EverDrive's MCU out of its master mode and the edio FIFO goes unanswered (CARTSD V2D on the console) - which
MD+ / MegaSD commands does the MCU answer? (Terraonion's SampleMegaSDMenu lists 0x10-0x16 user commands and 0x82-0x89
menu ones; D32XR also sends 0x27.) The MED PRO firmware's MCU part (`iocore.dat` in `mega-pro-fw-v26.1206.efu`) is
encrypted, so it can't be read for the answer.

Screen: line 2 = the edio status with MD+ on; then two commands a line: `cc` + D (done) / T (timed out) / B (busy
before) + the answer word (0x03F7FC) + the buffer's first 4 bytes (0x03F800); last line: 0x03F7F6 (5241 = MD+ open).

Build: `make ROOTDIR=<toolchain> PACK_NONCE=0x1234` (drop `--no-warn-rwx-segments` from `src-md/Makefile` for an
older binutils, as the devkit's). Put `MDPROBE.32X` and `MDPROBE.cue` (any MD+ cue) in one folder of the card.
