/*
 * sd_fs.c - CARTSD (build.sh CARTSD=1): the game's disc files from the Mega EverDrive PRO's SD card.
 *
 * The 32X+CD cartridge (CARTCD=1) reads its WADs from a disc in the Sega CD.  With CARTSD there is no
 * Sega CD: the same files are on the EverDrive's SD card, in the folder SD_FOLDER, and the 68000 reads
 * them through the EverDrive's MCU (krikzz's edio protocol, github.com/krikzz/mega-ed-pub, MIT; the
 * client after MicroNut99/SDCard-DeepStorage medpro/probe/src-md/edio.c, MIT, which measured it on the
 * console: 156-157 KB/s through the FIFO, the data right).  scd_fs.c and scd.c call these in place of
 * the Sega CD's file commands when sd_ok is set (crt0.s read_cdstate sets it, sd_probe).
 *
 * DIR.BIN in that folder is the listing of its files the game's WAD menu reads (tools/make_sd_dir.py):
 * entries as the Sega CD's ReadDir gives them - name, 0, size (4 bytes, big-endian), flags (1 byte).
 *
 * The rules (SDCard-DeepStorage medpro/README.md, section 3):
 *  - every access to the MCU's registers needs RV = 1, so this runs from work RAM (.data) with the
 *    68000's interrupts off while RV = 1 (its vectors are the cart's then);
 *  - while RV = 1 both SH2s keep off the cart: sd_park / sd_unpark (crt0.s: the sh2_wait / sh2_cont
 *    that D32XR uses for its save RAM) around every call that talks to the MCU;
 *  - every wait has a time limit: no MCU (another cart, an emulator without it) means no SD card,
 *    never a hang.
 */
#ifdef CARTSD
#include <stdint.h>

#define SD_ATTR __attribute__((section(".data"), aligned(2), noinline)) /* noinline: an inlined copy would run from the cart */

#define SD_FOLDER    "/DOOM32X_SDFX/"     /* a fixed folder (the firmware measured answers no ROM_PATH) */
#define SD_DIRFILE   "DIR.BIN"
#define SD_MAXFILES  12               /* DIR.BIN and the WADs (work RAM is nearly full) */
#define SD_NAMELEN   20

typedef volatile uint8_t  vu8;
typedef volatile uint16_t vu16;

#define ED_DATA   (*(vu8  *)0xA130D1)
#define ED_FSTAT  (*(vu16 *)0xA130D2)
#define ED_SYS    (*(vu16 *)0xA130D4)
#define ED_TIMER  (*(vu16 *)0xA130D6)

/* RV with the 68000's interrupts off, and the status register put back after (move.b, never clr.b) */
#define RV_ON(sr)  __asm__ volatile("move.w %%sr,%0\n\tmove.w #0x2700,%%sr\n\tmove.b #1,0xA15107" : "=d"(sr) : : "memory", "cc")
#define RV_OFF(sr) __asm__ volatile("move.b #0,0xA15107\n\tmove.w %0,%%sr" : : "d"(sr) : "memory", "cc")

#define WAIT_LIMIT  600000UL            /* ~3 s of FIFO polling */

#ifdef CARTSD_DIAG
/* CARTSD_DIAG=1 (build.sh): the Genesis backdrop colour at each step of the SD card's first use - a console that stops
   shows where (sd_diag: 0x0BGR) */
void sd_diag(uint16_t c)
{
    *(volatile uint32_t *)0xC00004 = 0xC0000000;    /* CRAM 0 */
    *(volatile uint16_t *)0xC00000 = c;
}
#define DIAG(c) sd_diag(c)
#else
#define DIAG(c) (void)0
#endif

extern void sd_park(void);              /* crt0.s: both SH2s wait in SDRAM (sh2_wait) */
extern void sd_unpark(void);            /* crt0.s: sh2_cont */
extern void bump_fm(void);              /* crt0.s: the FM music's buffer filled */
uint8_t sd_parked = 0;                  /* sd_park's: both SH2s wait now */

uint16_t sd_diagw[4];                   /* the probe's raw words (crt0.s read_cdstate -> COMM8, COMM12; gs_main.c shows them) */
uint16_t sd_ok = 0;                     /* 2 when the folder was found: read_cdstate ORs it into the state */
static int8_t sd_probed = 0;
static char sd_names[SD_MAXFILES][SD_NAMELEN];
static int32_t sd_sizes[SD_MAXFILES];
static int8_t sd_count = 0;
static int8_t sd_open_now = -1;         /* the file the MCU has open */
static int32_t sd_pos_now = 0;          /* the MCU's place in it */
static char sd_path[SD_NAMELEN + 16];
/* the strings used while RV = 1 are in work RAM: the cart's .rodata is not at 0x880000 then */
static char sd_folder[] = SD_FOLDER;
static char sd_dirfile[] = SD_DIRFILE;
static char sd_root[] = "/";

/* in work RAM: whatever runs with RV = 1 (the cart is not at 0x880000 then) */
static void put16(uint16_t v) SD_ATTR;
static void put32(uint32_t v) SD_ATTR;
static void ed_str(const char *s) SD_ATTR;
static int ed_rd(void *p, uint16_t n) SD_ATTR;
static int ed_rd_fb(uint8_t *d, uint16_t n) SD_ATTR;
static void fb_byte(uint8_t *d, uint8_t b) SD_ATTR;
static void ed_cmd(uint8_t c) SD_ATTR;
static void ed_flush(void) SD_ATTR;
static int ed_status(void) SD_ATTR;
static int ed_finfo(const char *p, int32_t *size) SD_ATTR;
#ifndef CARTX
static int ram_probe(int32_t *size) SD_ATTR;
static int ram_finfo(int32_t *size) SD_ATTR;
static int ram_select(int reopen, int32_t pos) SD_ATTR;
static int ram_block(uint8_t *d, uint16_t n) SD_ATTR;
#endif
static int ram_tomem(uint32_t dest, uint32_t max) SD_ATTR;
#ifndef CARTX
static int ram_piece(uint32_t fpos, uint32_t dest, uint32_t n, uint8_t *hdr) SD_ATTR;
#endif
#ifndef CARTX
static int ram_go(uint32_t dest, uint32_t size) SD_ATTR;
static int ram_song(uint32_t n) SD_ATTR;
static void ram_songrd(volatile uint16_t *d, uint32_t ofs, uint16_t n) SD_ATTR;
#endif
static void ram_roqwin(uint16_t bank) SD_ATTR;

