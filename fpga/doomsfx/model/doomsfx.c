/* doomsfx.c - the model (doomsfx.h). Integer arithmetic only, as the RTL does it: >> is arithmetic. */
#include <string.h>
#include "doomsfx.h"

static int32_t clamp16(int32_t x) { return x > 32767 ? 32767 : x < -32768 ? -32768 : x; }

void sfx_reset(sfx_t *s)
{
    memset(s, 0, sizeof *s);
    s->st[SFXS_MAGIC] = SFX_MAGIC;
    s->st[SFXS_KIT] = SFX_KIT;
}

static int nargs(uint8_t op)
{
    switch (op & 0xF0) {
    case SFX_OP_PLAY: return 7;
    case SFX_OP_UPDATE: return 6;
    case SFX_OP_STOP: return 0;
    case SFX_OP_ROOM: return 2;
    case SFX_OP_ALLOFF: return 0;
    case SFX_OP_MUSIC: return 2;
    case SFX_OP_MUSOFF: return 0;
    case SFX_OP_MUSVOL: return 1;
    }
    return -1;
}

static void run(sfx_t *s)
{
    uint8_t op = s->op, vi = op & 0x0F;
    const uint8_t *a = s->args;
    s->st[SFXS_CMDS]++;
    s->st[SFXS_LASTOP] = op;
    switch (op & 0xF0) {
    case SFX_OP_PLAY:
        if (vi >= SFX_VOICES) { s->st[SFXS_BAD]++; break; }
        s->v[vi].on = 0; s->v[vi].look = 1; s->v[vi].id = a[0];
        s->v[vi].vl = a[1]; s->v[vi].vr = a[2]; s->v[vi].pitch = (uint16_t)(a[3] << 7 | a[4]);
        s->v[vi].muffle = a[5]; s->v[vi].send = a[6];
        s->v[vi].pos = 0; s->v[vi].y = 0;
        break;
    case SFX_OP_UPDATE:
        if (vi >= SFX_VOICES) { s->st[SFXS_BAD]++; break; }
        s->v[vi].vl = a[0]; s->v[vi].vr = a[1]; s->v[vi].pitch = (uint16_t)(a[2] << 7 | a[3]);
        s->v[vi].muffle = a[4]; s->v[vi].send = a[5];
        break;
    case SFX_OP_STOP:
        if (vi >= SFX_VOICES) { s->st[SFXS_BAD]++; break; }
        s->v[vi].on = 0; s->v[vi].look = 0;
        break;
    case SFX_OP_ROOM:
        s->room = a[0]; s->mix = a[1];
        break;
    case SFX_OP_ALLOFF:
        for (int i = 0; i < SFX_VOICES; i++) { s->v[i].on = 0; s->v[i].look = 0; }
        break;
    case SFX_OP_MUSIC:
        s->m_vol = a[0]; s->m_loop = a[1] & 1; s->m_on = 0; s->m_start = 1;
        break;
    case SFX_OP_MUSOFF:
        s->m_on = 0; s->m_start = 0;
        break;
    case SFX_OP_MUSVOL:
        s->m_vol = a[0];
        break;
    }
}

void sfx_byte(sfx_t *s, uint8_t b)
{
    if (b & 0x80) {
        int n = nargs(b);
        if (s->need) { s->st[SFXS_BAD]++; s->need = 0; }
        if (n < 0) { s->st[SFXS_BAD]++; return; }
        s->op = b; s->got = 0;
        if (n == 0) run(s); else s->need = (uint8_t)n;
        return;
    }
    if (!s->need) { s->st[SFXS_BAD]++; return; }
    s->args[s->got++] = b;
    if (s->got == s->need) { s->need = 0; run(s); }
}

uint16_t sfx_status(const sfx_t *s, int k)
{
    if (k == SFXS_ACTIVE) {
        uint16_t m = 0;
        for (int i = 0; i < SFX_VOICES; i++) if (s->v[i].on || s->v[i].look) m |= (uint16_t)(1 << i);
        if (s->m_on || s->m_start) m |= 0x100;
        return m;
    }
    if (k == SFXS_COUNT) return s->count;
    return k < SFXS_N ? s->st[k] : 0xA55A;
}

static uint16_t rd(const uint16_t *bank, uint32_t nwords, uint32_t w) { return w < nwords ? bank[w] : 0; }

static const int16_t ima_step[89] = {7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60,
    66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658,
    724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428,
    4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623,
    27086, 29794, 32767};
static const int8_t ima_idx[8] = {-1, -1, -1, -1, 2, 4, 6, 8};

