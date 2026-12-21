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

## V1 on the console (21 Dec 2026, with MDPROBE.cue)

edio dead (RAW FFFF). 0x10: "MEGA" in the buffer; 0x16 done, answer 0; 0x27: answer 0x1A00 (26 tracks); every other
command (0x17-0x3B, 0x87, 0x82): done, the answer and the buffer unchanged - nothing for files through MD+.

## V2 (MDSWITCH.32X, no .cue beside it; MDCUE.cue in its folder)

Started without MD+ (edio alive), the game mounts MDCUE.cue (CMD_CD_MOUNT 0x41) and sets the features byte's fea_mdp
bit itself (CMD_MEM_WR to FCI 0x018000FA), checks MD+ (0x1000, 0x2700, track 2 played for 5 s), clears the bit and checks
edio again. Rows 1-H on the screen in that order.