static void put16(uint16_t v) { ED_DATA = (uint8_t)(v >> 8); ED_DATA = (uint8_t)v; }
static void put32(uint32_t v) { put16((uint16_t)(v >> 16)); put16((uint16_t)v); }
static void ed_str(const char *s) { uint16_t n = 0; while (s[n]) n++; put16(n); while (*s) ED_DATA = (uint8_t)*s++; }
static void ed_cmd(uint8_t c) { ED_DATA = '+'; ED_DATA = (uint8_t)('+' ^ 0xFF); ED_DATA = c; ED_DATA = (uint8_t)(c ^ 0xFF); }

/* n bytes from the MCU, a block at a time (krikzz's ed_fifo_rd); -1 after ~3 s with nothing there */
static int ed_rd(void *p, uint16_t n)
{
    uint8_t *d = p;
    while (n) {
        uint32_t w = 0;
        uint16_t k;
        while (((k = ED_FSTAT) & 0x8000) || (k & 0x7FF) == 0)
            if (++w > WAIT_LIMIT)
                return -1;
        k &= 0x7FF;
        if (k > n)
            k = n;
        n -= k;
        while (k--)
            *d++ = ED_DATA;
    }
    return 0;
}

/* n bytes from the MCU into the 32X's frame buffer, as words: the frame buffer drops a 0 byte the 68000 writes as a
   byte (scd.c scd_read_directory's word copy), so a byte on its own is put back into its word */
static void fb_byte(uint8_t *d, uint8_t b)
{
    volatile uint16_t *w = (volatile uint16_t *)((uintptr_t)d & ~1);
    uint16_t v = *w;
    *w = ((uintptr_t)d & 1) ? (uint16_t)((v & 0xFF00) | b) : (uint16_t)((v & 0x00FF) | (b << 8));
}

static int ed_rd_fb(uint8_t *d, uint16_t n)
{
    while (n) {
        uint32_t w = 0;
        uint16_t k;
        while (((k = ED_FSTAT) & 0x8000) || (k & 0x7FF) == 0)
            if (++w > WAIT_LIMIT)
                return -1;
        k &= 0x7FF;
        if (k > n)
            k = n;
        n -= k;
        if ((uintptr_t)d & 1) {
            fb_byte(d++, ED_DATA);
            k--;
        }
        for (; k > 1; k -= 2, d += 2) {
            uint8_t hi = ED_DATA;
            *(volatile uint16_t *)d = (uint16_t)(hi << 8 | ED_DATA);
        }
        if (k)
            fb_byte(d++, ED_DATA);
    }
    return 0;
}

/* two zero bytes, 10 ms of the MCU's timer, then whatever came thrown away (krikzz's ed_fifo_flush) */
static void ed_flush(void)
{
    uint32_t i;
    uint16_t t0;
    ED_DATA = 0;
    ED_DATA = 0;
    t0 = ED_TIMER;
    for (i = 0; i < 400000 && (uint16_t)(ED_TIMER - t0) < 10; i++) { }
    for (i = 0; i < 8192 && !(ED_FSTAT & 0x8000); i++)
        (void)ED_DATA;
}

/* the previous command's result (0 = done); -1: no MCU, or not its answer (0xA5) */
static int ed_status(void)
{
    uint8_t s[2];
    ed_cmd(0x10);
    if (ed_rd(s, 2))
        return -1;
    if (s[0] != 0xA5 && s[0] != 0x5A)  /* (krikzz's everdrive.h: STATUS_KEY_OLD 0xA5, STATUS_KEY 0x5A) */
        return -1;
    return s[1];
}

/* FINFO: 0 and the size, else the result */
static int ed_finfo(const char *p, int32_t *size)
{
    uint8_t r, inf[9];
    uint16_t n;
    ed_cmd(0xD0);
    ed_str(p);
    if (ed_rd(&r, 1))
        return -1;
    if (r)
        return r;
    if (ed_rd(inf, 9) || ed_rd(&n, 2))
        return -1;
    while (n) {
        uint8_t x;
        if (ed_rd(&x, 1))
            return -1;
        n--;
    }
    *size = (int32_t)((uint32_t)inf[0] << 24 | (uint32_t)inf[1] << 16 | (uint32_t)inf[2] << 8 | inf[3]);
    return 0;
}

/* ---- with RV = 1, in work RAM: sd_path is the file (sd_make_path, before) ---- */
#ifdef CARTX
#include "x7_sd.h"

/* The save (D32XR's 10 slots of 200 bytes) is DOOM32X.SAV on the card (tools/make_x7sav.py): the X7's own save area does
   not survive a power-off (the X7 probe, run 7A08).  Two copies of 4 sectors, each "D32XSAV1", the sector's place (0-3),
   the sum of its data, 500 bytes of data; one sector at a time is in RAM.  The file is never made or moved, the FAT
   never written: only a sector that carries the magic already is written over. */
#define X7_SAVLEN  2000
#define X7_SAVSECS 8

