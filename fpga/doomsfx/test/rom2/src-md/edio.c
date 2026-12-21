/* edsd - the SD card probe, the 68000's half (16 Dec 2026).
 *
 * krikzz's edio protocol (github.com/krikzz/mega-ed-pub, edio/everdrive.c) rewritten for the probe: the same command
 * bytes, but nothing here waits for ever - every wait has a limit and says so.  The EverDrive's MCU owns the SD card;
 * the 68000 talks to it through its registers at 0xA130D0 (FIFODATA +1, FIFOSTAT +2, SYSSTAT +4, TIMER +6).
 *
 * This file runs from work RAM: the build renames its .text / .rodata to .data, which crt0.s copies to 0xFF0000.  With
 * RV = 1 the cart leaves 0x880000, so no code may run from the cart then.  Interrupts are off (do_main).
 *
 * Commands (COMM0 from the master SH2; ed_dispatch answers and clears COMM0; COMM14 is never written here except as
 * the slave's handshake, so a reply can never look like 'GO'):
 *   0x090r  registers with RV = r: COMM2-8 SYSSTAT four times, COMM10 FIFOSTAT, COMM12 TIMER
 *   0x0A00  MCU status + disk: COMM2 the first status's raw word (0xFFFF none), COMM4 its result, COMM6 DIR_LD "/",
 *           COMM8 DISK_INIT, COMM10 bytes flushed before / after the first status (8 + 8 bits), COMM12 a second status's raw word
 *   0x0B00  ROM_PATH: COMM2 length (0xFFFF none), COMM4 status, COMM6 bytes flushed after it
 *   0x0C00  find + open EDSDDATA.BIN (the ROM's folder, /EDSD/, /): COMM2 1 / 2 / 3 / 0 none, COMM4 the last result,
 *           COMM8+10 its size
 *   0x0Dnn  the opened path's bytes nn*12.. in COMM2-12
 *   0x0E0f  bulk: file offset COMM2 x 64 KB, FCI address COMM8+10, length COMM12 x 4 KB, read by the MCU straight into
 *           the cart (CMD_F_FRD_MEM) while the 68000 waits.  f bit 0: every 64 waits the cart is lent to the slave SH2
 *           (RV = 0, 'GO' / 'RD' ... 'ST' / 'OK' in COMM14 / COMM12); bit 1: the wait reads SYSSTAT with RV = 0 and the
 *           slave reads the cart the whole time.  Reply: COMM2 result (0xEE01 the MCU never let go, 0xEE02 no answer),
 *           COMM4 / COMM6 TIMER before / after, COMM8+10 the waits, COMM12 the windows lent
 *   0x0F00  FIFO: file offset COMM2 x 64 KB, COMM8+10 bytes read 512 at a time into work RAM and thrown away (timed),
 *           then 64 KB read again and checked against the pattern.  RV = 1 only inside each block.  Reply: COMM2
 *           result, COMM4 / COMM6 TIMER, COMM8+10 wrong bytes in the 64 KB, COMM12 the first wrong one's block
 *   0x1000  close the file: COMM2 result
 *   0x1100  (V4) the cart lent to the slave COMM12 times, no copy: COMM2 the windows lent
 */
#include <stdint.h>

typedef volatile uint8_t  vu8;
typedef volatile uint16_t vu16;
typedef volatile uint32_t vu32;

#define COMMW(o)  (*(vu16 *)(0xA15120 + (o)))
#define COMML(o)  (*(vu32 *)(0xA15120 + (o)))
#define ED_DATA   (*(vu8  *)0xA130D1)
#define ED_FSTAT  (*(vu16 *)0xA130D2)
#define ED_SYS    (*(vu16 *)0xA130D4)
#define ED_TIMER  (*(vu16 *)0xA130D6)

/* (move.b, never gcc's clr.b: the 68000's clr reads before it writes - seen on the console) */
#define RV_ON()   __asm__ volatile("move.b #1,0xA15107" ::: "memory")
#define RV_OFF()  __asm__ volatile("move.b #0,0xA15107" ::: "memory")

