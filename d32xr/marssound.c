#include "doomdef.h"
#include "mars.h"
#ifndef DISABLE_DMA_SOUND
#include "mars_ringbuf.h"
#endif
#include "sounds.h"
#ifdef CARTSD
#include "r_local.h"
#endif

#define MAX_SAMPLES        316		// 70Hz
//#define MAX_SAMPLES      440		// 50Hz
//#define MAX_SAMPLES      734		// 30Hz

#ifdef CD32X
/* CD32X: the drive cannot play CD audio and read data at once - every read (the level's lumps,
   the intermission's pictures) stops the track that is playing. The track that should be playing
   is kept here; once the reads have been quiet for CDPLAY_QUIET tics, S_UpdateSounds starts it
   again (looping tracks only: the levels, the intermission, the end). */
#define CDPLAY_QUIET 15
static int cdplay_track = 0, cdplay_loop = 0, cdplay_quiet = 0, cdplay_stopped = 0;
static unsigned cdplay_reads = 0;

static void S_CDPlayStarted(int track, int looping)
{
	cdplay_track = track;
	cdplay_loop = looping;
	cdplay_reads = mars_cd_reads;
	cdplay_quiet = 0;
	cdplay_stopped = 0;
}
#endif


#define SAMPLE_RATE      22050
#define SAMPLE_MIN       2
#define SAMPLE_MAX       1032
#define SAMPLE_CENTER    (SAMPLE_MAX-SAMPLE_MIN)/2

#define SPATIALIZATION_RATE		15 // Hz
// this many samples between each spatialization call
#define SPATIALIZATION_SRATE	(int)(MAX_SAMPLES*(((float)SAMPLE_RATE/MAX_SAMPLES)/SPATIALIZATION_RATE))

// when to clip out sounds
// Does not fit the large outdoor areas.

#define S_CLIPPING_DIST (1224 * FRACUNIT)

// Distance tp origin when sounds should be maxed out.
// This should relate to movement clipping resolution
// (see BLOCKMAP handling).
// In the source code release: (160*FRACUNIT).  Changed back to the
// Vanilla value of 200 (why was this changed?)

#define S_CLOSE_DIST (200 * FRACUNIT)

// The range over which sound attenuates

#define S_ATTENUATOR (S_CLIPPING_DIST - S_CLOSE_DIST)

// Stereo separation

#define S_STEREO_SWING (96 * FRACUNIT)

// WAV

#define S_LE_SHORT(chunk) (((chunk)[0]>>8)|(((chunk)[0]&0xff) << 8))
#define S_LE_LONG(chunk)  (S_LE_SHORT(chunk) | (S_LE_SHORT(chunk+1)<<16))

#define S_WAV_FORMAT_PCM         0x1
#define S_WAV_FORMAT_IMA_ADPCM   0x11
#define S_WAV_FORMAT_EXTENSIBLE  0xfffe

#ifdef CARTSD
/* CARTSD + fpga/doomsfx (21 Dec 2026): the sound effects from the Mega EverDrive PRO's FPGA, Sega CD or not (the owner:
   the Sega CD only for the CD music). The core (fpga/doomsfx/model/doomsfx.h) takes the Sega CD driver's six sources as
   its six voices and SOUNDS.WAD's lump numbers as its bank ids (SFXBANK.BIN, copied into the cart at the start by the
   68000: src-md/sd_fs.c ram_sfxbank). Its commands are reads of cart 0x3FFC00 + 2b; its status words at 0x3FFE00. On top
   of the Sega CD's sounds: true stereo, far sounds muffled, the pitch varied a little, the room's echo. */
#define FX_CART(o)  (*(volatile uint16_t *)(0x22000000 + (o)))
#ifdef CARTX
#define fx_avail 0	/* CARTX (the X series): no FPGA sound core - its status address is the game's own data here */
#else
static VINT fx_avail = 0;
#endif
static uint16_t fx_pitch[SFXCHANNELS];
static int fx_room = -1, fx_mix = -1;
static void fx_b(int b) { (void)FX_CART(0x3FFC00 + 2 * b); }
static int fx_kit = 0;
/* kit 2: the effects; kit 3 (22 Dec 2026): and the music voice (the SD card's MUSnn.BIN, sd_fs.c sd_music) */
static int fx_probe(void) { fx_kit = FX_CART(0x3FFE00) == 0x5346 ? FX_CART(0x3FFE02) : 0; return fx_kit >= 2 && fx_kit < 16; }
static int fx_mus_track = 0;
int cda_now = 0;        /* the CD track asked for last, for the Audio options (o_main.c); 0: FM, or none */
/* CARTSD (22 Dec 2026, the owner: "could the FPGA and the SEGACD be separated and toggled in the options menu"): with a
   Sega CD attached, the Audio options' "Sega CD" row says what it plays - bit 0 the effects (its PCM chip, Fusion's
   own, instead of the FPGA's), bit 1 the music (the CD in its drive, instead of the SD card's files through the FPGA).
   Default 2: the music from the disc, the effects from the FPGA (as V7-V10). Without a Sega CD: the FPGA's, row hidden */
VINT segacd_use = 2;
extern VINT mcd_avail;
#define fx_on (fx_avail && !(mcd_avail && (segacd_use & 1)))
/* the sound pack (22 Dec 2026, the owner): 0 the game's own, 1 Perkristian's, 2 Brutal's - the Audio options' choice
   (saved), loaded into the core's bank when it differs from the one there. The effects are the FPGA's with a Sega CD
   attached too, so the packs are offered then as well (the owner: "if I am wrong then leave them enabled") */
VINT sfxpack = 0;
static VINT fx_pack_loaded = 0;
#define fx_music (fx_avail && fx_kit >= 3)
static void fx_lr(int sep, int vol, int *l, int *r)
{
	/* V19 (the owner, on the console: crackling in busy scenes, gone with the CD volume down - "the SFX default output
	   needs to go down with it"): 0-255 -> 0-63, half of what V18 sent. A voice at 127 and the music at 127 are each
	   the core's full scale: six voices and a CD track mastered to the top ran into the mix's clamp */
	int v = vol >> 2;
	if (sep >= 255) { *l = *r = v; return; }
	*l = (v * (2 * (256 - sep) > 256 ? 256 : 2 * (256 - sep))) >> 8;
	*r = (v * (2 * sep > 256 ? 256 : 2 * sep)) >> 8;
}
static int fx_muffle(int vol) { return vol >= 160 ? 0 : (160 - vol) >> 1; }
static void fx_play(int src, int id, int sep, int vol, int freq)
{
	int l, r, v = src - 1, p;
	if (v < 0 || v >= SFXCHANNELS || id <= 0 || id > 127) return;
	p = freq ? (freq * 1024) / 11025 : 1024;
	if (p < 1) p = 1; if (p > 16383) p = 16383;
	fx_pitch[v] = (uint16_t)p;
	fx_lr(sep, vol, &l, &r);
	fx_b(0x80 | v); fx_b(id); fx_b(l); fx_b(r); fx_b(p >> 7); fx_b(p & 127); fx_b(fx_muffle(vol)); fx_b(24);   /* (the echo's send halved with the voice: V19) */
}
static void fx_update(int src, int sep, int vol)
{
	int l, r, v = src - 1, p;
	if (v < 0 || v >= SFXCHANNELS) return;
	p = fx_pitch[v];
	fx_lr(sep, vol, &l, &r);
	fx_b(0x90 | v); fx_b(l); fx_b(r); fx_b(p >> 7); fx_b(p & 127); fx_b(fx_muffle(vol)); fx_b(24);   /* (the echo's send halved with the voice: V19) */
}
#ifdef FXDIAG_NOSTATUS
static int fx_status(void) { return 0; }
#else
static int fx_status(void) { return FX_CART(0x3FFE04); }
#endif
static void fx_alloff(void) { fx_b(0xC0); }
/* V16 (fpga/doomsfx kit 5): the music streamed - a track of any length, stereo.  The 68000 has the MCU copy the file 16 KB
   at a time into the cart's SRAM ring (512 KB; src-md/sd_fs.c sd_stream_piece), the core plays it from there and tells
   where it is (status word 8: the ring's word / 4).  fx_stream_feed, once a tic, asks for the next piece when the ring
   has room (one piece a call at most). */