uint8_t sd_nobump = 0;          /* the music's own load (vgm.c): bump_fm would read a half-filled buffer */
static uint32_t x_sav[X7_SAVSECS];      /* DOOM32X.SAV's sectors on the card; 0: no file - nothing is saved */
static uint16_t x_sb[256];              /* the sector in RAM: 6 words, 500 bytes */
static uint8_t x_sk = 0xFF;     /* which (0-3), 0xFF none */
static uint8_t x_sdirty;
static char x_savname[] = "DOOM32X.SAV";
static char x_sndname[] = "SOUNDS.WAD";
static uint16_t x_magic[4] = { 0x4433, 0x3258, 0x5341, 0x5631 };      /* D32XSAV1 */

/* sd_path's last part */
static const char *x_file(void)
{
    const char *n = sd_path;
    int i;
    for (i = 0; sd_path[i]; i++)
        if (sd_path[i] == '/') n = &sd_path[i + 1];
    return n;
}

/* where DOOM32X.SAV's sectors are */
static void x_savfind(void)
{
    uint16_t k;
    for (k = 0; k < X7_SAVSECS; k++) x_sav[k] = 0;
    if (x_find(x_dir, x_savname, 0) == 0 && xn_size >= X7_SAVSECS * 512UL) {
        xf_first = xn_clu; xe_n = 0;
        for (k = 0; k < X7_SAVSECS; k++) x_sav[k] = x_map(k);
        xe_n = 0;
    }
    x_sk = 0xFF;
}

/* x_sb is a whole sector of the save, place k */
static int x_savok(uint16_t k)
{
    uint16_t i, sum = 0;
    for (i = 0; i < 4; i++) if (x_sb[i] != x_magic[i]) return 0;
    for (i = 6; i < 256; i++) sum += x_sb[i];
    return x_sb[4] == k && x_sb[5] == sum;
}

/* sector k (0-3) of the save into x_sb: its first copy, or the second when that one is damaged, or empty */
static void ram_savget(uint16_t k)
{
    uint16_t c, i;
    int ok = 0;
    for (c = 0; c < X7_SAVSECS && !ok; c += 4)
        if (x_sav[c + k] && g_words(x_sav[c + k], 0, x_sb, 256) == 0)
            ok = x_savok(k);
    if (!ok) for (i = 0; i < 256; i++) x_sb[i] = 0;
    x_sk = (uint8_t)k;
    x_sdirty = 0;
}

/* x_sb to both of its copies on the card; 0 = saved */
static int ram_savput(void)
{
    uint16_t h[4], c, i, sum = 0;
    int r = -1, bad;
    if (x_sk > 3)
        return -1;
    for (i = 0; i < 4; i++) x_sb[i] = x_magic[i];
    for (i = 6; i < 256; i++) sum += x_sb[i];
    x_sb[4] = x_sk;
    x_sb[5] = sum;
    for (c = 0; c < X7_SAVSECS; c += 4) {
        uint32_t l = x_sav[c + x_sk];
        if (!l || g_words(l, 0, h, 4)) continue;
        for (i = 0, bad = 0; i < 4; i++) if (h[i] != x_magic[i]) bad = 1;
        if (!bad && g_write(l, x_sb) == 0) r = 0;
    }
    x_sdirty = 0;
    return r;
}

/* X7 V6 (23 Dec 2026): the FMV intro, in one piece in banks 8 and 9 (the cache's first two, empty again after it) */
static int g_put(uint32_t lba, uint16_t bank, uint32_t off) SD_ATTR;
static int g_put(uint32_t lba, uint16_t bank, uint32_t off)
{
    uint16_t sr;
    int r;
    RV_ON(sr);
    r = st_seek(lba, 0);
    if (!r) {
        X_CTRL1(bank);
        X_CTRL0(0xE000);
        r = st_words((uint16_t *)(uintptr_t)(0x080000UL + off), 256);
        X_CTRL0(0xC000);
        X_CTRL1(1);
    }
    RV_OFF(sr);
    return r;
}

/* (the PRO's client has these in work RAM; here they run from the cart) */
static int x7_probe(int32_t *size)
{
    int r;
    sd_diagw[0] = 0x5837;               /* X7 */
    r = x_init();
    if (r) r = x_init();
    if (!r) {
        r = x_mount();
        if (!r) {
            if (x_find(x_dir, x_sndname, 0) == 0 && xn_size >= 0x8000) {
                x_calibrate(x_lba(xn_clu));
                x_cinit();
                x_ctest(x_lba(xn_clu));
            }
            x_savfind();
            r = x_find(x_dir, x_file(), 0);
            if (!r) *size = (int32_t)xn_size;
        }
    }
    sd_diagw[1] = (uint16_t)r;
    sd_diagw[2] = (uint16_t)(x_hc << 8 | x_fast);
    sd_diagw[3] = (uint16_t)(x_cbanks << 8 | 1u << x_spc);
    g_close();
    return r ? -1 : 0;
}

static int x7_finfo(int32_t *size)
{
    int r = x_find(x_dir, x_file(), 0);
    if (!r) *size = (int32_t)xn_size;
    return r;
}

static int x7_select(int reopen, int32_t pos)
{
    int r = 0;
    if (reopen) {
        r = x_find(x_dir, x_file(), 0);
        xf_first = xn_clu;
        xe_n = 0;
        xf_pos = 0;
    }
    if (pos >= 0)
        xf_pos = (uint32_t)pos;
    return r;
}

/* n (<= 512) bytes of the open file straight into d: 0 = done; a read that fails is tried once more from the start */
static int x7_block(uint8_t *d, uint16_t n)
{
    int r = x_read(xf_pos, d, n);
    if (r) {
        g_close();
        r = x_init();
        if (!r) r = x_read(xf_pos, d, n);
    }
    if (!r) xf_pos += n;
    return r;
}