#define WAIT_LIMIT   600000UL       /* ~3 s of FIFO polling */
#define HALT_LIMIT   9000000UL      /* ~60 s: the MCU's copy */
#define HAND_LIMIT   200000UL       /* the slave's handshake */

#define NOANS        0x200          /* ed_status: no answer; 0x100 | b = an answer that was not 0xA5 / 0x5A */

static uint16_t last_raw;
static char     rom_path[208];
static char     dpath[224];
static uint8_t  buf[512];
static uint16_t fseed[16];

static void put16(uint16_t v) { ED_DATA = (uint8_t)(v >> 8); ED_DATA = (uint8_t)v; }
static void put32(uint32_t v) { put16((uint16_t)(v >> 16)); put16((uint16_t)v); }
static void ed_wr(const void *p, uint16_t n) { const uint8_t *b = p; while (n--) ED_DATA = *b++; }

/* n bytes from the MCU (krikzz's ed_fifo_rd, a block at a time), -1 after ~3 s with nothing there */
static int ed_rd(void *p, uint16_t n)
{
    uint8_t *d = p;
    while (n)
    {
        uint32_t w = 0;
        uint16_t k;
        while (((k = ED_FSTAT) & 0x8000) || (k & 0x7FF) == 0)
            if (++w > WAIT_LIMIT) return -1;
        k &= 0x7FF;
        if (k > n) k = n;
        n -= k;
        while (k--) *d++ = ED_DATA;
    }
    return 0;
}

static void ed_cmd(uint8_t c) { ED_DATA = '+'; ED_DATA = (uint8_t)('+' ^ 0xFF); ED_DATA = c; ED_DATA = (uint8_t)(c ^ 0xFF); }
static void ed_str(const char *s) { uint16_t n = 0; while (s[n]) n++; put16(n); ed_wr(s, n); }

/* krikzz's ed_fifo_flush, with time for the MCU: two zero bytes, 10 ms (its timer), then whatever came is thrown
 * away.  Returns the bytes thrown away. */
static uint16_t ed_flush(void)
{
    uint32_t i;
    uint16_t n = 0, t0;
    ED_DATA = 0; ED_DATA = 0;
    t0 = ED_TIMER;
    for (i = 0; i < 400000 && (uint16_t)(ED_TIMER - t0) < 10; i++) { }
    for (i = 0; i < 8192 && !(ED_FSTAT & 0x8000); i++) { (void)ED_DATA; n++; }
    return n;
}

static uint16_t ed_status(void)
{
    uint8_t s[2];
    ed_cmd(0x10);
    if (ed_rd(s, 2)) { last_raw = 0xFFFF; return NOANS; }
    last_raw = (uint16_t)(s[0] << 8 | s[1]);
    if (s[0] != 0xA5 && s[0] != 0x5A) return (uint16_t)(0x100 | s[0]);
    return s[1];
}

static uint16_t ed_seek(uint32_t off) { ed_cmd(0xCF); put32(off); return ed_status(); }

/* the pattern of EDSDDATA.BIN (tools/make_data.py): word w of the file = pat(w & 0x3FFFF, fseed[w >> 18]) */
static void seeds(void)
{
    uint16_t acc = 0;
    int b;
    for (b = 0; b < 16; b++) { fseed[b] = (uint16_t)(0xD5A0 ^ acc); acc = (uint16_t)(acc + 0x1F3D); }
}
static uint16_t pat_word(uint32_t w)
{
    uint32_t i = w & 0x3FFFF;
    return (uint16_t)((i & 0xFFFF) ^ (((i >> 16) & 3) << 12) ^ fseed[(w >> 18) & 15]);
}

static void cmd_regs(uint16_t rv)
{
    uint16_t a, b, c, d, f, t;
    if (rv) RV_ON();
    a = ED_SYS; b = ED_SYS; c = ED_SYS; d = ED_SYS; f = ED_FSTAT; t = ED_TIMER;
    if (rv) RV_OFF();
    COMMW(2) = a; COMMW(4) = b; COMMW(6) = c; COMMW(8) = d; COMMW(10) = f; COMMW(12) = t;
}