#define fx_stream (fx_avail && fx_kit >= 6)   /* (V18's files are 44,100 Hz: kit 6) */
int fx_strm_msps = -1;                  /* V18: how long both SH2s stood still for the stream's pieces, in 1/16 ms a
                                           second (-1: no stream) - the
                                           Audio options show it (o_main.c) */
int fx_strm_held = 0;                   /* V18: the core's status word 9 - the samples this track stood still because the
                                           core's queue was empty (the MCU kept the chip too long, or the feed came late) */
static int fx_strm_t0 = 0, fx_strm_wait = 0;
static int fx_strm_on = 0, fx_strm_loop = 0;
static void S_PlayCDTrack(int playtrack, int looping);
static unsigned fx_strm_fed = 0, fx_strm_used = 0, fx_strm_tic = 0;
static uint16_t fx_strm_rp = 0;
static void fx_musoff(void) { fx_b(0xE0); fx_mus_track = 0; fx_strm_on = 0; fx_strm_msps = -1; }
void fx_stream_feed(void)
{
	uint16_t rp;
	unsigned ahead, n;
	if (!fx_strm_on)
		return;
	if (!(fx_status() & 0x100)) { fx_strm_on = 0; return; }    /* the track ended (or was never there) */
	rp = FX_CART(0x3FFE10);
	fx_strm_used += (unsigned)(uint16_t)(rp - fx_strm_rp) << 3;
	fx_strm_rp = rp;
	ahead = fx_strm_fed - fx_strm_used;
	fx_strm_tic++;
	if ((int)ahead < 0)
	{
		/* the core is past what the ring holds (the game stood still for longer than the ring lasts): it is playing
		   what was there before.  The track from its start again */
		int t = fx_mus_track, l = fx_strm_loop;
		fx_musoff();
		S_PlayCDTrack(t, l);
		return;
	}
	{   /* V18: what the pieces cost - the time this CPU waits for them, a second: published every 2 s */
		int now = Mars_GetTicCount(), el = now - fx_strm_t0;          /* (vertical blanks) */
		if (el >= 120 || el < 0)
		{
			/* the wait is in the Genesis' lines (63.6 us: 65/64 of 1/16 ms); here in 1/16 ms a second */
			if (el >= 120) fx_strm_msps = (int)((unsigned)fx_strm_wait * (unsigned)(65 * Mars_RefreshHZ()) / (unsigned)(64 * el));
			fx_strm_wait = 0;
			fx_strm_t0 = now;
			fx_strm_held = FX_CART(0x3FFE12);
		}
	}
	if (ahead > 0x80000 - 0x8000)              /* the ring is full (a piece is 8 KB; the core's queue is behind its place) */
		return;
	{
		/* (the 68000 times it, by the Genesis' lines: src-md/sd_fs.c sd_stream_piece_t.  The SH2's WDT, which
		   I_GetFRTCounter reads, only runs in the debug display, and its FRT is the 32X's own) */
		while (MARS_SYS_COMM0);
		*(volatile unsigned *)&MARS_SYS_COMM8 = 0;
		MARS_SYS_COMM0 = 0x2F00;               /* src-md/crt0.s stream_piece */
		while (MARS_SYS_COMM0);
		n = *(volatile unsigned *)&MARS_SYS_COMM8;
		fx_strm_wait += n >> 16;
		n &= 0xFFFF;
	}
	if (n) fx_strm_fed += n;
}
/* the room: a sky overhead - a long faint echo; indoors - the taller and the more walls, the bigger and the louder */
static void fx_room_update(void)
{
	player_t *pl = &players[consoleplayer];
	sector_t *sec;
	subsector_t *ss;
	int size, mix;
	/* (V5 on the console: this locked the game before SELECT GAME - a player's mobj from no level yet, read through;
	   ares reads any address. Now only a subsector of the level loaded, and its sector within the level's) */
	if (!playeringame[consoleplayer] || !pl->mo || !subsectors || !sectors || numsubsectors <= 0) return;
	if ((uintptr_t)pl->mo < 0x06000000 || (uintptr_t)pl->mo >= 0x06040000) return;
	ss = pl->mo->subsector;
	if (ss < subsectors || ss >= subsectors + numsubsectors) return;
	if (ss->sector < 0 || ss->sector >= numsectors) return;
	sec = SSEC_SECTOR(ss);
	if (sec->ceilingpic == (uint8_t)-1) { size = 127; mix = 24; }
	else {
		int h = (sec->ceilingheight - sec->floorheight) >> FRACBITS;
		size = (h >> 2) + sec->linecount * 2;
		if (size > 127) size = 127; if (size < 0) size = 0;
		mix = 16 + size / 3;
	}
	if (size == fx_room && mix == fx_mix) return;
	fx_room = size; fx_mix = mix;
	fx_b(0xB0); fx_b(size); fx_b(mix);
}
/* the pitch varied a little (PC DOOM 1.1's habit), but not for the item and switch sounds */
static int fx_vary(int sound_id, int freq)
{
	static uint32_t seed = 0x1234567;
	if (!fx_on || freq) return freq;
	switch (sound_id) {
	case sfx_itemup: case sfx_wpnup: case sfx_getpow: case sfx_swtchn: case sfx_swtchx:
		return freq;
	}
	seed = seed * 1103515245u + 12345u;
	return 11025 + (int)((seed >> 16) % 1325) - 662;          /* +-6 % */
}
#define MCD_PLAY(src, id, sep, vol, freq) do { if (fx_on) fx_play(src, id, sep, vol, freq); else Mars_MCDPlaySfx(src, id, sep, vol, freq); } while (0)
#define MCD_UPDATE(src, sep, vol, freq) do { if (fx_on) fx_update(src, sep, vol); else Mars_MCDUpdateSfx(src, sep, vol, freq); } while (0)
#define MCD_FLUSH() do { if (!fx_on) Mars_MCDFlushSfx(); } while (0)
#define MCD_CLEAR() do { if (fx_on) fx_alloff(); else Mars_MCDClearSfx(); } while (0)
#define MCD_STATUS() (fx_on ? fx_status() : Mars_MCDGetSfxPlaybackStatus())
#else
#define MCD_PLAY Mars_MCDPlaySfx
#define MCD_UPDATE Mars_MCDUpdateSfx
#define MCD_FLUSH Mars_MCDFlushSfx
#define MCD_CLEAR Mars_MCDClearSfx
#define MCD_STATUS Mars_MCDGetSfxPlaybackStatus
#define fx_avail 0
#endif

#define S_SEP_VOL_TO_MCD(sep,vol) do { if ((sep) > 254) (sep) = 254; (vol) <<= 2; /* 64 -> 256 max */ if ((vol) > 255) (vol) = 255; } while (0)

#ifdef DISABLE_DMA_SOUND
#define S_USE_MEGACD_DRV() (mcd_avail || fx_avail)
#else
#define S_USE_MEGACD_DRV() (mcd_avail && (cdsfx || sfxdriver == sfxdriver_auto || sfxdriver == sfxdriver_mcd))
#endif

enum
{
	SNDCMD_NONE,
	SNDCMD_CLEAR,
	SNDCMD_STARTSND,
	SNDCMD_STARTORGSND,
	SNDCMD_STARTFIXEDORGSND,
};

#ifndef DISABLE_DMA_SOUND
static uint8_t snd_bufidx = 0;
int16_t __attribute__((aligned(16))) snd_buffer[2][MAX_SAMPLES * 2];

sfxchannel_t	pcmchannel;

int __attribute__((aligned(16))) pcm_data[4];

static marsrb_t	soundcmds = { 0 };

static VINT snd_nopaintcount = 0;
#endif

static uint8_t	snd_init = 0;

static lumpinfo_t *vgm_tracks = NULL;
uint8_t			*vgm_ptr;

char 			spcmDir[9] = { 0 };

sfxchannel_t	sfxchannels[SFXCHANNELS];