/* the music's sample for this output sample (doomsfx.h) */
static int32_t music(sfx_t *s, const uint16_t *bank, uint32_t nwords)
{
    if (s->m_start) {                                       /* PLAY: the header, read at this tick */
        s->m_start = 0;
        if (rd(bank, nwords, SFX_MUSIC_WORD) == SFX_MUSIC_MAGIC) {
            s->m_len = (uint32_t)rd(bank, nwords, SFX_MUSIC_WORD + 2) << 16 | rd(bank, nwords, SFX_MUSIC_WORD + 3);
            s->m_on = s->m_len > 0;
        }
        s->m_pos = 0; s->m_pred = 0; s->m_idx = 0; s->m_prev = 0; s->m_phase = 0;
    }
    if (!s->m_on) return 0;
    if (s->m_phase) { s->m_phase = 0; return s->m_pred; }     /* the odd output sample: the sample itself */
    s->m_phase = 1;
    uint16_t wd = rd(bank, nwords, SFX_MUSIC_WORD + 4 + (s->m_pos >> 2));
    int nib = (wd >> (12 - 4 * (s->m_pos & 3))) & 15;
    int32_t st = ima_step[s->m_idx], d = st >> 3;
    if (nib & 4) d += st;
    if (nib & 2) d += st >> 1;
    if (nib & 1) d += st >> 2;
    int32_t prev = s->m_pred;
    s->m_pred = nib & 8 ? s->m_pred - d : s->m_pred + d;
    if (s->m_pred > 32767) s->m_pred = 32767;
    if (s->m_pred < -32768) s->m_pred = -32768;
    s->m_idx = (int16_t)(s->m_idx + ima_idx[nib & 7]);
    if (s->m_idx < 0) s->m_idx = 0;
    if (s->m_idx > 88) s->m_idx = 88;
    s->m_pos++;
    if (s->m_pos >= s->m_len) {
        if (s->m_loop) { s->m_pos = 0; s->m_pred = 0; s->m_idx = 0; }
        else s->m_on = 0;
    }
    return (prev + s->m_pred) >> 1;                         /* the even one: halfway from the last sample */
}

void sfx_tick(sfx_t *s, const uint16_t *bank, uint32_t nwords, int16_t *l, int16_t *r)
{
    int32_t accl = 0, accr = 0, send = 0;
    s->st[SFXS_TICKS]++;
    for (int i = 0; i < SFX_VOICES; i++) {
        sfx_voice_t *v = &s->v[i];
        if (v->look) {                                     /* the bank's entry, read at this tick */
            v->look = 0;
            uint16_t magic = rd(bank, nwords, 0);
            s->count = rd(bank, nwords, 1);
            if (magic == SFX_BANK_MAGIC && v->id < s->count) {
                uint32_t e = 2 + 4u * v->id;
                v->start = (uint32_t)rd(bank, nwords, e) << 16 | rd(bank, nwords, e + 1);
                v->len = (uint32_t)rd(bank, nwords, e + 2) << 16 | rd(bank, nwords, e + 3);
                v->on = v->len > 0;
            }
        }
        if (!v->on) continue;
        uint32_t idx = v->pos >> 16, fr = (v->pos >> 8) & 0xFF;
        int32_t s0 = (int16_t)rd(bank, nwords, v->start + idx);
        int32_t s1 = idx + 1 < v->len ? (int16_t)rd(bank, nwords, v->start + idx + 1) : 0;
        int32_t x = s0 + (((s1 - s0) * (int32_t)fr) >> 8);
        int32_t a = 256 - 2 * v->muffle;
        v->y = v->y + (((x - v->y) * a) >> 8);
        accl += (v->y * v->vl) >> 7;
        accr += (v->y * v->vr) >> 7;
        send += (v->y * v->send) >> 7;
        v->pos += (uint32_t)v->pitch << 4;
        if ((v->pos >> 16) >= v->len) v->on = 0;
    }
    {
        int32_t m = music(s, bank, nwords);
        m = (m * s->m_vol) >> 7;
        accl += m; accr += m;
    }
    uint32_t d = 2048u + 56u * s->room, d2 = (d * 3u) >> 2;
    int32_t tl = s->line[(s->w - d) & (SFX_LINE - 1)];
    int32_t tr = s->line[(s->w - d2) & (SFX_LINE - 1)];
    int32_t fb = ((tl + tr) * 45) >> 7;                     /* x 0.7 of their mean */
    s->line[s->w] = (int16_t)clamp16((send >> 2) + fb);
    s->w = (uint16_t)((s->w + 1) & (SFX_LINE - 1));
    *l = (int16_t)clamp16(accl + ((tl * s->mix) >> 7));
    *r = (int16_t)clamp16(accr + ((tr * s->mix) >> 7));
}
