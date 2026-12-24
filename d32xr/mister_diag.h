/* mister_diag.h - MISTER=1 (build.sh, with CARTCD=1; the owner, 23 Dec 2026): DOOM 32X+CD for retrorepair's MiSTer core
   (Mega Drive + Mega CD + 32X), with diagnostics. Included at the end of marsonly.c.

   What it is after: on that core one Fusion start in four ends black. The core's log (HANDOFF.md, "OPEN 1") has the frame
   buffer of a bad start: 0xFF, with copies of the line table every 4096 bytes - what this game's LZSS makes of a TEXTURE1
   lump read as nothing but 0xFF. TEXTURE1 is about 5 KB from the end of the 4 MB cartridge.

   - the whole cartridge is summed (32 blocks of 128 KB, against sums tools/mister_sums.py writes into mt_table) at the
     start and again just before TEXTURE1 is read
   - a difference: read again; the cartridge's save RAM switched off (0xA130F1 = 2), on (3), off, a sum after each, and a
     screen with all of it to photograph; START goes on when the last sum was right
   - an exception, an I_Error, or 45 s in one step of the start: a screen with where it was
   It draws its text itself: nothing here needs the 68000 or the game's video to be right. */

typedef struct {
	uint32_t magic[2];
	uint32_t tex;           /* TEXTURE1's place in the ROM */
	uint32_t want[4];       /* its first bytes */
	uint32_t sum[32];       /* 128 KB each */
	uint32_t fine[32];      /* the last 128 KB, 4 KB each */
} mt_table_t;

__attribute__((used, aligned(16))) const mt_table_t mt_rom = { { 0x4D585442, 0x44494147 }, 0, { 0 }, { 0 }, { 0 } };
/* read from the cartridge past the cache (a plain volatile const goes into RAM) */
#define mt_table (*(volatile const mt_table_t *)((uint32_t)&mt_rom | 0x20000000))

volatile int mt_wd;             /* frames in this step; 0 = no watch */
volatile int mt_step;           /* 1 start, 2 intro, 3 setup, 4 sound, 5 texture list, 6 the rest, 0 the menu came */
volatile int mt_fixed;          /* times the cartridge read wrong and then right again */
volatile uint32_t *mt_vsp;      /* crt0.s: the stack at the last vertical interrupt */
static volatile int mt_dead;
static uint32_t mt_early;

static void mt_text(int x, int y, const char *s)
{
	volatile uint16_t *fb = (volatile uint16_t *)&MARS_FRAMEBUFFER + 0x100;
	for (; *s && x < 40; s++, x++)
	{
		const byte *g = &font8[((*s & 0x7F) - 32) * 8];
		int i, j;
		for (i = 0; i < 8; i++)
			for (j = 0; j < 4; j++)
				fb[(y * 8 + i) * 160 + x * 4 + j] = ((g[i] << (j * 2)) & 0x80 ? 0x0100 : 0) | ((g[i] << (j * 2)) & 0x40 ? 0x0001 : 0);
	}
}

static int mt_hex(int x, int y, uint32_t v, int digits)
{
	char b[9];
	int i;
	for (i = 0; i < digits; i++)
		b[i] = "0123456789ABCDEF"[(v >> ((digits - 1 - i) * 4)) & 15];
	b[digits] = 0;
	mt_text(x, y, b);
	return x + digits + 1;
}

static void mt_flip(void)
{
	int fs = (MARS_VDP_FBCTL & MARS_VDP_FS) ^ MARS_VDP_FS;
	MARS_VDP_FBCTL = fs;
	while ((MARS_VDP_FBCTL & MARS_VDP_FS) != fs) ;
}

/* the buffer not shown: a line table and black */
static void mt_clear(void)
{
	volatile uint16_t *fb = (volatile uint16_t *)&MARS_FRAMEBUFFER;
	int i;
	for (i = 0; i < 256; i++) fb[i] = 0x100 + (i < 224 ? i : 0) * 160;
	for (i = 0x100; i < 0x100 + 224 * 160; i++) fb[i] = 0;
}

static void mt_video(void)
{
	if (!(MARS_SYS_INTMSK & MARS_SH2_ACCESS_VDP))
		MARS_SYS_INTMSK = MARS_SH2_ACCESS_VDP | (MARS_SYS_INTMSK & 0xFF);
	while (!(MARS_SYS_INTMSK & MARS_SH2_ACCESS_VDP)) ;
	while (!(MARS_VDP_FBCTL & MARS_VDP_VBLK)) ;
	MARS_VDP_DISPMODE = MARS_224_LINES | MARS_VDP_PRIO_32X | MARS_VDP_MODE_256;
	while (!(MARS_VDP_FBCTL & MARS_VDP_PEN)) ;
	((volatile uint16_t *)&MARS_CRAM)[0] = 0x8000;
	((volatile uint16_t *)&MARS_CRAM)[1] = 0xFFFF;
}