/* the open file (at most 1 MB) into banks 8 and 9 in one piece: 0 = there */
static int x7_tomem(void)
{
    uint32_t k, n = (xn_size + 511) >> 9;
    if (n > 2048)
        return -1;
    for (k = 0; k < n; k++) {
        uint32_t l = x_map(k);
        uint16_t b = (uint16_t)(X_CBANK + (k >> 10));
        uint32_t o = (k & 1023) << 9;
        if (!l)
            return -1;
        if (g_put(l, b, o)) {
            g_close();
            if (x_init() || g_put(l, b, o))
                return -1;
        }
    }
    g_close();
    return 0;
}
#define ram_probe  x7_probe
#define ram_finfo  x7_finfo
#define ram_select x7_select
#define ram_block  x7_block
#else

/* the MCU there, the card mounted, sd_path's size: 0, else -1.  V1F: the first status after the game starts may not
   answer (SDCard-DeepStorage's probe, its first console run: "the first status was not A5xx, the next one was"; V1E on
   the console: SYSSTAT 55A0, FIFOSTAT C000, the status never answered) - up to four tries, each one's first byte kept */
static int ram_probe(int32_t *size)
{
    uint16_t sr;
    uint8_t args = 0, b[4] = {0xEE, 0xEE, 0xEE, 0xEE};
    int r = -1, k, ok = 0;
    RV_ON(sr);
    sd_diagw[0] = ED_SYS;               /* 0x55Ax: the registers answer (open bus otherwise) */
    sd_diagw[1] = ED_FSTAT;
    for (k = 0; k < 4 && !ok; k++) {
        uint8_t s2[2];
        ed_flush();
        ed_cmd(0x10);
        if (k == 0)
            sd_diagw[1] = ED_FSTAT;     /* right after the first command's 4 bytes: what the FIFO holds */
        if (ed_rd(s2, 2) == 0) {
            b[k] = s2[0];
            ok = s2[0] == 0xA5 || s2[0] == 0x5A;
        }
    }
    sd_diagw[2] = (uint16_t)(b[0] << 8 | b[1]);
    sd_diagw[3] = (uint16_t)(b[2] << 8 | b[3]);
    if (ok) {
        ed_flush();
        ed_cmd(0xC5);                   /* DIR_LD "/": is the card mounted? (krikzz's ed_init) */
        ED_DATA = args;
        ed_str(sd_root);
        if (ed_status() != 0) {
            ed_cmd(0xC0);               /* DISK_INIT if not */
            (void)ed_status();
        }
        r = ed_finfo(sd_path, size);
        if (r)
            ed_flush();
        sd_diagw[1] = (uint16_t)(0xF000 | (r & 0xFFF));   /* FINFO's result */
    }
    RV_OFF(sr);
    return r ? -1 : 0;
}

static int ram_finfo(int32_t *size)
{
    uint16_t sr;
    int r;
    RV_ON(sr);
    r = ed_finfo(sd_path, size);
    if (r)
        ed_flush();
    RV_OFF(sr);
    return r;
}

/* reopen: close the MCU's file, open sd_path; then FPTR pos (pos < 0: none).  0 = done */
static int ram_select(int reopen, int32_t pos)
{
    uint16_t sr;
    int r = 0;
    RV_ON(sr);
    if (reopen) {
        if (sd_open_now >= 0) {
            ed_cmd(0xCE);               /* FCLOSE */
            (void)ed_status();
        }
        ed_cmd(0xC9);                   /* FOPN, FA_READ */
        ED_DATA = 0x01;
        ed_str(sd_path);
        r = ed_status();
    }
    if (!r && pos >= 0) {
        ed_cmd(0xCF);                   /* FPTR */
        put32((uint32_t)pos);
        r = ed_status();
    }
    if (r)
        ed_flush();
    RV_OFF(sr);
    return r;
}

/* one FRD of n (<= 512) bytes straight into the 32X's frame buffer: 0 = done */
static int ram_block(uint8_t *d, uint16_t n)
{
    uint16_t sr;
    uint8_t r;
    int bad;
    RV_ON(sr);
    ed_cmd(0xCA);
    put32(n);
    bad = ed_rd(&r, 1) || r || ed_rd_fb(d, n);
    if (bad)
        ed_flush();
    RV_OFF(sr);
    return bad;
}

/* fpga/doomsfx (21 Dec 2026): SFXBANK.BIN copied by the MCU straight into the second PSRAM (FCI 0x800000, cart bank 16:
   DOOM's 4 MB never maps it), where the FPGA's sound core reads it; the SH2s are parked (a copy owns the cart: the
   SDCard-DeepStorage rules). krikzz's ed_halt_app as the DeepStorage probe: SYSSTAT 2, the go byte, then SYSSTAT's strobe
   (55A8 then 55A0) with bit 1 (busy) clear. 0 = copied, else what failed */
uint8_t sd_nobump = 0;                  /* the music's own load (vgm.c): bump_fm would read a half-filled buffer */
static char sd_bankfile[] = "SFXBANK.BIN";
uint16_t sd_bank_st = 0xFFFF;           /* (for a diagnostic) */
/* the file sd_path into the cart at dest (FCI address), at most max bytes; 0 = copied (also used for MUSnn.BIN) */
static int ram_go(uint32_t dest, uint32_t size)      /* (RV = 1, the file open and at its place) */
{
    uint16_t s;
    uint32_t n;
    ed_cmd(0xCB); put32(dest); put32(size);             /* FRD_MEM */
    ED_SYS = 0x02;
    ED_DATA = 0;
    for (n = 0; n < 9000000UL; n++) {
        s = ED_SYS; if ((s & 0xFFF8) != 0x55A8) continue;
        s = ED_SYS; if ((s & 0xFFF8) != 0x55A0) continue;
        if (!(s & 0x02))
            return 0;
    }
    return 0x300;
}