/* V2 (the console's first run, 16 Dec: the first status was not A5xx, the next one was): the first status's raw word
 * and a second one are both reported, and the bytes the flushes threw away */
static void cmd_init(void)
{
    uint16_t st, st2, raw1, r1 = 0xFFFF, r2 = 0xFFFF, drained, left;
    uint8_t args = 0;
    RV_ON();
    drained = ed_flush();
    st = ed_status(); raw1 = last_raw;
    left = ed_flush();
    st2 = ed_status();
    st2 = last_raw;                                            /* (V3: the raw word - its low byte is the LAST command's result) */
    if (st != NOANS || st2 != 0xFFFF)
    {
        ed_cmd(0xC5); ed_wr(&args, 1); ed_str("/");          /* DIR_LD "/": is the card mounted? (krikzz's ed_init) */
        r1 = ed_status();
        if (r1) { ed_cmd(0xC0); r2 = ed_status(); }           /* DISK_INIT if not */
    }
    RV_OFF();
    COMMW(2) = raw1; COMMW(4) = st; COMMW(6) = r1; COMMW(8) = r2;
    COMMW(10) = (uint16_t)(drained << 8 | (left & 0xFF)); COMMW(12) = st2;
}

static void cmd_rom_path(void)
{
    uint8_t t = 0;
    uint16_t n = 0xFFFF, st = NOANS, left;
    rom_path[0] = 0;
    RV_ON();
    ed_cmd(0x31); ed_wr(&t, 1);
    if (!ed_rd(&n, 2))
    {
        if (n < sizeof rom_path && !ed_rd(rom_path, n)) { rom_path[n] = 0; st = ed_status(); }
        else n = 0xFFFE;
    }
    else n = 0xFFFF;
    left = ed_flush();                                         /* (V2: whatever is left, so the next command starts clean) */
    RV_OFF();
    if (st) rom_path[0] = 0;
    COMMW(2) = n; COMMW(4) = st; COMMW(6) = left;
}

/* FINFO then FOPEN: 0 = opened, else the result */
static uint16_t try_file(const char *p, uint32_t *size)
{
    uint8_t r, inf[9];
    uint16_t n;
    ed_cmd(0xD0); ed_str(p);
    if (ed_rd(&r, 1)) return NOANS;
    if (r) return r;
    if (ed_rd(inf, 9) || ed_rd(&n, 2)) return NOANS;
    while (n) { uint8_t x; if (ed_rd(&x, 1)) return NOANS; n--; }
    *size = (uint32_t)inf[0] << 24 | (uint32_t)inf[1] << 16 | (uint32_t)inf[2] << 8 | inf[3];
    ed_cmd(0xC9); r = 0x01; ed_wr(&r, 1); ed_str(p);          /* FA_READ */
    return ed_status();
}

static uint16_t try_path(const char *a, const char *b, uint32_t *size)
{
    int i = 0, j;
    for (j = 0; a[j]; j++) dpath[i++] = a[j];
    for (j = 0; b[j]; j++) dpath[i++] = b[j];
    dpath[i] = 0;
    return try_file(dpath, size);
}

/* EDSDDATA.BIN: beside the ROM (if the MCU gave its path), then /EDSD/, then the card's root */
static void cmd_find(void)
{
    static const char name[] = "SFXBANK.BIN";
    char folder[208];
    uint32_t size = 0;
    uint16_t r = NOANS, which = 0;
    int i, slash = -1;
    RV_ON();
    for (i = 0; rom_path[i]; i++) if (rom_path[i] == '/') slash = i;
    if (slash >= 0)
    {
        for (i = 0; i <= slash; i++) folder[i] = rom_path[i];
        folder[i] = 0;
        r = try_path(folder, name, &size);
        if (!r) which = 1;
    }
    (void)ed_flush();                                          /* (kit 2b: what cmd_init left; 0x0B was skipped) */
    if (!which) { r = try_path("/DOOM32XSD/", name, &size); COMMW(6) = r; if (!r) which = 2; }
    if (!which) { (void)ed_flush(); r = try_path("/SFXKIT2/", name, &size); COMMW(12) = r; if (!r) which = 4; }
    if (!which) (void)ed_flush();
    if (!which) { r = try_path("/", name, &size); if (!r) which = 3; }
    if (!which) (void)ed_flush();
    RV_OFF();
    if (!which) dpath[0] = 0;
    COMMW(2) = which; COMMW(4) = r; COMML(8) = size;
}

