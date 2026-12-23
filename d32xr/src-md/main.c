/*
 * SEGA CD Mode 1 Support
 * by Chilly Willy
 */

#include <stdint.h>
#include <string.h>
#include "scd_pcm.h"

extern uint16_t cd_ok;
extern uint16_t megasd_ok, megasd_num_cdtracks;
extern uint16_t everdrive_ok;

#ifndef CD32X
extern uint16_t InitMegaSD(void);
extern uint16_t InitEverDrive(void);
#endif

extern void do_main(void);
extern uint16_t InitCD(void);

int mystrlen(const char* string)
{
	int rc = 0;
	while (*(string++))
		rc++;
	return rc;
}

int main(void)
{
#ifdef CARTSD_DIAG
    { extern void sd_diag(uint16_t c); sd_diag(0x0E00); }   /* blue: the 68000's main() */
#endif
#ifdef CARTSD
    /* CARTSD (build.sh CARTSD=1): the files come from the EverDrive's SD card (sd_fs.c, scd_fs.c); a Sega CD, when
       one is attached, is started for its audio only - the CD audio of the disc in its drive and Fusion's effects
       (SOUNDS.WAD, from the SD card) on its PCM chip.  No MD+: with MD+ on (a .cue beside the ROM) the EverDrive's
       MCU stops answering the SD card's commands (V1F-V2D, tools/mdprobe, 21 Dec 2026). */
    cd_ok = InitCD();
#ifdef CARTSD_DIAG
    {   /* 3 s of one colour: white = the Sega CD ready, orange = no CD BIOS seen at 0x415800 / 0x416000 / 0x41AD00,
           purple = BIOS found but the Sub-CPU never answered */
        extern void sd_diag(uint16_t c);
        extern uint16_t initcd_stage;
        volatile long w;
        sd_diag(cd_ok ? 0x0EEE : initcd_stage == 0 ? 0x006E : 0x0E0A);
        for (w = 0; w < 1500000; w++) ;
    }
#endif
#else
    cd_ok = InitCD();
#endif
#ifdef CD32X
    /* CD32X: the RAM cart is no MegaSD / EverDrive - and their probes write the cartridge's
       0xA130xx registers, where the 8 / 16 MB RAM cart keeps its page latches */
    megasd_ok = 0;
    everdrive_ok = 0;
#elif defined(CARTX)
    /* CARTX (the X series): this ROM is for that cart only, nothing to look for (its mapper: crt0.s) */
    megasd_ok = 0;
    everdrive_ok = 1;
#else
#ifdef CARTSD
    megasd_ok = 0;              /* (V12: no MD+ beside the SD card, so none of its code in work RAM) */
#else
    megasd_ok = InitMegaSD();
#endif
    everdrive_ok = 0;

    /* only attempt a MEDPro detection if a MegaSD is not present or is fake */
    if (megasd_ok == 0 || megasd_ok & 0x4) {
        everdrive_ok = InitEverDrive();
    }
#endif

    if (megasd_num_cdtracks == 1) {
        /* workaround a MD+ quirk where it exposes a single-track MD+ OST, */
        /* which only occurs if the letter 'C' is present in the ROM header */
        megasd_num_cdtracks = 0;
    }

    /*
     * Main loop in ram - you need to have it in ram to avoid bus contention
     * for the rom with the SH2s.
     */
    do_main(); // never returns

    return 0;
}
