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

#define SD_FOLDER    "/DOOM32XSD/"     /* a fixed folder (the firmware measured answers no ROM_PATH) */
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
static int ram_probe(int32_t *size) SD_ATTR;
static int ram_finfo(int32_t *size) SD_ATTR;
static int ram_select(int reopen, int32_t pos) SD_ATTR;
static int ram_block(uint8_t *d, uint16_t n) SD_ATTR;
static int ram_tomem(uint32_t dest, uint32_t max) SD_ATTR;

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
/* CARTX (build.sh CARTX=1, 22 Dec 2026, the owner: DOOM on the Mega EverDrive X7 with no Sega CD): the X series has no
   MCU that reads files for the game (SDCard-DeepStorage xseries/), so the files are packed into the ROM itself, after
   the game's 4 MB (tools/make_romfs.py), and read here by the 68000 through the mapper's window 1 (cart 0x080000-0x0FFFFF,
   CTRL1 = the 512 KB bank) with RV = 1, both SH2s parked - as the X7 probe (run 7A07) read and checked banks on the
   console.  The same sd_* calls as the SD card's, so scd_fs.c / scd.c / crt0.s are the CARTSD build's.
   The table (rfs_base): 'RFS1', the count (32 bits), then per file 24 bytes of name (0-padded), the cart offset and the
   size (32 bits each, big-endian). */
/* the table: at the start of the first 512 KB bank after the game (bank 8 or later: with the SSF mapper the game
   itself reaches past 4 MB, tools/make_romfs.py); banks 8-27 are looked at */
static uint32_t rfs_base;
#define RFS_MAX      24
#define RFS_NAMELEN  24
static char rfs_name[RFS_MAX][RFS_NAMELEN];
static uint32_t rfs_off[RFS_MAX], rfs_len[RFS_MAX];
static int16_t rfs_n = -1;
static int sd_make_path(const char *name);
static void rfs_mu_load(void);
static uint32_t rfs_cur_off, rfs_cur_len, rfs_cur_pos;
static uint16_t rfs_bank_now;

/* window 1 to the bank of cart offset a; the byte there (RV = 1) */
static uint8_t rfs_byte(uint32_t a) SD_ATTR;
static uint8_t rfs_byte(uint32_t a)
{
    uint16_t bank = (uint16_t)(a >> 19);
    if (bank != rfs_bank_now) {
        *(vu16 *)0xA130F0 = 0xC000;     /* P + X (the X7: "set in case the game uses the 32X") */
        *(vu16 *)0xA130F2 = bank;       /* CTRL1 */
        rfs_bank_now = bank;
    }
    return *(volatile uint8_t *)(0x080000UL + (a & 0x7FFFFUL));
}
static uint32_t rfs_long(uint32_t a) SD_ATTR;
static uint32_t rfs_long(uint32_t a)
{
    return (uint32_t)rfs_byte(a) << 24 | (uint32_t)rfs_byte(a + 1) << 16 | (uint32_t)rfs_byte(a + 2) << 8 | rfs_byte(a + 3);
}
/* window 1 back to bank 1 (the game's own) */
static void rfs_done(void) SD_ATTR;
static void rfs_done(void)
{
    *(vu16 *)0xA130F0 = 0xC000;
    *(vu16 *)0xA130F2 = 1;
    rfs_bank_now = 1;
}

/* sd_path's file in the table: its index, else -1 (the folder part of sd_path left out) */
static int rfs_find(void) SD_ATTR;
static int rfs_find(void)
{
    const char *n = sd_path;
    int i, j;
    for (i = 0; sd_path[i]; i++)
        if (sd_path[i] == '/')
            n = &sd_path[i + 1];
    for (i = 0; i < rfs_n; i++) {
        for (j = 0; j < RFS_NAMELEN; j++) {
            char a = n[j], b = rfs_name[i][j];
            if (a >= 'a' && a <= 'z') a -= 32;
            if (b >= 'a' && b <= 'z') b -= 32;
            if (a != b)
                break;
            if (!a)
                return i;
        }
    }
    return -1;
}