static void cmd_path_bytes(uint16_t part)
{
    int i, o = part * 12, end = 0;
    for (i = 0; i < 6; i++)
    {
        uint8_t hi = 0, lo = 0;
        if (!end) { hi = (uint8_t)dpath[o]; if (!hi) end = 1; else o++; }
        if (!end) { lo = (uint8_t)dpath[o]; if (!lo) end = 1; else o++; }
        COMMW(2 + 2 * i) = (uint16_t)(hi << 8 | lo);
    }
}

/* lend the cart to the slave SH2 for a moment: RV = 0, 'GO', its 'RD', a wait, 'ST', its 'OK', RV = 1 */
static int lend(uint16_t spin)
{
    uint32_t w = 0;
    RV_OFF();
    COMMW(14) = 0x474F;                                        /* 'GO' */
    while (COMMW(12) != 0x5244) if (++w > HAND_LIMIT) { COMMW(14) = 0; RV_ON(); return -1; }
    while (spin--) __asm__ volatile("nop");
    COMMW(14) = 0x5354;                                        /* 'ST' */
    w = 0;
    while (COMMW(12) != 0x4F4B) if (++w > HAND_LIMIT) { COMMW(14) = 0; return -2; }   /* RV stays 0: the slave may still read */
    COMMW(14) = 0;
    RV_ON();
    return 0;
}

static void cmd_bulk(uint16_t f)
{
    const uint32_t off = (uint32_t)COMMW(2) << 16, addr = COMML(8), len = (uint32_t)COMMW(12) << 12;
    uint32_t n = 0;
    uint16_t st, t0, t1, s, lent = 0;
    int lending = f & 1, dead = 0;
    RV_ON();
    st = ed_seek(off);
    if (st) { RV_OFF(); COMMW(2) = st; COMMW(4) = 0; COMMW(6) = 0; COMML(8) = 0; COMMW(12) = 0; return; }
    ed_cmd(0xCB); put32(addr); put32(len);                     /* CMD_F_FRD_MEM */
    t0 = ED_TIMER;
    ED_SYS = 0x02;                                             /* krikzz's ed_halt_app: mcu busy, then the go byte */
    ED_DATA = 0;
    if (f & 2)
    {   /* the wait with RV = 0, the slave reading the cart all the while */
        uint32_t w = 0;
        RV_OFF();
        COMMW(14) = 0x474F;
        while (COMMW(12) != 0x5244) if (++w > HAND_LIMIT) break;
    }
    for (;;)
    {
        if (++n > HALT_LIMIT) { st = 0xEE01; break; }
        if (lending && !(n & 63) && !dead)
        {
            const int r = lend(200);
            if (r == -2) { dead = 1; break; }
            if (r == 0) lent++;
        }
        s = ED_SYS; if ((s & 0xFFF8) != 0x55A8) continue;
        s = ED_SYS; if ((s & 0xFFF8) != 0x55A0) continue;
        if (s & 0x02) continue;
        st = 0;
        break;
    }
    if (f & 2)
    {
        uint32_t w = 0;
        COMMW(14) = 0x5354;
        while (COMMW(12) != 0x4F4B) if (++w > HAND_LIMIT) { dead = 1; break; }
        COMMW(14) = 0;
        if (!dead) RV_ON();
    }
    if (dead) { COMMW(2) = 0xEE03; COMMW(4) = t0; COMMW(6) = 0; COMML(8) = n; COMMW(12) = lent; return; }
    t1 = ED_TIMER;
    if (!st) st = ed_status();
    else { (void)ed_status(); }
    RV_OFF();
    COMMW(2) = st; COMMW(4) = t0; COMMW(6) = t1; COMML(8) = n; COMMW(12) = lent;
}

