/* doomsfx.h - DOOM CD32X's sound-effects core for the Mega EverDrive PRO: its interface and its C model.
   This model is the definition: the RTL (fpga/doomsfx/rtl/doomsfx_core.sv) and the ares model give the same
   samples, word for word. MIT licence. */
#ifndef DOOMSFX_H
#define DOOMSFX_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* ---- the cart (EverDrive addresses; an SH2 reads cart A at 0x22000000 + A) ------------------------------------
   Commands are READS (the SH2s cannot write the cart; kit 1 on the console: every read reaches the core):
   a read at SFX_CMD + 2b sends the byte b (0-255). Status words at SFX_STATUS + 2k. The game's ROM must end below
   SFX_CMD (build.sh checks). */
#define SFX_CMD      0x3FFC00
#define SFX_STATUS   0x3FFE00
#define SFX_KIT      0x0003      /* kit 3: the music voice */
/* status words */
enum { SFXS_MAGIC = 0, SFXS_KIT, SFXS_ACTIVE, SFXS_CMDS, SFXS_BAD, SFXS_TICKS, SFXS_LASTOP, SFXS_COUNT, SFXS_N };
#define SFX_MAGIC    0x5346      /* 'SF' */

/* ---- the command bytes: a byte with bit 7 set starts a command, its data bytes are 0-127 -----------------------
   A data byte with no command open, or a command byte before the last one had all its data, is counted as bad
   (SFXS_BAD) and the open command dropped. */
#define SFX_OP_PLAY   0x80  /* | voice (0-5): id, vol_l, vol_r, pitch_hi, pitch_lo, muffle, reverb (7 bytes) */
#define SFX_OP_UPDATE 0x90  /* | voice: vol_l, vol_r, pitch_hi, pitch_lo, muffle, reverb (6 bytes) */
#define SFX_OP_STOP   0xA0  /* | voice */
#define SFX_OP_ROOM   0xB0  /* size, mix (2 bytes): the reverb's delay and how much of it is heard */
#define SFX_OP_ALLOFF 0xC0  /* every voice stopped (the reverb's tail dies away by itself) */
#define SFX_OP_MUSIC  0xD0  /* vol, flags (bit 0: loop) (2 bytes): the music from its start (kit 3) */
#define SFX_OP_MUSOFF 0xE0  /* the music stopped */
#define SFX_OP_MUSVOL 0xF0  /* vol (1 byte): the music's volume, playing on */
#define SFX_VOICES    6
/* pitch: 14 bits, source samples per output sample in 1/4096 (the sounds are at 11,025 Hz, the output at 44,100 Hz:
   1024 is the sound's own pitch). vol: 0-127 (127 = x 127/128). muffle: 0-127 (a one-pole low-pass, 0 = none).
   reverb: 0-127, the voice's send. room size 0-127: delay 2048 + 56 x size samples (46-254 ms); mix 0-127. */
#define SFX_PITCH_1   1024

/* ---- the bank (SFXBANK.BIN, tools/make_sfxbank.py), copied to the second PSRAM (cart 0x800000) ----------------
   16-bit words, big-endian: word 0 'SB' (0x5342), word 1 the sounds' count n; then n entries of 4 words: the first
   sample's word (32 bits, from the bank's start), the length in samples (32 bits); then the samples: signed 16-bit,
   mono, 11,025 Hz. */
#define SFX_BANK_CART 0x800000
#define SFX_BANK_MAGIC 0x5342
#define SFX_LINE      16384      /* the reverb's line, 16-bit samples */
/* ---- the music (kit 3): MUSxx.BIN (tools/make_music.py), copied to the second PSRAM at cart 0xA00000 (word 0x100000
   of the chip; at most 4 MB: banks 28-31 are never used). Words, big-endian: 'MU' (0x4D55), 0, the samples' count
   (32 bits); then IMA ADPCM, mono, 22,050 Hz: byte b holds sample 2b in its high nibble, 2b + 1 in its low one; the
   decoder starts at predictor 0, index 0 (and again at each loop). A sample every other output sample, the one between
   the mean of its two neighbours; out = sample x vol >> 7 into both sides (not the reverb). */
#define SFX_MUSIC_WORD 0x100000
#define SFX_MUSIC_MAGIC 0x4D55

typedef struct {
    uint8_t  on, look;           /* look: the bank entry still to read (PLAY) */
    uint8_t  id, vl, vr, muffle, send;
    uint16_t pitch;
    uint32_t start, len, pos;    /* pos: 16.16, in source samples */
    int32_t  y;                  /* the low-pass's state */
} sfx_voice_t;

typedef struct {
    sfx_voice_t v[SFX_VOICES];
    uint8_t  op, need, got, args[7];
    uint8_t  room, mix;
    int16_t  line[SFX_LINE];
    uint16_t w;
    uint16_t st[SFXS_N];
    uint16_t count;              /* the bank's sound count, read with every lookup */
    uint8_t  m_on, m_loop, m_vol, m_phase, m_start;
    int16_t  m_idx;
    int32_t  m_pred, m_prev;
    uint32_t m_pos, m_len;
} sfx_t;

void    sfx_reset(sfx_t *s);
void    sfx_byte(sfx_t *s, uint8_t b);                       /* a command read */
uint16_t sfx_status(const sfx_t *s, int k);
/* one output sample (44,100 Hz); bank: the bank's words as the PSRAM holds them (host order), nwords long */
void    sfx_tick(sfx_t *s, const uint16_t *bank, uint32_t nwords, int16_t *l, int16_t *r);

#ifdef __cplusplus
}
#endif
#endif