VINT 			sfxvolume = 64;	/* range 0 - 64 */
VINT 			musicvolume = 64;	/* range 0 - 64 */

static VINT 	oldmusvol = -1;
#ifdef CARTSD
/* V19: the slider's top is half the core's scale (V18: all of it), as the voices */
static int fx_musvol(void) { int v = musicvolume; return v > 64 ? 64 : v < 0 ? 0 : v; }
#endif

VINT			musictype = mustype_fm;

static VINT		curmusic, muslooping = 0, curcdtrack = cdtrack_none;
int             samplecount = 0;

VINT 			cdsfx = 0;

VINT 			sfxdriver = sfxdriver_auto, mcd_avail = 0; // 0 - auto, 2 - megacd, 2 - 32x

extern degenmobj_t emptymobj;

static sfxchannel_t *S_AllocateChannel(mobj_t* mobj, unsigned sound_id, int vol, int freq);
#ifndef DISABLE_DMA_SOUND
static void S_SetChannelData(sfxchannel_t* channel);
int S_PaintChannel4IMA(void* mixer, int16_t* buffer, int32_t cnt, int32_t scale) ATTR_DATA_CACHE_ALIGN;
int S_PaintChannel4IMA2x(void* mixer, int16_t* buffer, int32_t cnt, int32_t scale) ATTR_DATA_CACHE_ALIGN;
void S_PaintChannel8(void* mixer, int16_t* buffer, int32_t cnt, int32_t scale) ATTR_DATA_CACHE_ALIGN;
static int S_PaintChannel(sfxchannel_t *ch, int16_t* buffer, int painted) ATTR_DATA_CACHE_ALIGN;
static void S_Update(int16_t* buffer) ATTR_DATA_CACHE_ALIGN;
static void S_UpdatePCM(void) ATTR_DATA_CACHE_ALIGN;
static void S_Sec_DMA1Handler(void);
#endif
static void S_StartSoundEx(mobj_t *mobj, int sound_id, getsoundpos_t getpos, fixed_t *fixedorg);
static void S_SpatializeAt(fixed_t*origin, mobj_t* listener, int* pvol, int* psep) ATTR_DATA_CACHE_ALIGN;
static void S_Spatialize(mobj_t* mobj, int* pvol, int* psep, getsoundpos_t getpos, fixed_t *fixedorg) ATTR_DATA_CACHE_ALIGN;
static void S_SpatializeAll(void) ATTR_DATA_CACHE_ALIGN;

static void S_Pri_CmdHandler(void);

void Mars_Sec_InitSoundDMA(int initfull) __attribute__((noinline));
void Mars_Sec_ReadSoundCmds(void) ATTR_DATA_OPTIMIZE_NONE;

/*
==================
=
= S_Init
=
==================
*/

void S_Init(void)
{
	int		i;
	int 	start, end;
	VINT 	lumps[NUMSFX > 99 ? NUMSFX : 99];

	for (i = 0; i < SFXCHANNELS; i++)
		sfxchannels[i].data = NULL;

	// check if CD is available, reset the driver option if not
	mcd_avail = S_CDAvailable() & 0x1;
#ifdef CARTSD
#ifndef CARTX
	fx_avail = fx_probe();
#ifdef FXDIAG_PROBEONLY             /* (V5 locked on the console with the core: which part?) the core's status read, nothing else */
	fx_avail = 0;
#endif
	if (fx_avail) fx_alloff();
#endif
#endif
	if (!mcd_avail)
		sfxdriver = sfxdriver_auto;
	else
		sfxdriver = sfxdriver_mcd;

	/* init sound effects */
	for (i=1 ; i < NUMSFX ; i++)
	{
		S_sfx[i].lump = -1;
	}

	cdsfx = 0;
	
	W_LoadPWAD(PWAD_CD);

	/* build an in-memory PWAD with all SFX */
	start = W_CheckNumForName("DS_START");
	end = W_CheckNumForName("DS_END");
	if (start >= 0 && end > start + 1)
	{
		int numsfx = end - start - 1;
		if (numsfx > NUMSFX)
			numsfx = NUMSFX;

		for (i=1 ; i < NUMSFX ; i++)
		{
			S_sfx[i].lump = W_CheckRangeForName(S_sfxnames[i], start, end);
		}

		if (W_IsIWad(start))
		{
			cdsfx = 0;

			// upload sfx from ROM into PRG RAM
			if (mcd_avail)
			{
				for (i=1 ; i < NUMSFX ; i++)
				{
					int lump = S_sfx[i].lump;
					if (lump < 0) {
						continue;
					}
					Mars_MCDLoadSfx(i, W_POINTLUMPNUM(lump), W_LumpLength(lump));
				}
			}
		}
		else
		{
			// load sfx from the CD into PRG RAM
			// the local PWM driver must also be disabled
			lumpinfo_t li[NUMSFX];
			int sfxol[NUMSFX*2];

			cdsfx = 1;

			for (i = 0; i < NUMSFX; i++)
			{
				if (S_sfx[i].lump >= 0)
					S_sfx[i].lump -= start;
			}

			for (i = 0; i < numsfx; i++)
				lumps[i] = start + 1 + i;

			W_CacheWADLumps(li, numsfx, lumps, false);

			/* load all SFX in a single batch */
			for (i = 0; i < numsfx; i++)
			{
				sfxol[i*2] = li[i].filepos;
				sfxol[i*2+1] = li[i].size;
			}

			/* (the FPGA's bank is in the cart already: SFXBANK.BIN, the 68000's start); with a Sega CD the effects go
			   into its PCM chip too, for the Audio options' "Sega CD" row (marssound.c segacd_use) */
			if (!fx_avail || mcd_avail)
				Mars_MCDLoadSfxFileOfs(1, numsfx, SOUNDS_PWAD_NAME, sfxol);
		}
	}

	W_LoadPWAD(PWAD_NONE);

	Mars_SetPriCmdCallback(&S_Pri_CmdHandler);

#ifndef DISABLE_DMA_SOUND
	Mars_RB_ResetAll(&soundcmds);
#endif

	Mars_InitSoundDMA(1);
}

/*
==================
=
= S_InitMusic
=
==================
*/

void S_InitMusic(void)
{
	int		i;
	int		initmusictype;
	int 	start, end;
	VINT 	lumps[99];

	/* init music */
	num_music = 0;
	muslooping = 0;
	S_StopSong();

	S_DeInitMusic();

	W_LoadPWAD(PWAD_CD);

	/* build an in-memory PWAD with all music */
	start = W_CheckNumForName("M_START");
	end = W_CheckNumForName("M_END");
	if (start >= 0 && end > start + 1)
	{
		num_music = end - start - 1;
		if (num_music > 99)
			num_music = 99;
		for (i = 0; i < num_music; i++)
			lumps[i] = start + i + 1;
		vgm_tracks = Z_Malloc(sizeof(*vgm_tracks) * num_music, PU_STATIC);
		W_CacheWADLumps(vgm_tracks, num_music, lumps, false);
	}

	W_LoadPWAD(PWAD_NONE);

	// FIXME: this is ugly, get rid of global variables!

	// musictype is now set to value from SRAM.
	// force proper initialization by resetting it to 'none',
	// so that S_SetMusicType won't ignore the new value
	initmusictype = musictype;
	musictype = mustype_none;
	S_SetMusicType(initmusictype);
}

void S_DeInitMusic(void)
{
	if (vgm_tracks)
		Z_Free(vgm_tracks);
	vgm_tracks = NULL;
}

/*
==================
=
= S_Clear
=
==================
*/

void S_Clear (void)
{
	if (S_USE_MEGACD_DRV())
	{
		D_memset(sfxchannels, 0, sizeof(*sfxchannels) * SFXCHANNELS);
		MCD_CLEAR();
		MCD_FLUSH();
		return;
	}

#ifndef DISABLE_DMA_SOUND
	volatile int tic;
	uint16_t *p = (uint16_t*)Mars_RB_GetWriteBuf(&soundcmds, 8, false);
	if (!p)
		return;
	*p++ = SNDCMD_CLEAR;

	Mars_RB_CommitWrite(&soundcmds);

	/* do not wait the reader indefinitely */
	/* a hack to get Gens KMod working */
	for (tic = I_GetTime(); I_GetTime() < tic + 10; )
	{
		if (Mars_RB_Len(&soundcmds) == 0)
			break;
	}
#endif
}