/* the FIFO: 512 bytes at a time into work RAM.  -1 = no answer, else the MCU's result for the block (0 ok) */
static int fifo_block(void)
{
    uint8_t r;
    ed_cmd(0xCA); put32(512);
    if (ed_rd(&r, 1)) return -1;
    if (r) return r;
    return ed_rd(buf, 512) ? -1 : 0;
}

static void cmd_fifo(void)
{
    const uint32_t off = (uint32_t)COMMW(2) << 16, len = COMML(8);
    uint32_t done, bad = 0;
    uint16_t st, t0, t1, firstb = 0xFFFF;
    int r = 0, i;
    RV_ON();
    st = ed_seek(off);
    t0 = ED_TIMER;
    RV_OFF();
    if (st) { COMMW(2) = st; COMML(8) = 0; COMMW(12) = 0xFFFF; return; }
    for (done = 0; done < len && !r; done += 512) { RV_ON(); r = fifo_block(); RV_OFF(); }
    RV_ON(); t1 = ED_TIMER; RV_OFF();
    if (!r)
    {   /* 64 KB again, checked */
        RV_ON(); st = ed_seek(off); RV_OFF();
        for (done = 0; done < 0x10000 && !r && !st; done += 512)
        {
            uint32_t w = (off + done) >> 1;
            RV_ON(); r = fifo_block(); RV_OFF();
            if (r) break;
            for (i = 0; i < 512; i += 2, w++)
            {
                const uint16_t e = pat_word(w);
                const int nb = (buf[i] != (uint8_t)(e >> 8)) + (buf[i + 1] != (uint8_t)e);
                if (nb) { bad += nb; if (firstb == 0xFFFF) firstb = (uint16_t)(done >> 9); }
            }
        }
    }
    COMMW(2) = r < 0 ? 0xEE02 : r ? (uint16_t)(0xEE00 | r) : st;
    COMMW(4) = t0; COMMW(6) = t1; COMML(8) = bad; COMMW(12) = firstb;
}

static void cmd_close(void)
{
    uint16_t st;
    RV_ON(); ed_cmd(0xCE); st = ed_status(); RV_OFF();
    COMMW(2) = st;
}

/* V4: the control for test 6 - the cart lent to the slave COMM12 times with no copy running, 64 SYSSTAT reads between */
static void cmd_lend_only(void)
{
    uint16_t want = COMMW(12), lent = 0, i, s;
    int k;
    RV_ON();
    for (i = 0; i < want; i++)
    {
        for (k = 0; k < 64; k++) s = ED_SYS;
        (void)s;
        { const int r = lend(200); if (r == -2) break; if (r == 0) lent++; }
    }
    RV_OFF();
    COMMW(2) = lent;
}

/* MD+ probe (21 Dec 2026): with MD+ on (a .cue beside the ROM), krikzz's mdp.sv takes the MCU out of its master mode,
 * so the edio FIFO goes unanswered (Doom SD V2D on the console).  Which MD+ / MegaSD commands does the MCU answer?
 * 0x12cc: RV = 1, open MD+ (0xCD54 at 0x03F7FA), wait for 0x03F7FE = 0, write cc << 8 | COMM2's low byte, wait for 0
 * again (~1 s limit), read the answer, close.  COMM2 = 0x03F7F6 (0x5241 "RA" = MD+ open), COMM4 = 0 done / 0xFFFF
 * timed out / 0xFFFE busy before, COMM6 = 0x03F7FC, COMM8-12 = the buffer's first 6 bytes (0x03F800). */