static int ram_probe(int32_t *size)
{
    uint16_t sr;
    int i, j, r = -1;
    RV_ON(sr);
    rfs_bank_now = 0xFFFF;
    for (rfs_base = 8UL << 19; rfs_base < 28UL << 19; rfs_base += 1UL << 19)
        if (rfs_long(rfs_base) == 0x52465331UL)         /* 'RFS1' */
            break;
    sd_diagw[0] = (uint16_t)(rfs_base >> 16);
    sd_diagw[1] = (uint16_t)rfs_long(rfs_base);
    if (rfs_base < 28UL << 19) {
        uint32_t n = rfs_long(rfs_base + 4);
        if (n > RFS_MAX)
            n = RFS_MAX;
        for (i = 0; i < (int)n; i++) {
            uint32_t e = rfs_base + 8 + (uint32_t)i * 32;
            for (j = 0; j < RFS_NAMELEN; j++)
                rfs_name[i][j] = (char)rfs_byte(e + j);
            rfs_name[i][RFS_NAMELEN - 1] = 0;
            rfs_off[i] = rfs_long(e + 24);
            rfs_len[i] = rfs_long(e + 28);
        }
        rfs_n = (int16_t)n;
        rfs_mu_load();
        i = rfs_find();
        if (i >= 0) {
            *size = (int32_t)rfs_len[i];
            r = 0;
        }
    }
    sd_diagw[2] = (uint16_t)rfs_n;
    rfs_done();
    RV_OFF(sr);
    return r;
}

static int ram_finfo(int32_t *size)
{
    int i = rfs_find();                 /* (the table is in work RAM) */
    if (i < 0)
        return 4;                       /* (FatFs' FR_NO_FILE) */
    *size = (int32_t)rfs_len[i];
    return 0;
}

static int ram_select(int reopen, int32_t pos)
{
    if (reopen) {
        int i = rfs_find();
        if (i < 0)
            return 4;
        rfs_cur_off = rfs_off[i];
        rfs_cur_len = rfs_len[i];
        rfs_cur_pos = 0;
    }
    if (pos >= 0)
        rfs_cur_pos = (uint32_t)pos;
    return 0;
}

/* n (<= 512) bytes of the open file into the 32X's frame buffer (as words, fb_byte for an odd one): 0 = done */
static int ram_block(uint8_t *d, uint16_t n)
{
    uint16_t sr;
    uint32_t a = rfs_cur_off + rfs_cur_pos;
    if (rfs_cur_pos + n > rfs_cur_len)
        return -1;
    RV_ON(sr);
    rfs_bank_now = 0xFFFF;
    if ((uintptr_t)d & 1) {
        fb_byte(d++, rfs_byte(a++));
        n--;
    }
    for (; n > 1; n -= 2, d += 2, a += 2) {
        uint8_t hi = rfs_byte(a);
        *(volatile uint16_t *)d = (uint16_t)(hi << 8 | rfs_byte(a + 1));
    }
    if (n)
        fb_byte(d++, rfs_byte(a++));
    rfs_done();
    RV_OFF(sr);
    rfs_cur_pos = a - rfs_cur_off;
    return 0;
}

/* the FM music (vgm.c CARTX): X7MUMAP.BIN (tools/make_romfs.py) gives, for every music lump of this ROM's WADs, its
   cart offset in the WAD's copy and the cart offset of the same music in the IWAD's X7MUSIC block (tools/add_sounds.py),
   which the 68000 can read without the SH2s stopping.  Read into work RAM by sd_probe (the SH2s parked then): the
   lookup itself runs while an SH2 waits on start_music, when parking them again would never be answered (ares, 22 Dec
   2026: the game stayed black). */