static void mt_regs(int y)
{
	int i, x = 0;
	mt_text(0, y, "SYS"); x = mt_hex(4, y, MARS_SYS_INTMSK, 4); x = mt_hex(x, y, MARS_SYS_DMACTR, 4);
	mt_text(x, y, "STEP"); mt_hex(x + 5, y, mt_step, 1);
	mt_text(0, y + 1, "COM");
	for (i = 0, x = 4; i < 7; i++) x = mt_hex(x, y + 1, ((volatile uint16_t *)&MARS_SYS_COMM0)[i], 4);
}

/* stopped for good: what, where */
void mt_fatal(const char *what, const char *msg, volatile uint32_t *sp, uint32_t pr)
{
	int b, i;
	mt_wd = 0;
	mt_video();
	for (b = 0; b < 2; b++)
	{
		mt_clear();
		mt_text(0, 1, "MISTER TEST 1 - STOPPED");
		mt_text(0, 3, what);
		if (msg) { mt_text(0, 5, msg); if (mystrlen(msg) > 40) mt_text(0, 6, msg + 40); }
		if (((uint32_t)sp & 0x1FFC0003) == 0x06000000)
		{
			mt_text(0, 8, "PC"); mt_hex(3, 8, sp[0], 8);
			mt_text(13, 8, "SR"); mt_hex(16, 8, sp[1], 8);
			mt_text(26, 8, "PR"); mt_hex(29, 8, pr, 8);
			mt_text(0, 9, "SP"); mt_hex(3, 9, (uint32_t)sp, 8);
			for (i = 0; i < 16; i++) mt_hex((i & 3) * 9, 11 + (i >> 2), sp[2 + i], 8);
		}
		mt_regs(16);
		mt_text(0, 19, "CHECK AT START"); mt_hex(16, 19, mt_early, 8);
		mt_text(0, 20, "REPAIRED"); mt_hex(16, 20, mt_fixed, 2);
		mt_text(0, 24, "PLEASE PHOTOGRAPH THIS SCREEN");
		mt_flip();
	}
	while (1) ;
}

/* crt0.s pri_err / sec_err */
void mt_crash(volatile uint32_t *sp, int who, uint32_t pr)
{
	if (mt_dead) while (1) ;
	mt_dead = 1;
	mt_fatal(who ? "SECOND SH2 CRASHED" : "MAIN SH2 CRASHED", NULL, sp, pr);
}

/* marshw.c pri_vbi_handler: 45 s in one step */
void mt_watch(void)
{
	if (mt_wd && ++mt_wd > 45 * 60 && !mt_dead)
	{
		mt_dead = 1;
		/* mt_vsp: macl mach r7 r6 r5 r4 r3 pr | pr r2 r1 r0 | PC SR (crt0.s pri_v_irq, pri_irq) */
		mt_fatal("NOTHING FOR 45 SECONDS", NULL, mt_vsp + 12, mt_vsp[8]);
	}
}

void mt_setstep(int n) { mt_step = n; mt_wd = n != 0; }

/* the sum of a piece of the cartridge, read past the cache, without mt_table and the header's checksum */
static uint32_t mt_sum(uint32_t off, uint32_t len)
{
	volatile uint32_t *p = (volatile uint32_t *)(0x22000000 + off), *e = p + len / 4;
	uint32_t s = 0, a = ((uint32_t)&mt_table & 0x3FFFFF), i;
	do {
		s += p[0]; s += p[1]; s += p[2]; s += p[3]; p += 4;
	} while (p < e);
	for (i = 0; i < sizeof(mt_table); i += 4)
		if (a + i >= off && a + i < off + len) s -= *(volatile uint32_t *)(0x22000000 + a + i);
	if (off <= 0x18C && off + len > 0x18C) s -= *(volatile uint32_t *)0x2200018C;
	return s;
}

static uint32_t mt_mask(void)
{
	uint32_t m = 0;
	int i;
	for (i = 0; i < 32; i++)
		if (mt_sum((uint32_t)i << 17, 1 << 17) != mt_table.sum[i]) m |= 0x80000000u >> i;
	return m;
}

static uint32_t mt_fine(void)
{
	uint32_t m = 0;
	int i;
	for (i = 0; i < 32; i++)
		if (mt_sum(0x3E0000 + ((uint32_t)i << 12), 1 << 12) != mt_table.fine[i]) m |= 0x80000000u >> i;
	return m;
}