#define MDP_W(a)  (*(vu16 *)(a))
static void cmd_mdp(uint8_t cc, uint8_t arg)
{
    uint32_t n;
    uint16_t st = 0, id, rsp, b0, b1, b2;
    RV_ON();
    MDP_W(0x03F7FA) = 0xCD54;
    id = MDP_W(0x03F7F6);
    for (n = 0; MDP_W(0x03F7FE) != 0; n++) if (n > 400000UL) { st = 0xFFFE; break; }
    if (!st)
    {
        MDP_W(0x03F7FE) = (uint16_t)(cc << 8 | arg);
        for (n = 0; MDP_W(0x03F7FE) != 0; n++) if (n > 400000UL) { st = 0xFFFF; break; }
    }
    rsp = MDP_W(0x03F7FC);
    b0 = MDP_W(0x03F800); b1 = MDP_W(0x03F802); b2 = MDP_W(0x03F804);
    MDP_W(0x03F7FA) = 0;
    RV_OFF();
    COMMW(2) = id; COMMW(4) = st; COMMW(6) = rsp; COMMW(8) = b0; COMMW(10) = b1; COMMW(12) = b2;
}

/* V2 (21 Dec): MD+ turned on by the game.  The cart's 8 system-config bytes (sys_cfg.sv: map_idx, masks, features -
 * bit 1 fea_mdp, bram cfg, ...) sit at FCI 0x018000F8 (pi_map.sv ce_cfg); the MCU writes them for its menu.  edio's
 * CMD_MEM_RD / CMD_MEM_WR (0x19 / 0x1A) reach them, CMD_CD_MOUNT (0x41) mounts a .cue.
 *   0x1300 cfg read: COMM2-8 = the 8 bytes (0xEEEE no answer)
 *   0x1301 mount <the ROM's folder>MDCUE.cue: COMM2 = status
 *   0x1302 features byte = COMM2's low byte (cfg byte 2), COMM2 = 0 written */
static void cmd_cfg_rd(void)
{
    uint8_t b[8], ack = 0;
    int i, ok;
    RV_ON();
    ed_flush();
    ed_cmd(0x19); put32(0x018000F8UL); put32(8); ed_wr(&ack, 1);
    ok = ed_rd(b, 8) == 0;
    RV_OFF();
    for (i = 0; i < 4; i++) COMMW(2 + 2 * i) = ok ? (uint16_t)(b[2 * i] << 8 | b[2 * i + 1]) : 0xEEEE;
}
static void cmd_cd_mount(void)
{
    int i, slash = -1, n = 0;
    uint16_t st;
    for (i = 0; rom_path[i]; i++) if (rom_path[i] == '/') slash = i;
    for (i = 0; i <= slash; i++) dpath[n++] = rom_path[i];
    { const char *c = "MDCUE.cue"; while (*c) dpath[n++] = *c++; }
    dpath[n] = 0;
    RV_ON();
    ed_flush();
    ed_cmd(0x41); ed_str(dpath);
    st = ed_status();
    RV_OFF();
    COMMW(2) = st;
}
static void cmd_feat_wr(uint8_t v)
{
    uint8_t ack = 0;
    RV_ON();
    ed_flush();
    ed_cmd(0x1A); put32(0x018000FAUL); put32(1); ed_wr(&ack, 1); ed_wr(&v, 1);
    RV_OFF();
    COMMW(2) = 0;
}

void ed_dispatch(uint32_t c)
{
    static int inited;
    if (!inited) { seeds(); inited = 1; }
    switch (c >> 8)
    {
    case 0x09: cmd_regs(c & 1); break;
    case 0x0A: cmd_init(); break;
    case 0x0B: cmd_rom_path(); break;
    case 0x0C: cmd_find(); break;
    case 0x0D: cmd_path_bytes((uint16_t)(c & 0xFF)); break;
    case 0x0E: cmd_bulk((uint16_t)(c & 0xFF)); break;
    case 0x0F: cmd_fifo(); break;
    case 0x10: cmd_close(); break;
    case 0x11: cmd_lend_only(); break;
    case 0x12: cmd_mdp((uint8_t)c, (uint8_t)COMMW(2)); break;
    case 0x13: if ((c & 0xFF) == 0) cmd_cfg_rd(); else if ((c & 0xFF) == 1) cmd_cd_mount(); else cmd_feat_wr((uint8_t)COMMW(2)); break;
    }
    RV_OFF();
    COMMW(0) = 0;
}