static int ram_tomem(uint32_t dest, uint32_t max)
{
    uint16_t sr;
    int32_t size = 0;
    int r;
    RV_ON(sr);
    r = ed_finfo(sd_path, &size);
    if (r || size <= 0) { ed_flush(); RV_OFF(sr); return r ? r : 0x100; }
    if ((uint32_t)size > max) { ed_flush(); RV_OFF(sr); return 0x400; }
    ed_cmd(0xC9); ED_DATA = 0x01; ed_str(sd_path);     /* FOPN, FA_READ */
    r = ed_status();
    if (r) { ed_flush(); RV_OFF(sr); return 0x200 | r; }
    r = ram_go(dest, (uint32_t)size);
    ed_cmd(0xCE);                       /* FCLOSE */
    (void)ed_status();
    ed_flush();
    RV_OFF(sr);
    return r;
}

/* V12 (23 Dec 2026, the owner: "add FM music back"): a WAD's FM song with no Sega CD, so no Word RAM to keep it in.  The
   MCU copies it into the first PSRAM's free half (FCI 0x400000, cart bank 8: DOOM's 4 MB are banks 0-7), and the 68000
   reads it from there a piece at a time (vgm.c song_need): window 6 (cart 0x300000) shows bank 8 for that copy only, both
   SH2s waiting in SDRAM */
#define SONG_FCI    0x400000UL
#define SONG_BANK   8
#define CTRL6       (*(volatile uint16_t *)0xA130FC)

/* n bytes from the open file's place (ram_select) to the song's */
static int ram_song(uint32_t n)
{
    uint16_t sr;
    int r;
    RV_ON(sr);
    r = ram_go(SONG_FCI, n);
    if (!r)
        r = ed_status();
    if (r)
        ed_flush();
    RV_OFF(sr);
    return r;
}

/* n (even) bytes of the song from ofs (even) to d (even) */
static void ram_songrd(volatile uint16_t *d, uint32_t ofs, uint16_t n)
{
    uint16_t sr;
    volatile uint16_t *s = (volatile uint16_t *)(0x300000UL + ofs);
    RV_ON(sr);
    CTRL6 = SONG_BANK;
    for (n >>= 1; n; n--)
        *d++ = *s++;
    CTRL6 = 6;
    RV_OFF(sr);
}

#endif /* CARTX */

/* the cart's 0x200000-0x2FFFFF: 8 = the video (the song's place), 4 = the IWAD */
static void ram_roqwin(uint16_t bank)
{
    uint16_t sr;
    RV_ON(sr);
    *(volatile uint16_t *)0xA130F8 = bank;
    *(volatile uint16_t *)0xA130FA = bank + 1;
    RV_OFF(sr);
}


/* ---- from the cart (RV = 0) ---- */

/* SD_FOLDER + the name the game gives (a leading '/' and an ISO ";1" left out) into sd_path; 0 if too long */
static int sd_make_path(const char *name)
{
    int i = 0, j;
    const char *f = sd_folder;
    while (*name == '/' || *name == '\\')
        name++;
    for (j = 0; f[j]; j++)
        sd_path[i++] = f[j];
    for (j = 0; name[j] && name[j] != ';'; j++) {
        if (i >= (int)sizeof(sd_path) - 1)
            return 0;
        sd_path[i++] = name[j] == '\\' ? '/' : name[j];
    }
    sd_path[i] = 0;
    return j > 0;
}

/* fpga/doomsfx kit 3 (22 Dec 2026): the CD tracks as files, for the FPGA's music voice when there is no disc - MUSnn.BIN
   (fpga/doomsfx/tools/make_music.py: the IDKFA disc's track nn, IMA ADPCM at 22,050 Hz), copied into the second PSRAM
   at 0xA00000 (its word 0x100000, where the core reads music), at most 4 MB. sd_mus_tracks: the disc's track count as
   read_cdstate gives it (the data track 1 and MUS02.BIN on until the first missing), 0 for none */
uint16_t sd_mus_tracks = 0;
uint16_t sd_mus_st = 0xFFFF;            /* (for a diagnostic) */
#ifdef CARTX
/* CARTX (the X series): no FPGA to play them */
uint16_t sd_music(uint32_t track) { (void)track; return 0; }
uint32_t sd_stream_piece(void) { return 0; }
uint32_t sd_stream_piece_t(void) { return 0; }
uint16_t sd_sfxpack(uint32_t n) { (void)n; return 0; }
#else
static char sd_musname[] = "MUS00.BIN";
static void sd_mus_name(int n) { sd_musname[3] = (char)('0' + n / 10); sd_musname[4] = (char)('0' + n % 10); sd_make_path(sd_musname); }

/* (SH2s parked) */
static void sd_mus_count(void)
{
    int32_t size;
    int n, r;
    for (n = 2; n < 64; n++) {
        sd_mus_name(n);
        size = 0;
        r = ram_finfo(&size);           /* (from work RAM: the cart is gone while RV = 1) */
        if (r || size <= 0)
            break;
    }
    sd_mus_tracks = n > 2 ? (uint16_t)(n - 1) : 0;
}