void S_RestartSounds (void)
{
}

void S_SetSoundDriver (int newdrv)
{
	S_Clear();

#ifndef DISABLE_DMA_SOUND
	sfxdriver = newdrv;
	switch (newdrv) {
		case sfxdriver_pwm:
			Mars_RB_ResetAll(&soundcmds);
			Mars_InitSoundDMA(0);
			break;
	}
#endif
}

/*
==================
=
= S_SpatializeAt
=
==================
*/
static void S_SpatializeAt(fixed_t* origin, mobj_t* listener, int* pvol, int* psep)
{
	int dist_approx;
	int dx, dy;
	angle_t angle;
	int	vol, sep;

	dx = D_abs(origin[0] - listener->x);
	dy = D_abs(origin[1] - listener->y);
	dist_approx = dx + dy - ((dx < dy ? dx : dy) >> 1);
	if (dist_approx > S_CLIPPING_DIST)
	{
		vol = 0;
		sep = 128;
	}
	else
	{
		// angle of source to listener
		angle = R_PointToAngle(listener->x, listener->y,
			origin[0], origin[1]);

		if (angle > listener->angle)
			angle = angle - listener->angle;
		else
			angle = angle + (0xffffffff - listener->angle);
		angle >>= ANGLETOFINESHIFT;

		sep = FixedMul(S_STEREO_SWING, finesine(angle));
		sep >>= FRACBITS;

		sep = 128 - sep;
		if (sep < 0)
			sep = 0;
		else if (sep > 255)
			sep = 255;

		if (dist_approx < S_CLOSE_DIST)
			vol = sfxvolume;
		else if (dist_approx >= S_CLIPPING_DIST)
			vol = 0;
		else
		{
			vol = sfxvolume * (S_CLIPPING_DIST - dist_approx);
			vol = (unsigned)vol / S_ATTENUATOR;
			if (vol > sfxvolume)
				vol = sfxvolume;
		}
	}

	*pvol = vol;
	*psep = sep;
}

/*
==================
=
= S_Spatialize
=
==================
*/
static void S_Spatialize(mobj_t* mobj, int *pvol, int *psep, getsoundpos_t getpos, fixed_t *fixedorg)
{
	int	vol, sep;
	player_t* player = &players[consoleplayer];
	player_t* player2 = &players[consoleplayer^1];
	fixed_t origin[2];
	mobj_t *pemptymobj = (void*)&emptymobj;

	vol = sfxvolume;
	sep = 128;

	if (getpos)
	{
		getpos(mobj, origin);
	}
	else if (mobj)
	{
		origin[0] = mobj->x, origin[1] = mobj->y;
	}
	else
	{
		origin[0] = fixedorg[0], origin[1] = fixedorg[1];
	}

	if (mobj != player->mo && mobj != pemptymobj && player->mo != pemptymobj)
		S_SpatializeAt(origin, player->mo, &vol, &sep);

	if (splitscreen && player2->mo)
	{
		int vol2, sep2;

		vol2 = sfxvolume;
		sep2 = 255;

		if (mobj != player2->mo && mobj != pemptymobj && player2->mo != pemptymobj)
			S_SpatializeAt(origin, player2->mo, &vol2, &sep2);

		sep = 128 + (vol2 - vol) * 2;
		vol = vol2 > vol ? vol2 : vol;
		if (sep < 0) sep = 0;
		else if (sep > 255) sep = 255;
	}

	*pvol = vol;
	*psep = sep;
}

/*
==================
=
= S_SpatializeAll
=
==================
*/

static void S_SpatializeAll(void)
{
	int i;
	mobj_t *mo;

	for (i = 0; i < SFXCHANNELS; i++)
	{
		int vol, sep;
		fixed_t *fixedorg;
		sfxchannel_t* ch = &sfxchannels[i];

		if (!ch->data)
			continue;

		mo = ch->mobj;
		fixedorg = NULL;

		/* */
		/* spatialize */
		/* */
		if (ch->getpos)
		{
		}
		else if (mo)
		{
			Mars_ClearCacheLine(&mo->x);
			Mars_ClearCacheLine(&mo->y);
		}
		else
		{
			fixedorg = ch->origin;
		}

		S_Spatialize(mo, &vol, &sep, ch->getpos, fixedorg);

		if (!vol)
		{
			// inaudible
			ch->data = NULL;
			continue;
		}

		ch->volume = vol;
		ch->pan = sep;
	}
}

/*
==================
=
= S_StartSoundEx
=
==================
*/
static void S_StartSoundEx(mobj_t *mobj, int sound_id, getsoundpos_t getpos, fixed_t *fixedorg)
{
	int vol, sep;
	sfxinfo_t *sfx;
	int freq = 0;
	boolean nosep = false;

	/* Get sound effect data pointer */
	if (sound_id <= 0 || sound_id >= NUMSFX)
		return;

	/* */
	/* spatialize */
	/* */
	S_Spatialize(mobj, &vol, &sep, getpos, fixedorg);
	if (!vol)
		return; /* too far away */

	sfx = &S_sfx[sound_id];
	if (sfx->lump <= 0)
	{
		switch (sound_id)
		{
			// re-use general monster sound effects, but play them at a lower frequency
			case sfx_bospn:
				nosep = true;
				sound_id = sfx_popain;
				freq = 5512;
				break;
			case sfx_bosdth:
				nosep = true;
				sound_id = sfx_podth1;
				freq = 5512;
				break;
			case sfx_secret:
				sound_id = sfx_getpow;
				freq = 7350;
				break;
			case sfx_swtchx:
				sound_id = sfx_swtchn;
				freq = 16500;
				break;
			case sfx_skldth:
			case sfx_noway:
				sound_id = sfx_oof;
				break;
			case sfx_ppopai:
				sound_id = sfx_plpain;
				freq = 7350;
				break;
			case sfx_ppodth:
				sound_id = sfx_pldeth;
				freq = 7350;
				vol >>= 3;
				break;
			case sfx_ppoact:
				sound_id = sfx_oof;
				freq = 3675;
				break;
		}
		sfx = &S_sfx[sound_id];
	}

	if (sfx->lump <= 0)
		return;

#ifdef CARTSD
	freq = fx_vary(sound_id, freq);
#endif

	// HACK: boost volume for item pickups
	if (sound_id == sfx_itemup)
		vol <<= 1;

	if (S_USE_MEGACD_DRV())
	{
		sfxchannel_t *ch;

		ch = S_AllocateChannel(mobj, sound_id, vol, freq);
		if (!ch)
			return;

		ch->getpos = getpos;
		if (fixedorg)
		{
			ch->origin[0] = fixedorg[0];
			ch->origin[1] = fixedorg[1];
		}

		S_SEP_VOL_TO_MCD(sep, vol);
		if (sound_id == sfx_itemup && sep == 128)
			nosep = true;
		if (nosep)
			sep = 255; // full volume from both channels

		// pass appropriate sound id depending on whether it was loaded from the CD or not
		if (cdsfx)
			MCD_PLAY((ch - sfxchannels) + 1, sfx->lump, sep, vol, freq);
		else
			MCD_PLAY((ch - sfxchannels) + 1, sound_id, sep, vol, freq);
		return;
	}

#ifndef DISABLE_DMA_SOUND
	uint16_t* p = (uint16_t*)Mars_RB_GetWriteBuf(&soundcmds, 8, false);
	if (!p)
		return;

	if (fixedorg)
	{
		*p++ = SNDCMD_STARTFIXEDORGSND;
		*p++ = sound_id;
		*(int*)p = fixedorg[0], p += 2;
		*(int*)p = fixedorg[1], p += 2;
		*p++ = vol;
		*p++ = freq;
	}
	else if (getpos)
	{
		*p++ = SNDCMD_STARTORGSND;
		*p++ = sound_id;
		*(int*)p = (intptr_t)mobj, p += 2;
		*(int*)p = (intptr_t)getpos, p += 2;
		*p++ = vol;
		*p++ = freq;
	}
	else
	{
		*p++ = SNDCMD_STARTSND;
		*p++ = sound_id;
		*(int*)p = (intptr_t)mobj, p += 2;
		*p++ = vol;
		*p++ = freq;
	}

	Mars_RB_CommitWrite(&soundcmds);
#endif
}