static void mt_peek(uint32_t *d)
{
	int i;
	for (i = 0; i < 4; i++) d[i] = ((volatile uint32_t *)(0x22000000 + mt_table.tex))[i];
}

static void mt_row(int y, const char *n, uint32_t *w)
{
	int i;
	mt_text(0, y, n);
	for (i = 0; i < 4; i++) mt_hex(5 + i * 9, y, w[i], 8);
}

/* the cartridge summed; a wrong sum looked into, on the screen until START */
void mt_check(int first)
{
	uint32_t now, again, off1, on, off2, fine, w[4], got[4], son[4], soff[4], bad;
	int b, i, k;
	uint32_t ks;
	uint16_t mode;
	const char *r;

	mt_wd = 0;
	now = mt_mask();
	if (first) mt_early = now;
#ifdef MISTER_FAKE_SRAM
	if (!first) { Mars_SetBankPage(0, 3); now = mt_mask(); }
#endif
	if (!now)
		return;
	for (i = 0; i < 4; i++) w[i] = mt_table.want[i];
	mt_peek(got);
	fine = mt_fine();
	for (k = 0; k < 31 && !(now & (0x80000000u >> k)); k++) ;
	ks = mt_sum((uint32_t)k << 17, 1 << 17);
	again = mt_mask();
	Mars_SetBankPage(0, 2);         /* 0xA130F1 = 2: the save RAM off, as the game leaves it */
	off1 = mt_mask();
	Mars_SetBankPage(0, 3);         /* on */
	on = mt_mask(); mt_peek(son);
	Mars_SetBankPage(0, 2);
	off2 = mt_mask(); mt_peek(soff);
	bad = off2;
	if (!off1 && now == again) r = "THE SAVE RAM WAS LEFT ON";
	else if (now != again) r = "THE READS CHANGE BY THEMSELVES";
	else if (mt_early) r = "WRONG FROM THE START: BADLY LOADED";
	else r = "RIGHT AT THE START, WRONG NOW";
	if (!bad) mt_fixed++;

	mode = MARS_VDP_DISPMODE;
	mt_video();
	for (b = 0; b < 2; b++)
	{
		mt_clear();
		mt_text(0, 0, "MISTER TEST 1 - CARTRIDGE READ WRONG");
		mt_text(0, 1, r);
		mt_text(0, 3, "AT START"); mt_hex(14, 3, mt_early, 8);
		mt_text(0, 4, "NOW"); mt_hex(14, 4, now, 8);
		mt_text(0, 5, "  LAST 128K"); mt_hex(14, 5, fine, 8);
		mt_text(0, 6, "AGAIN"); mt_hex(14, 6, again, 8);
		mt_text(0, 7, "SAVE RAM OFF"); mt_hex(14, 7, off1, 8);
		mt_text(0, 8, "SAVE RAM ON"); mt_hex(14, 8, on, 8);
		mt_text(0, 9, "OFF AGAIN"); mt_hex(14, 9, off2, 8);
		mt_text(0, 11, "TEXTURE LIST AT"); mt_hex(16, 11, mt_table.tex, 6);
		mt_row(12, "WANT", w); mt_row(13, "GOT", got); mt_row(14, "ON", son); mt_row(15, "OFF", soff);
		mt_text(0, 19, "BLOCK"); mt_hex(6, 19, k, 2); mt_hex(10, 19, ks, 8); mt_text(19, 19, "NOT"); mt_hex(23, 19, mt_table.sum[k], 8);
		mt_regs(17);
		mt_text(0, 21, "PLEASE PHOTOGRAPH THIS SCREEN");
		mt_text(0, 23, bad ? "THE GAME CAN NOT GO ON FROM HERE" : "THEN PRESS START (OR WAIT 1 MINUTE)");
		mt_flip();
	}
	if (bad) while (1) ;
	/* the pad comes with the 68000's command interrupt (marshw.c Mars_DetectInputDevices); with none, on after 60 s */
	Mars_ReadController(0);
	for (k = 0; k < 60 * 60; k++)
	{
		while (MARS_VDP_FBCTL & MARS_VDP_VBLK) ;
		while (!(MARS_VDP_FBCTL & MARS_VDP_VBLK)) ;
		i = Mars_ReadController(0);
		if (i > 0 && (i & SEGA_CTRL_START)) break;
	}
	for (b = 0; b < 2; b++) { mt_clear(); mt_flip(); }
	while (!(MARS_VDP_FBCTL & MARS_VDP_VBLK)) ;
	MARS_VDP_DISPMODE = mode & 0x7FFF;
}