/* ---- fpga/doomsfx kit 5 (V16, 24 Dec 2026, the owner: stereo, nothing cut): the track STREAMED -------------------------
   The core plays the file as it comes through the cart's SRAM chip (512 KB at the MCU's 0x1000000: a ring; krikzz's SSF
   mapper does not use that chip, and the effects' bank in the PSRAM is not touched).  sd_music with bit 13 opens the
   track and puts its first pieces at the ring's start; crt0.s stream_piece (the SH2 asks when the ring has room:
   marssound.c fx_stream_feed) the next 8 KB after the last, round the ring; at the file's end with bit 12 (loop) its
   samples again from byte 8.  Each piece: the SH2s parked, the MCU's file closed, the track opened, FPTR, the MCU's own
   copy (about 8 ms), closed.  A piece's size comes back in COMM8 (0: the track is over, or the card failed). */
#define MS_RING   0x80000UL
#define MS_PIECE  0x2000UL          /* 8 KB: under 2 ms of the MCU's copy - the core's queue holds 5.8 ms of a 44,100 Hz
                                       stereo track (V18) */
#define MS_OPEN   100               /* sd_open_now: the MCU's open file is the track (V18: it stays open between pieces) */
static uint8_t  ms_on = 0, ms_loop = 0, ms_track = 0;
static uint32_t ms_pos = 0, ms_w = 0, ms_end = 0;      /* the file's place, the ring's, the end of the file's samples */
static uint32_t ms_fp = 0xFFFFFFFFUL;                  /* where the MCU's file pointer is (V18) */

/* (RV = 1, in work RAM) sd_path's n bytes from fpos into the cart's memory at dest; hdr: the file's first 8 bytes too */
static int ram_piece(uint32_t fpos, uint32_t dest, uint32_t n, uint8_t *hdr)
{
    uint16_t sr;
    uint8_t r1;
    int r;
    RV_ON(sr);
    r = 0;
    if (sd_open_now != MS_OPEN || hdr) {            /* V18: the track stays open from piece to piece - opened only when
                                                       another file was read since (a WAD: sd_read closes this one) */
        if (sd_open_now >= 0) {
            ed_cmd(0xCE);               /* FCLOSE */
            (void)ed_status();
        }
        ed_cmd(0xC9); ED_DATA = 0x01; ed_str(sd_path);     /* FOPN, FA_READ */
        r = ed_status();
        ms_fp = 0;
    }
    if (!r && hdr) {
        ed_cmd(0xCA); put32(8);         /* FRD: the header */
        if (ed_rd(&r1, 1) || r1 || ed_rd(hdr, 8))
            r = 0x500;
        ms_fp = 8;
    }
    if (!r && n && ms_fp != fpos) {     /* (the pieces follow each other: the pointer is moved only at a loop) */
        ed_cmd(0xCF); put32(fpos);      /* FPTR */
        r = ed_status();
    }
    if (!r && n) {
        r = ram_go(dest, n);
        ms_fp = fpos + n;
    }
    if (r) {
        ed_cmd(0xCE);
        (void)ed_status();
        ed_flush();
        ms_fp = 0xFFFFFFFFUL;
    }
    RV_OFF(sr);
    sd_open_now = r ? -1 : MS_OPEN;
    return r;
}

/* V18: the line the Genesis' VDP is drawing, 0 to 261 (NTSC) or 312 (PAL), from its V counter - which counts 0x00-0xEA
   then 0xE5-0xFF (NTSC), 0x00-0x102 then 0x1CA-0x1FF (PAL): a value that comes twice is taken as its first time */
uint32_t sd_stream_piece(void);
static uint16_t ms_line(void)
{
    uint16_t v = *(volatile uint8_t *)0xC00008;
    if (*(volatile uint8_t *)0xA10001 & 0x40)       /* PAL */
        return v;
    return v > 0xEA ? v + 6 : v;
}

/* crt0.s stream_piece (V18): the next piece, and how long the SH2s stood still for it - the Genesis' lines (63.6 us each)
   from before they were parked to after they were let go, in the high word; the piece's size in the low one */
uint32_t sd_stream_piece_t(void)
{
    uint16_t pal = *(volatile uint8_t *)0xA10001 & 0x40, a = ms_line(), b, d;
    uint32_t n = sd_stream_piece();
    b = ms_line();
    if (b >= a) d = b - a;
    else d = b + (pal ? 313 : 262) - a;
    return ((uint32_t)d << 16) | n;
}

/* the next piece of the stream into the ring; its size (0: none) */
uint32_t sd_stream_piece(void)
{
    uint32_t n;
    int r;
    if (!ms_on)
        return 0;
    n = ms_end - ms_pos;
    if (n > MS_PIECE) n = MS_PIECE;
    if (n > MS_RING - ms_w) n = MS_RING - ms_w;
    sd_mus_name(ms_track);
    sd_park();
    r = ram_piece(ms_pos, 0x1000000UL + ms_w, n, 0);
    sd_unpark();
    if (r) {
        sd_mus_st = (uint16_t)r;
        ms_on = 0;
        return 0;
    }
    ms_pos += n;
    ms_w = (ms_w + n) & (MS_RING - 1);
    if (ms_pos >= ms_end) {
        if (ms_loop) ms_pos = 8;        /* the samples again (the core's decoders start again there) */
        else ms_on = 0;
    }
    return n;
}

static uint16_t sd_stream_open(uint32_t track, int loop)
{
    uint8_t h[8];
    uint32_t len, words;
    int r;
    ms_on = 0;
    sd_mus_name((int)track);
    sd_park();
    r = ram_piece(0, 0, 0, h);          /* the header: 'MU', bit 0 of word 1 stereo, the count of samples (frames) */
    sd_unpark();
    if (r || h[0] != 0x4D || h[1] != 0x55)
        return 0;
    len = (uint32_t)h[4] << 24 | (uint32_t)h[5] << 16 | (uint32_t)h[6] << 8 | h[7];
    words = (h[3] & 1) ? (len + 1) >> 1 : (len + 3) >> 2;      /* a word: two stereo frames, or four mono samples */
    if (!words)
        return 0;
    ms_end = 8 + (words << 1);
    ms_pos = 0; ms_w = 0; ms_loop = (uint8_t)loop; ms_track = (uint8_t)track; ms_on = 1;
    {   /* the first 256 KB (12 s of a stereo track) before it plays: a level's load right after the song's start, or a
           slow tic, must not let the core run past what is in the ring.  COMM8: how much is there */
        uint32_t got = 0, n;
        while (got < 0x60000UL && (n = sd_stream_piece()) != 0)        /* (V18: 384 KB - 8.7 s at 44,100 Hz) */
            got += n;
        *(volatile uint32_t *)0xA15128 = got;
        return got ? 0x4D55 : 0;
    }
}