void S_StartSound(mobj_t* mobj, int sound_id)
{
	if (mobj == NULL)
		mobj = (void *)&emptymobj;
	S_StartSoundEx(mobj, sound_id, NULL, NULL);
}

void S_StartPositionedSound(mobj_t* mobj, int sound_id, getsoundpos_t getpos)
{
	S_StartSoundEx(mobj, sound_id, getpos, NULL);
}

void S_StartFixedSound(int sound_id, fixed_t *origin)
{
	S_StartSoundEx(NULL, sound_id, NULL, origin);
}

/*
===================
=
= S_UpdateSounds
=
===================
*/
int S_PreUpdateSounds(void)
{
	int n = 0;

	if (S_USE_MEGACD_DRV())
	{
		int i;
		sfxchannel_t *ch;
		int status, bit;

		bit = 1;
		status = MCD_STATUS();
		for (ch = sfxchannels, i = 0; i < SFXCHANNELS; i++, ch++, bit <<= 1)
		{
			if (!ch->data)
				continue;

			if (!(status & bit)) {
				// stopped
				ch->data = NULL;
			} else {
				n++;
				ch->position = 1;
			}
		}
	}

	return n;
}

#ifdef CARTSD
int S_SfxPacksAvailable(void) { return fx_avail; }
int S_SegaCDRowAvailable(void) { return fx_avail && mcd_avail; }

/* the Audio options' "Sega CD" row changed (o_main.c): the effects playing stop, the song starts again from its source */
void S_SegaCDUseChanged(int old)
{
	int savemus = curmusic, savecd = curcdtrack, saveloop = muslooping;
	if ((old ^ segacd_use) & 1) {
		fx_alloff();
		Mars_MCDClearSfx();
	}
	if (((old ^ segacd_use) & 2) && musictype == mustype_cd) {
		S_StopSong();
		fx_mus_track = 0;
		curmusic = mus_none; curcdtrack = cdtrack_none; muslooping = -1;
		S_StartSong(savemus, saveloop, savecd);
	}
}

static void fx_pack_update(void)
{
	int want = (fx_avail && sfxpack >= 0 && sfxpack <= 2) ? sfxpack : 0;
	if (!fx_avail || want == fx_pack_loaded)
		return;
	fx_alloff();                               /* no voice reads the bank while the MCU writes it */
	if (fx_music) { fx_b(0xF0); fx_b(0); }     /* the music voice quiet meanwhile (the chip is the MCU's) */
	while (MARS_SYS_COMM0);
	MARS_SYS_COMM2 = want;
	MARS_SYS_COMM0 = 0x1100;                   /* src-md/crt0.s sfx_pack */
	while (MARS_SYS_COMM0);
	if (MARS_SYS_COMM2 == 0x5342)
		fx_pack_loaded = want;
	else
		sfxpack = fx_pack_loaded;              /* (no such file on the card: the choice goes back) */
	if (fx_music) { fx_b(0xF0); fx_b(fx_musvol()); }
}
#endif

void S_UpdateSounds(void)
{
#ifdef CARTSD
	fx_pack_update();
	fx_stream_feed();
#endif
#ifdef CD32X
	if (cdplay_track && cdplay_loop)
	{
		if (mars_cd_reads != cdplay_reads)
		{
			/* the disc was read: the track has stopped */
			cdplay_reads = mars_cd_reads;
			cdplay_quiet = 0;
			cdplay_stopped = 1;
		}
		else if (cdplay_stopped && ++cdplay_quiet >= CDPLAY_QUIET)
		{
			Mars_PlayTrack(1, cdplay_track, cd_pwad_name, -1, 0, 1);
			cdplay_reads = mars_cd_reads;
			cdplay_stopped = 0;
		}
	}
#endif
	if (oldmusvol != musicvolume) {
		if (S_CDAvailable()) {
			int vol = musicvolume*4;
			Mars_SetMusicVolume(vol > 255 ? 255 : vol);
		}
#ifdef CARTSD
		if (fx_music) { fx_b(0xF0); fx_b(fx_musvol()); }
#endif
		oldmusvol = musicvolume;
	}

	if (S_USE_MEGACD_DRV())
	{
		int i;
		sfxchannel_t *ch;

		// spatalize
		S_SpatializeAll();
#ifdef CARTSD
#ifndef FXDIAG_NOROOM
		if (fx_avail) fx_room_update();
#endif
#endif

		for (ch = sfxchannels, i = 0; i < SFXCHANNELS; i++, ch++)
		{
			int vol, sep;

			if (!ch->data)
				continue;

			sep = ch->pan;
			vol = ch->volume;
			S_SEP_VOL_TO_MCD(sep, vol);

			MCD_UPDATE(i + 1, sep, vol, 0);
		}

		MCD_FLUSH();
	}
}

void S_SetSPCMDir(const char *dir)
{
	D_snprintf(spcmDir, sizeof(spcmDir), "%s", dir);
}

void S_SetMusicType(int newtype)
{
	int savemus, savecd, saveloop;

	if (newtype < mustype_none || newtype > mustype_spcmhack)
		return;
	if (musictype == newtype)
		return;
	if (newtype == mustype_spcmhack)
		newtype = mustype_spcm;
#ifdef DISABLE_CDFS
	if (newtype == mustype_spcm)
		newtype = mustype_fm;
#endif
	if (newtype >= mustype_cd && !S_CDAvailable())
		return;
	if (newtype == mustype_spcm && *spcmDir == '\0')
		return;

	S_Clear();

	// restart the current track
	savemus = curmusic;
	savecd = curcdtrack;
	saveloop = muslooping;

	if (musictype != mustype_none)
		S_StopSong();

	curmusic = mus_none;
	musictype = newtype;
	muslooping = -1;
	curcdtrack = cdtrack_none;

	S_StartSong(savemus, saveloop, savecd);
}

int S_CDAvailable(void)
{
	/* recheck cd and get number of tracks */
	Mars_UpdateCD();
	return mars_cd_ok;
}

int S_SongForMapnum(int mapnum)
{
	int numsongs;
	numsongs = num_music;
	if (numsongs <= 0)
		return mus_none;
	return (mapnum - 1) % numsongs + 1;
}

int S_SongForName(const char *str)
{
	int i;
	char name[9];
	int v[2];

	if (num_music == 0)
		return 0;
	if (!str || !*str)
		return 0;

	D_memset (name, 0, 8);
	D_strncpy (name, str, 8);
	name[8] = 0;

	for (i = 0; i < 8; i++) {
		if (name[i] >= 'a' && name[i] <= 'z') {
			name[i] = 'A' + name[i] - 'a';
		}
	}

	D_memcpy(v, name, 8);

	for (i = 0; i < num_music; i++) {
		if (*(int*)&vgm_tracks[i].name[0] == v[0] &&
			*(int*)&vgm_tracks[i].name[4] == v[1])
			return i + 1;
	}

	return mus_none;
}

#ifdef CD32X
static void S_StartSong2(int musiclump, int looping, int cdtrack);
#endif