#define RFS_MUMAX 64
static uint32_t rfs_mu_key[RFS_MUMAX], rfs_mu_at[RFS_MUMAX];
static int16_t rfs_mu_n = 0;
static void rfs_mu_load(void) SD_ATTR;
static void rfs_mu_load(void)
{
    static char mname[] = "X7MUMAP.BIN";
    int m, j;
    uint32_t k, n;
    for (m = 0; m < rfs_n; m++) {
        for (j = 0; mname[j] && rfs_name[m][j] == mname[j]; j++)
            ;
        if (!mname[j] && !rfs_name[m][j])
            break;
    }
    if (m >= rfs_n)
        return;
    n = rfs_len[m] / 8;
    if (n > RFS_MUMAX)
        n = RFS_MUMAX;
    for (k = 0; k < n; k++) {
        rfs_mu_key[k] = rfs_long(rfs_off[m] + k * 8);
        rfs_mu_at[k] = rfs_long(rfs_off[m] + k * 8 + 4);
    }
    rfs_mu_n = (int16_t)n;
}

uint32_t rfs_music(const char *name, int32_t offset, int32_t length)
{
    int f, k;
    uint32_t key;
    (void)length;
    if (!sd_ok || rfs_mu_n <= 0 || !sd_make_path(name))
        return 0;
    f = rfs_find();
    if (f < 0)
        return 0;
    key = rfs_off[f] + (uint32_t)offset;
    for (k = 0; k < rfs_mu_n; k++)
        if (rfs_mu_key[k] == key)
            return rfs_mu_at[k];
    return 0;
}

static char sd_bankfile[] = "SFXBANK.BIN";
uint16_t sd_bank_st = 0xFFFF;
/* no FPGA sound core on the X series: nothing to copy */
static int ram_tomem(uint32_t dest, uint32_t max)
{
    (void)dest; (void)max;
    return 0x100;
}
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
static char sd_bankfile[] = "SFXBANK.BIN";
uint16_t sd_bank_st = 0xFFFF;           /* (for a diagnostic) */
/* the file sd_path into the cart at dest (FCI address), at most max bytes; 0 = copied (also used for MUSnn.BIN) */
static int ram_tomem(uint32_t dest, uint32_t max)
{
    uint16_t sr, s;
    int32_t size = 0;
    uint32_t n;
    int r;
    RV_ON(sr);
    r = ed_finfo(sd_path, &size);
    if (r || size <= 0) { ed_flush(); RV_OFF(sr); return r ? r : 0x100; }
    if ((uint32_t)size > max) { ed_flush(); RV_OFF(sr); return 0x400; }
    ed_cmd(0xC9); ED_DATA = 0x01; ed_str(sd_path);     /* FOPN, FA_READ */
    r = ed_status();
    if (r) { ed_flush(); RV_OFF(sr); return 0x200 | r; }
    ed_cmd(0xCB); put32(dest); put32((uint32_t)size);   /* FRD_MEM */
    ED_SYS = 0x02;
    ED_DATA = 0;
    for (n = 0, r = 0x300; n < 9000000UL; n++) {
        s = ED_SYS; if ((s & 0xFFF8) != 0x55A8) continue;
        s = ED_SYS; if ((s & 0xFFF8) != 0x55A0) continue;
        if (s & 0x02) continue;
        r = 0;
        break;
    }
    ed_cmd(0xCE);                       /* FCLOSE */
    (void)ed_status();
    ed_flush();
    RV_OFF(sr);
    return r;
}

#endif /* CARTX */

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

/* crt0.s start_cd: track n's file into the cart; 0x4D55 when it is there, else 0 */
uint16_t sd_music(uint32_t track)
{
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
    if (sd_ok) {                        /* the FPGA's sounds (fpga/doomsfx): harmless without its core */
        sd_make_path(sd_bankfile);
        sd_bank_st = (uint16_t)ram_tomem(0x800000UL, 0x200000UL);
        sd_open_now = -1;
        sd_mus_count();
    }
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
    /* not the FMV (VIDEO/IDLOGO.ROQ): it streams through the Sega CD (scd_roq.c), so the intro is left out */
    for (j = 0; name[j]; j++)
        ;
    if (j >= 4 && name[j - 4] == '.' && (name[j - 3] | 32) == 'r' && (name[j - 2] | 32) == 'o' && (name[j - 1] | 32) == 'q')
        return -1;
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
    }
    sd_unpark();
    return done;
}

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