/* crt0.s start_cd: track n's file into the cart; 0x4D55 when it is there, else 0.  Bit 13: as a stream (bit 12: loop) */
uint16_t sd_music(uint32_t track)
{
    if (track & 0x2000) {
        if (!sd_ok || (track & 0xFF) < 2 || (track & 0xFF) > sd_mus_tracks)
            return 0;
        return sd_stream_open(track & 0xFF, (track & 0x1000) != 0);
    }
    ms_on = 0;
    if (!sd_ok || track < 2 || track > sd_mus_tracks)
        return 0;
    sd_mus_name((int)track);
    sd_park();
    sd_mus_st = (uint16_t)ram_tomem(0xA00000UL, 0x400000UL);
    sd_open_now = -1;                   /* (the MCU's open file closed) */
    sd_unpark();
    return sd_mus_st ? 0 : 0x4D55;
}

/* crt0.s sfx_pack (22 Dec 2026, the owner: the sound packs in the Audio options): bank n (0 SFXBANK.BIN, the game's own;
   1 SFXPK.BIN, Perkristian's; 2 SFXBR.BIN, Brutal's: fpga/doomsfx/tools/make_sfxbank.py --pack) over the one in the
   second PSRAM (0x800000, 2 MB at most). A missing file leaves the bank as it was. 0x5342 when copied, else 0 */
/* vgm.c: the song (length bytes at pos of file id) into the cart: 0 = there */
int sd_song(int id, int32_t pos, int32_t length)
{
    int r;
    if (id < 0 || id >= sd_count || pos < 0 || length <= 0 || length > 0x80000 || pos + length > sd_sizes[id])
        return -1;
    if (!sd_make_path(sd_names[id]))
        return -1;
    sd_park();
    r = ram_select(sd_open_now != id, pos);
    if (!r)
        r = ram_song((uint32_t)length);
    sd_open_now = r ? -1 : id;
    sd_pos_now = -1;                    /* (the MCU's place: after the song, set again by the next read) */
    sd_unpark();
    return r;
}

/* vgm.c: n bytes of it to d, the SH2s parked for the copy unless they are already */
void sd_songrd(void *d, uint32_t ofs, uint16_t n)
{
    uint8_t p = sd_parked;
    if (!p)
        sd_park();
    ram_songrd(d, ofs, n);
    if (!p)
        sd_unpark();
}

static char sd_bank1[] = "SFXPK.BIN";
static char sd_bank2[] = "SFXBR.BIN";
uint16_t sd_sfxpack(uint32_t n)
{
    int r;
    if (!sd_ok || n > 2)
        return 0;
    sd_make_path(n == 1 ? sd_bank1 : n == 2 ? sd_bank2 : sd_bankfile);
    sd_park();
    r = ram_tomem(0x800000UL, 0x200000UL);
    sd_open_now = -1;
    sd_unpark();
    return r ? 0 : 0x5342;
}

#endif

/* scd_roq.c: the file opened last (the video: sd_path is still its own) into the cart and into view: 0 = there */
int sd_roq(void)
{
    int r;
    sd_count--;                         /* (not kept among the open files) */
    sd_park();
#ifdef CARTX
    r = ram_select(1, 0);
    if (!r)
        r = x7_tomem();
#else
    r = ram_tomem(0x400000UL, 0x100000UL);
#endif
    sd_open_now = -1;
    if (!r)
        ram_roqwin(8);
    sd_unpark();
    return r;
}

void sd_roq_end(void)
{
    sd_park();
    ram_roqwin(4);
#ifdef CARTX
    g_cclear(X_CBANK);                  /* the cache's again, with nothing in them */
    g_cclear(X_CBANK + 1);
#endif
    sd_unpark();
}

/* once: is there an MCU, and the folder's DIR.BIN?  sd_ok = 2 if so */
uint16_t sd_probe(void)
{
    int32_t size = 0;

    if (sd_probed)
        return sd_ok;
    sd_probed = 1;
    sd_make_path(sd_dirfile);
    DIAG(0x00EE);                       /* yellow: the probe starts */
    sd_park();
    DIAG(0x0E0E);                       /* magenta: both SH2s parked */
    if (ram_probe(&size) == 0 && size > 0)
        sd_ok = 2;
#ifndef CARTX
    if (sd_ok) {                        /* the FPGA's sounds (fpga/doomsfx): harmless without its core */
        sd_make_path(sd_bankfile);
        sd_bank_st = (uint16_t)ram_tomem(0x800000UL, 0x200000UL);
        sd_open_now = -1;
        sd_mus_count();
    }
#endif
    DIAG(sd_ok ? 0x0EE0 : 0x000E);      /* cyan: DIR.BIN found / red: not found */
    sd_unpark();
    DIAG(sd_ok ? 0x00E0 : 0x0006);      /* green: the SH2s running again (dark red: without the card) */
    return sd_ok;
}