static void S_PlayCDTrack(int playtrack, int looping)
{
#ifdef CARTSD
	/* CARTSD + kit 3: no disc in a Sega CD (or no Sega CD), the CD track from the SD card instead (src-md/crt0.s
	   start_cd -> sd_music: MUSnn.BIN into the cart, COMM2 = 'MU' when it is there), played by the FPGA's music voice */
	if (fx_music)
	{
		if (fx_mus_track == playtrack && (fx_status() & 0x100))
			return;                         /* playing already (a resume) */
		fx_musoff();                        /* off before the MCU writes over it */
	}
#endif
#ifdef CARTSD
	/* the music not the Sega CD's (its row): 0x4000 asks src-md/crt0.s start_cd for the SD card's file, a disc or not */
	/* V16: 0x2000 - as a stream (kit 5), 0x1000 its loop (Mars_PlayTrack's own loop bit is masked off on the way) */
	Mars_PlayTrack(1, playtrack | (fx_music && mcd_avail && !(segacd_use & 2) ? 0x4000 : 0) | (fx_stream ? 0x2000 | (looping ? 0x1000 : 0) : 0), cd_pwad_name, -1, 0, looping);
#else
	Mars_PlayTrack(1, playtrack, cd_pwad_name, -1, 0, looping);
#endif
#ifdef CARTSD
	if (fx_music && MARS_SYS_COMM2 == 0x4D55)
	{
		fx_mus_track = playtrack;
		if (fx_stream)
		{
			fx_strm_fed = *(volatile unsigned *)&MARS_SYS_COMM8;    /* the first piece is in the ring */
			fx_strm_used = 0; fx_strm_rp = 0; fx_strm_tic = 0; fx_strm_on = 1; fx_strm_loop = looping;
			fx_b(0xD0); fx_b(fx_musvol()); fx_b((looping ? 1 : 0) | 4);
			return;
		}
		fx_b(0xD0); fx_b(fx_musvol()); fx_b(looping ? 1 : 0);
		return;                             /* (not S_CDPlayStarted: no disc whose reads stop it) */
	}
#endif
#ifdef CD32X
	S_CDPlayStarted(playtrack, looping);
#endif
}


void S_StartSong(int musiclump, int looping, int cdtrack)
{
#ifndef CD32X
	int playtrack = 0;
	char filename[64];
	lumpinfo_t *l;
#endif

	if (musiclump < 0)
		musiclump = mus_none;

#ifdef CD32X
	/* CD32X: a game whose DMAPINFO says musicStream = 1 (SIGIL, SIGIL II: no FM music of its own)
	   plays its streamed PCM files (spcmDirs: a folder on the data track), whatever the music
	   option; the other games follow the option (FM: their VGM music, CD: the disc's CD audio
	   tracks, SPCM: Fusion's streamed packs) */
	{
		int savetype = musictype;
		if (musictype != mustype_none && gameinfo.musicStream && spcmDir[0])
			musictype = mustype_spcm;
		/* cdMusic = 1 (SIGIL on the SIGIL CD audio disc): its CD tracks, whatever the option */
		if (musictype != mustype_none && gameinfo.cdMusic)
		{
			if (cdtrack <= 0 || !S_CDAvailable())
			{
				S_StopSong();
				return;
			}
			musictype = mustype_cd;
		}
#ifdef CD32X_CDONLY
		/* the SIGIL CD audio disc: its CD tracks are SIGIL's - the other games keep their FM music */
		else if (musictype == mustype_cd)
			musictype = mustype_fm;
#endif
		if (musictype != mustype_cd)
			cdplay_track = 0;
		S_StartSong2(musiclump, looping, cdtrack);
		musictype = savetype;
	}
}

static void S_StartSong2(int musiclump, int looping, int cdtrack)
{
	int playtrack = 0;
	char filename[64];
	lumpinfo_t *l;
#endif
	int mt = musictype;

#ifdef CARTSD
	/* V12 (23 Dec 2026): "CD" with nothing to play it from - no disc and no MUSnn.BIN, or those files but no FPGA core -
	   plays the game's FM music instead of nothing */
	if (mt == mustype_cd && (!S_CDAvailable() || mars_num_cd_tracks < 2 || (!mcd_avail && !fx_music)))
		mt = mustype_fm;
	/* X7 V7, PRO V16 (23 Dec 2026): the IDKFA disc (26 tracks; its MUSnn.BIN too) has DOOM's songs only, which RESURRECTION
	   uses too. DOOM II and TNT MINI number songs of their own: the count wrapped round and DOOM's played (MAP01: E2M7's).
	   With it they play their own FM music */
	if (mt == mustype_cd && mars_num_cd_tracks == 26 && num_music > 0 && D_strncasecmp(vgm_tracks[0].name, "D_E1M1", 6))
	{
		if (fx_music) fx_musoff();
		mt = mustype_fm;
	}
	if (mt != mustype_cd) cda_now = 0;
#endif

	if (mt == mustype_cd)
	{
		if (S_CDAvailable())
		{
			int num_cd_tracks = (int)mars_num_cd_tracks - 1;
			/* there is a disc with enough tracks */
			if (num_cd_tracks == 0)
				playtrack = -1;
			else if (cdtrack < 0)
				playtrack = num_cd_tracks + cdtrack;
			else
				playtrack = 1 + (cdtrack - 1) % num_cd_tracks;
			playtrack++; // track no 1 is the data track
#ifdef CARTSD
			if (mars_num_cd_tracks == 26 && playtrack == 25)
				playtrack = 26;         /* D_BUNNY: that disc's 25 is E1M9's song a second time */
			cda_now = playtrack;
#endif
		}

		if (playtrack < 0)
			return;

		if (curcdtrack == cdtrack && muslooping == looping)
		{
			S_PlayCDTrack(playtrack, looping);
			return;
		}
	}
	else if (mt == mustype_fm)
	{
		if (musiclump <= num_music)
			playtrack = musiclump;

		if (musiclump == mus_none)
		{
			S_StopSong();
			return;
		}

		if (curmusic == musiclump && muslooping == looping)
			return;
	}
	else if (mt == mustype_spcm)
	{
		char name[9];

		if (musiclump <= num_music)
			playtrack = musiclump;

		if (musiclump == mus_none)
		{
			S_StopSong();
			return;
		}
		if (*spcmDir == '\0')
			return;

		D_memcpy(name, vgm_tracks[playtrack-1].name, 8);
		name[8] = 0;
		D_snprintf(filename, sizeof(filename), "%s/%s.PCM", spcmDir, name);

		if (curmusic == musiclump && muslooping == looping)
		{
			Mars_MCDResumeSPCMTrack();
			return;
		}
	}

	curmusic = musiclump;
	curcdtrack = cdtrack;
	muslooping = looping;
	oldmusvol = -1; // force-update music volume

	if (mt == mustype_none || playtrack == 0)
		return;

	Mars_StopTrack();

#ifndef DISABLE_CDFS
	if (mt == mustype_spcm)
	{
		Mars_PlayTrack(0, playtrack, filename, -1, 0, looping);
		return;
	}
#endif

if (mt == mustype_cd)
	{
		S_PlayCDTrack(playtrack, looping);
		return;
	}

	l = &vgm_tracks[playtrack-1];

	if (cd_pwad_name[0] != '\0')
	{
		Mars_PlayTrack(0, playtrack, cd_pwad_name, l->filepos, l->size, looping);
		return;
	}

	musiclump = W_CheckNumForName(l->name);
	if (musiclump < 0)
		return;

	Mars_PlayTrack(0, playtrack, "", (intptr_t)W_POINTLUMPNUM(musiclump), l->size, looping);
}

void S_StartSongByName(const char *name, int looping, int cdtrack)
{
	int song;

	song = S_SongForName(name);
	if (cdtrack == cdtrack_none)
		cdtrack = song;

	S_StartSong(song, looping, cdtrack);
}

void S_StopSong(void)
{
#ifdef CD32X
	cdplay_track = 0;
#endif
#ifdef CARTSD
	if (fx_music) fx_musoff();
#endif
	Mars_StopTrack();
	curmusic = mus_none;
	curcdtrack = cdtrack_none;
}

#ifndef DISABLE_DMA_SOUND

static void S_ClearPCM(void)
{
	D_memset(pcm_data, 0, sizeof(pcm_data));
	D_memset(&pcmchannel, 0, sizeof(pcmchannel));
	pcmchannel.volume = /*musicvolume*/40; /* 64 seems to be too loud */
	pcmchannel.pan = 128;
}