/* the file's id (>= 0) or -1; nothing is read yet */
int32_t sd_open(const char *name)
{
    int32_t size = 0;
    int i, j, r;

    if (!sd_ok)
        return -1;
    while (*name == '/' || *name == '\\')
        name++;
    for (i = 0; i < sd_count; i++) {
        for (j = 0; name[j] && name[j] != ';' && sd_names[i][j]; j++) {
            char a = name[j], b = sd_names[i][j];
            if (a >= 'a' && a <= 'z') a -= 32;
            if (b >= 'a' && b <= 'z') b -= 32;
            if (a != b)
                break;
        }
        if ((!name[j] || name[j] == ';') && !sd_names[i][j])
            return i;
    }
    if (sd_count >= SD_MAXFILES)
        return -1;
    /* SOUNDS.WAD is read too (21 Dec 2026, the owner: the Sega CD for its audio): with a Sega CD attached the game loads
       Fusion's effects into its PCM chip, as the 32X+CD build does */
    /* the FMV (VIDEO/IDLOGO.ROQ): the PRO has it as IDLOGO.ROQ beside the WADs (V12, sd_roq), the X series too
       (X7 V6) when the cart has the memory for it past the game's 4 MB */
    for (j = 0; name[j]; j++)
        ;
    if (j >= 4 && name[j - 4] == '.' && (name[j - 3] | 32) == 'r' && (name[j - 2] | 32) == 'o' && (name[j - 1] | 32) == 'q') {
#ifdef CARTX
        if (x_cbanks < 2)
            return -1;
#endif
        while (j && name[j - 1] != '/')
            j--;
        name += j;
    }
    if (!sd_make_path(name))
        return -1;

    sd_park();
    r = ram_finfo(&size);
    sd_unpark();
    if (r || size < 0)
        return -1;

    i = sd_count;
    for (j = 0; j < SD_NAMELEN - 1 && name[j] && name[j] != ';'; j++)
        sd_names[i][j] = name[j];
    sd_names[i][j] = 0;
    sd_sizes[i] = size;
    sd_count++;
    return i;
}

int32_t sd_length(int id)
{
    if (id < 0 || id >= sd_count)
        return -1;
    return sd_sizes[id];
}

/* len bytes of file id from pos into dst (the 32X's frame buffer); the bytes read, -1 on an error */
int32_t sd_read(int id, int32_t pos, void *dst, int32_t len)
{
    uint8_t *d = dst;
    int32_t done = 0;
    int reopen;

    if (id < 0 || id >= sd_count)
        return -1;
    if (pos + len > sd_sizes[id])
        len = sd_sizes[id] - pos;
    if (len <= 0)
        return 0;

    reopen = sd_open_now != id;
    if (reopen && !sd_make_path(sd_names[id]))
        return -1;
    sd_park();
    if (reopen || sd_pos_now != pos) {
        if (ram_select(reopen, reopen && pos == 0 ? -1 : pos)) {
            sd_open_now = -1;
            sd_unpark();
            return -1;
        }
        sd_open_now = id;
        sd_pos_now = pos;
    }
    while (done < len) {
        uint16_t n = len - done > 512 ? 512 : (uint16_t)(len - done);
        if (ram_block(d, n)) {
            sd_open_now = -1;
            break;
        }
        d += n;
        done += n;
        sd_pos_now += n;
        if (!sd_nobump && !(done & 0x7FF))      /* the FM music goes on while a level loads */
            bump_fm();
    }
    sd_unpark();
    return done;
}

#ifdef CARTX
/* crt0.s read_sram / write_sram / x7_commit_req (commands 1, 2, 15) */
static void sav_at(uint16_t k)
{
    if (k == x_sk)
        return;
    if (x_sdirty)
        (void)ram_savput();
    ram_savget(k);
}

uint16_t x7_sav_rd(uint32_t off)
{
    uint16_t k, r;
    if (off >= X7_SAVLEN || !sd_probe())
        return 0;
    k = (uint16_t)off / 500;
    if (k != x_sk) { sd_park(); sav_at(k); sd_unpark(); }
    r = ((uint8_t *)x_sb)[12 + (uint16_t)off % 500];
    return r;
}

void x7_sav_wr(uint32_t off, uint32_t v)
{
    uint16_t k;
    uint8_t *p;
    if (off >= X7_SAVLEN || !sd_probe())
        return;
    k = (uint16_t)off / 500;
    if (k != x_sk) { sd_park(); sav_at(k); sd_unpark(); }
    p = (uint8_t *)x_sb + 12 + (uint16_t)off % 500;
    if (*p != (uint8_t)v) { *p = (uint8_t)v; x_sdirty = 1; }
}

void x7_sav_commit(void)
{
    if (!x_sdirty)
        return;
    sd_park();
    (void)ram_savput();
    sd_unpark();
}
#endif

/* the folder's listing for the root ("/"), as the Sega CD's ReadDir gives it: (length << 32) | entries.
   buf holds the path on entry (the 32X's frame buffer), the listing after. */
int64_t sd_dir(char *buf)
{
    union {
        int32_t ln[2];
        int64_t value;
    } res;
    int32_t len, i;
    int id, n = 0;

    res.ln[0] = 0;
    res.ln[1] = 0;
    for (i = 0; buf[i] == '/' || buf[i] == '.'; i++)
        ;
    if (buf[i])                         /* only the root: the WADs' folder */
        return res.value;
    id = sd_open(sd_dirfile);
    if (id < 0)
        return res.value;
    len = sd_length(id);
    if (sd_read(id, 0, buf, len) != len)
        return res.value;
    for (i = 0; i < len; ) {           /* count the entries: name, 0, 4 bytes of size, 1 of flags */
        while (i < len && buf[i])
            i++;
        i += 1 + 4 + 1;
        n++;
    }
    res.ln[0] = len;
    res.ln[1] = n;
    return res.value;
}
#endif