static void S_UpdatePCM(void)
{
	int inc, len, offs, flag;

	Mars_ClearCacheLine(pcm_data);
	inc = pcm_data[0]; /* cache read line loads all vars at once to cache */
	len = pcm_data[1];
	offs = pcm_data[2];
	flag = pcm_data[3];

	if (flag & 1)
	{
		if (offs == -1)
		{
			pcmchannel.data = NULL;
			((volatile short *)pcm_data)[7] = 0; // unset bit 0 for flag
			return;
		}

		/* do once */
		pcmchannel.position = 0;
		pcmchannel.increment = inc;
		pcmchannel.length = len;
		pcmchannel.data = vgm_ptr + offs;
		((volatile short *)pcm_data)[7] = 0; // unset bit 0 for flag
	}
}

static int S_PaintChannel(sfxchannel_t *ch, int16_t* buffer, int painted)
{
	if (!ch->data)
		return 0;

	if (ch->width == 4)
	{
		int i = MAX_SAMPLES;
		int32_t *end = (int32_t *)buffer + MAX_SAMPLES;
		int (*paintch)(void* mixer, int16_t* buffer, int32_t cnt, int32_t scale);

		// general mixing routine
		paintch = S_PaintChannel4IMA;

		if ((ch->increment < (1 << 14)) && !(ch->increment & (ch->increment-1))) {
			// optimized 2x upsampling mixer: from 11kHz to 22kHz or 44kHz
			paintch = S_PaintChannel4IMA2x;
		}

		do
		{
			if (ch->position >= ch->length)
			{
				// advance to next block
				ch->data += ch->block_size-3;
				ch->length = 0;
			}

			if (!ch->length)
			{
				uint8_t *block = (uint8_t *)ch->data;
				int block_size = ch->block_size;

				if (block_size > ch->remaining_bytes)
					block_size = ch->remaining_bytes;
				if (block_size < 4)
				{
					// EOF
					ch->data = NULL;
					break;
				}

				ch->position = 1 << 14;
				ch->prev_pos = -1; // force output of initial predictor
				ch->length = ((block_size-3) << 1) << 14;
				// initial step_index : initial predictor
				ch->loop_length = (((unsigned)block[2]*2) << 16) | ((unsigned)block[1] << 8) | block[0];
				ch->data += 3;
				ch->remaining_bytes -= block_size;
			}

			i = paintch(ch, (int16_t *)(end - i), i, 64);
		} while (i > 0);

		painted = MAX_SAMPLES - i;
	}
	else
	{
		S_PaintChannel8(ch, buffer, MAX_SAMPLES, 64);
		if (ch->position >= ch->length)
		{
			ch->data = NULL;
		}

		painted = MAX_SAMPLES;
	}

	return painted;
}

static void S_Update(int16_t* buffer)
{
	int i;
	int32_t *b2;
	int c, l, h;
	mobj_t* mo;
	int painted = 0, nopaint = 0;

	S_UpdatePCM();

	Mars_ClearCacheLine(&sfxvolume);
	Mars_ClearCacheLine(&musicvolume);
	Mars_ClearCacheLine(&sfxdriver);

	if (pcmchannel.data)
	{
		nopaint = 0;
	}
	else
	{
		nopaint = snd_nopaintcount;
		if (S_USE_MEGACD_DRV())
		{
			nopaint++;
		}
		else
		{
			for (i = 0; i < SFXCHANNELS; i++)
			{
				if (sfxchannels[i].data)
					break;
			}
			if (i == SFXCHANNELS)
				nopaint++;
			else
				nopaint = 0;
		}
	}

	if (nopaint > 2)
	{
		// we haven't painted the sound channels to the output buffer
		// for over two frames, both buffers are cleared and safe to
		// point the DMA to
		snd_nopaintcount = 3;
		return;
	}
	
	snd_nopaintcount = nopaint;

	b2 = (int32_t *)buffer;
	for (i = 0; i < MAX_SAMPLES; i++)
	{
		*b2++ = 0;
	}

	/* keep updating the channel until done */
	painted += S_PaintChannel(&pcmchannel, buffer, painted);

	if (!S_USE_MEGACD_DRV())
	{
		boolean spatialize = samplecount >= SPATIALIZATION_SRATE;

		if (spatialize)
		{
			for (i = 0; i < MAXPLAYERS; i++)
			{
				player_t* player = &players[i];
				if (!playeringame[i])
					continue;

				Mars_ClearCacheLine(&player->mo);

				mo = player->mo;
				Mars_ClearCacheLine(&mo->x);
				Mars_ClearCacheLine(&mo->y);
				Mars_ClearCacheLine(&mo->angle);
			}

			S_SpatializeAll();
		}

		for (i = 0; i < SFXCHANNELS; i++)
		{
			sfxchannel_t* ch = &sfxchannels[i];

			if (!ch->data)
				continue;

			painted += S_PaintChannel(ch, buffer, painted);
		}
	}

	if (samplecount >= SPATIALIZATION_SRATE)
		samplecount -= SPATIALIZATION_SRATE;
	samplecount += MAX_SAMPLES;

#ifdef MARS
	// force GCC into keeping constants in registers as it 
	// is stupid enough to reload them on each loop iteration
	__asm volatile("mov %1,%0\n\t" : "=&r" (c) : "r"(SAMPLE_CENTER));
	__asm volatile("mov %1,%0\n\t" : "=&r" (l) : "r"(SAMPLE_MIN));
	__asm volatile("mov %1,%0\n\t" : "=&r" (h) : "r"(SAMPLE_MAX));
#else
	c = SAMPLE_CENTER, l = SAMPLE_MIN, h = SAMPLE_MAX;
#endif

	// convert buffer from s16 pcm samples to u16 pwm samples
	b2 = (int32_t *)buffer;
	for (i = 0; i < MAX_SAMPLES; i++)
	{
		int s, s1, s2;
		s = (int16_t)(*b2 >> 16) + c;
		s1 = (s < l) ? l : (s > h) ? h : s;
		s = (int16_t)(*b2      ) + c;
		s2 = (s < l) ? l : (s > h) ? h : s;
		*b2++ = (s1 << 16) | s2;
	}
}

static void S_Sec_DMA1Handler(void)
{
	Mars_ClearCacheLine(&sfxdriver);

	if (snd_nopaintcount > 2 && S_USE_MEGACD_DRV())
	{
		snd_init = 0;
		Mars_RB_ResetRead(&soundcmds);
		return;
	}

	// start DMA on buffer and fill the other one
	SH2_DMA_SAR1 = (uintptr_t)snd_buffer[snd_bufidx];
	SH2_DMA_TCR1 = MAX_SAMPLES; // number longs
	SH2_DMA_CHCR1 = 0x18E5; // dest fixed, src incr, size long, ext req, dack mem to dev, dack hi, dack edge, dreq rising edge, cycle-steal, dual addr, intr enabled, clear TE, dma enabled

	snd_bufidx ^= 1; // flip audio buffer

	Mars_Sec_ReadSoundCmds();

	S_Update(snd_buffer[snd_bufidx]);
}

#endif

/*
==================
=
= S_AllocateChannel
=
==================
*/
static sfxchannel_t *S_AllocateChannel(mobj_t* mobj, unsigned sound_id, int vol, int freq)
{
	sfxchannel_t* channel, * newchannel;
	int i;
#ifndef DISABLE_DMA_SOUND
	int length = 0;
#endif
	sfxinfo_t* sfx;
	sfx_t* md_data;

	newchannel = NULL;
	sfx = &S_sfx[sound_id];
	if (sfx->lump <= 0)
		return NULL;

	if (S_USE_MEGACD_DRV())
	{
		// dummy data to trick NULL pointer checks
		md_data = (void *)sfx;
	}
	else
	{
#ifndef DISABLE_DMA_SOUND
		md_data = W_POINTLUMPNUM(sfx->lump);
		length = md_data->samples;
		if (length < 4)
#endif
			return NULL;
	}

	/* reject sounds started at the same instant and singular sounds */
	for (channel = sfxchannels, i = 0; i < SFXCHANNELS; i++, channel++)
	{
		if (channel->sfx == sfx && channel->freq == freq)
		{
			if (channel->position <= 0) /* ADPCM has the position set to -1 initially */
			{
				if (channel->volume < vol)
				{
					newchannel = channel;
					goto gotchannel;	/* overlay this	*/
				}
				return NULL;		/* exact sound already started */
			}

			if (sfx->singularity)
			{
				newchannel = channel;	/* overlay this	*/
				goto gotchannel;
			}
		}
		if (mobj && channel->mobj == mobj)
		{	/* cut off whatever was coming from this origin */
			newchannel = channel;
			goto gotchannel;
		}

		if (channel->data == NULL)
			newchannel = channel;	/* this is a dead channel, ok to reuse */
	}

	/* if there weren't any dead channels, try to kill an equal or lower */
	/* priority channel */

	if (!newchannel)
	{
		for (newchannel = sfxchannels, i = 0; i < SFXCHANNELS; i++, newchannel++)
			if (newchannel->sfx->priority >= sfx->priority)
				goto gotchannel;
		return NULL;		/* couldn't override a channel */
	}

	/* */
	/* fill in the new values */
	/* */
gotchannel:
	newchannel->freq = freq;
#ifndef DISABLE_DMA_SOUND
	newchannel->length = length << 14;
	newchannel->loop_length = 0;
	newchannel->width = 8;
#endif
	newchannel->data = (void *)md_data;
	newchannel->position = 0;

	newchannel->sfx = sfx;
	newchannel->mobj = mobj;
	newchannel->getpos = NULL;

	// volume and panning will be updated later in S_Spatialize
	newchannel->volume = vol;
	newchannel->pan = 128;

	return newchannel;
}

#ifndef DISABLE_DMA_SOUND

static void S_SetChannelData(sfxchannel_t* channel)
{
	int length;
	sfx_t* md_data;
	int block_align;
	int sample_rate;

	md_data = (void*)channel->data;
	length = md_data->samples;

	if (length != 0x52494646) { // RIFF
		channel->data = &md_data->data[0];
		return;
	}

	// find the format chunk
	uint16_t *chunk = (uint16_t *)((char *)md_data + 12);
	uint16_t *end = (uint16_t *)((char *)md_data + 0x40 - 4);
	int format = 0;

	// set default sample rate and block size
	sample_rate = 11025;
	block_align = 256;

	while (chunk < end) {
		// a long value in little endian format
		length = S_LE_LONG(&chunk[2]);

		if (chunk[0] == 0x6461 && chunk[1] == 0x7461) // 'data'
			break;

		if (chunk[0] == 0x666D && chunk[1] == 0x7420) // 'fmt '
		{
			sample_rate = S_LE_LONG(&chunk[6]);
			block_align = S_LE_SHORT(&chunk[10]);

			format = S_LE_SHORT(&chunk[4]);
			if (format == S_WAV_FORMAT_EXTENSIBLE && length == 40) {
				format = S_LE_LONG(&chunk[16]); // sub-format
			}

			// increment = (SampleRate << 14) / mixer sample rate
			if (sample_rate > SAMPLE_RATE)
				sample_rate = SAMPLE_RATE;
		}

		chunk += 4 + ((length + 1) >> 1);
	}

	if (chunk >= end) {
		channel->data = NULL;
		return;
	}

	if (!channel->freq) {
		channel->freq = sample_rate;
	}

	if (channel->freq > SAMPLE_RATE) {
		channel->increment = 1 << 14; // limit increment to max of 1.0
	} else {
		channel->increment = (channel->freq << 14) / SAMPLE_RATE;
	}
	channel->block_size = block_align;
	channel->data = (uint8_t *)&chunk[4];
	if (format == S_WAV_FORMAT_PCM) {
		channel->length = length << 14;
		channel->loop_length = 0;
		channel->width = 8;
		channel->position = 0;
	}
	else if (format == S_WAV_FORMAT_IMA_ADPCM) {
		channel->remaining_bytes = length;
		channel->length = 0;
		channel->loop_length = 0;
		channel->width = 4;
		channel->position = -1;
	}
	else {
		channel->data = NULL;
		return;
	}
}

void Mars_Sec_ReadSoundCmds(void)
{
	if (!snd_init)
		return;

	while (Mars_RB_Len(&soundcmds) >= 8) {
		short* p = Mars_RB_GetReadBuf(&soundcmds, 8);
		sfxchannel_t *ch = NULL;

		int cmd = *p;
		switch (cmd) {
		case SNDCMD_CLEAR:
			D_memset(sfxchannels, 0, sizeof(*sfxchannels) * SFXCHANNELS);
			snd_nopaintcount = 0;
			S_ClearPCM();
			break;
		case SNDCMD_STARTSND:
			ch = S_AllocateChannel((void*)(*(intptr_t*)&p[2]), p[1], p[4], p[5]);
			break;
		case SNDCMD_STARTORGSND:
			ch = S_AllocateChannel((void*)(*(intptr_t*)&p[2]), p[1], p[6], p[7]);
			if (ch)
				ch->getpos = (getsoundpos_t)(*(intptr_t*)&p[4]);
			break;
		case SNDCMD_STARTFIXEDORGSND:
			ch = S_AllocateChannel(NULL, p[1], p[6], p[7]);
			if (ch)
			{
				ch->origin[0] = (*(intptr_t*)&p[2]);
				ch->origin[1] = (*(intptr_t*)&p[4]);
			}
			break;
		}

		Mars_RB_CommitRead(&soundcmds);

		if (ch) {
			S_SetChannelData(ch);
		}
	}
}

#endif

void Mars_Sec_InitSoundDMA(int initfull)
{
	Mars_ClearCache();

#ifndef DISABLE_DMA_SOUND
	if (initfull)
	{
		// init DMA
		SH2_DMA_SAR1 = 0;
		SH2_DMA_DAR1 = (uint32_t)&MARS_PWM_STEREO; // storing a long here will set the left and right channels
		SH2_DMA_TCR1 = 0;
		SH2_DMA_CHCR1 = 0;
		SH2_DMA_DRCR1 = 0;

		// init the sound hardware
	 	Mars_InitPWM(SAMPLE_RATE, SAMPLE_MIN, SAMPLE_MAX);
	}

	Mars_RB_ResetRead(&soundcmds);

	Mars_SetSecDMA1Callback(&S_Sec_DMA1Handler);

	snd_bufidx = 0;

	snd_nopaintcount = 0;
	snd_init = 1;

	S_ClearPCM();

	// fill first buffer
	S_Update(snd_buffer[snd_bufidx]);

	// start DMA
	S_Sec_DMA1Handler();
#endif

	snd_init = 1;
}

static void S_Pri_CmdHandler(void)
{
#ifdef DISABLE_DMA_SOUND
	int __attribute__((aligned(16))) pcm_data[4];
#endif
	volatile int *pcm_cachethru = (volatile int *)((intptr_t)pcm_data | 0x20000000);
	unsigned int offs, len, freq;

	((volatile short *)pcm_cachethru)[7] = 0;	/* make sure data array isn't being read */

	// check comm0 for command
	if (MARS_SYS_COMM0 == 0xFFFF)
	{
		/* stop pcm channel */
		pcm_cachethru[2] = -1;
		pcm_cachethru[3] = 1;
	}
	else
	{
		freq = (unsigned)MARS_SYS_COMM0;

		/* top 8 bits of COMM2 */
		offs = ((unsigned)(MARS_SYS_COMM2 & 0x00FF) << 16);
		/* lower 8 bits of COMM2 */
		len = ((unsigned)(MARS_SYS_COMM2 & 0xFF00) << 8);

		/* handshake */
		for (MARS_SYS_COMM0 = 0; MARS_SYS_COMM0 == 0; );

		offs = offs | (unsigned)MARS_SYS_COMM2;
		/* COMM0 has the LSB set to 1 */ 
		len = len | ((unsigned)MARS_SYS_COMM0 >> 1);

		/* limit offset and length to 1M since that's our block size */
		offs &= 0xFFFFF;
		len &= 0xFFFFF;

		pcm_cachethru[0] = (freq << 14) / SAMPLE_RATE;
		pcm_cachethru[1] = len << 14;
		pcm_cachethru[2] = offs;
		pcm_cachethru[3] = 1;
	}

	Mars_ClearCacheLine(&snd_init);

	if (!snd_init)
	{
		Mars_InitSoundDMA(0);
	}
}
