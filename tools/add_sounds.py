#!/usr/bin/env python3
"""add_sounds.py <iwad> <SOUNDS.WAD> <doom2.wad> <out iwad> [--rate HZ] - CARTX=1 (build.sh, 22 Dec 2026): the sound
effects into the IWAD, for the 32X to play.

The X7 has no Sega CD and no FPGA sound core, so the 32X plays the effects itself: D32XR's DMA sound (marssound.c,
ENABLE_DMA_SOUND) plays a lump straight from the cart when S_Init finds DS_START / DS_END in the IWAD (W_IsIWad).
Its mixer reads RIFF WAVs, PCM or IMA ADPCM (S_SetChannelData).  Fusion's SOUNDS.WAD is partly Creative VOC (2-bit
ADPCM, the Sega CD's own), so the sounds are made again from DOOM II's DMX lumps (DS + the name SOUNDS.WAD gives), as
IMA ADPCM WAVs (ffmpeg adpcm_ima_wav), at their own rate (at most --rate).

The ROM is bigger than 4 MB (ENABLE_SSF_MAPPER): from cart 3 MB on, D32XR reads through the SSF mapper's banks 6 / 7
(marsnew.c I_RemapPtr), and the mixer keeps a sound's address while it plays - so the sounds go FIRST in the IWAD's
data, below 3 MB, and the IWAD's own lumps after them.  Directory: big-endian filepos, size, 8-byte name; data on
16-byte boundaries (the SH2 reads longs).
"""
import argparse, os, struct, subprocess, sys, tempfile


def wad(path, e):
    d = open(path, 'rb').read()
    n, o = struct.unpack(e + 'II', d[4:12])
    return d, [(d[o + 16 * i + 8:o + 16 * i + 16].rstrip(b'\0').decode('latin1').upper(),) +
               struct.unpack(e + 'II', d[o + 16 * i:o + 16 * i + 8]) for i in range(n)]


def dmx_to_ima(dmx, maxrate, tmp):
    fmt, rate, n = struct.unpack('<HHI', dmx[:8])
    if fmt != 3:
        raise ValueError('not a DMX sound')
    pcm = dmx[8 + 16:8 + n - 16] if n > 32 else dmx[8:8 + n]       # DMX pads 16 bytes at each end
    raw = os.path.join(tmp, 's.raw'); out = os.path.join(tmp, 's.wav')
    open(raw, 'wb').write(pcm)
    subprocess.run(['ffmpeg', '-v', 'error', '-y', '-f', 'u8', '-ar', str(rate), '-ac', '1', '-i', raw,
                    '-ar', str(min(rate, maxrate)), '-c:a', 'adpcm_ima_wav', '-block_size', '256', out], check=True)
    w = open(out, 'rb').read()
    # only 'fmt ' and 'data': D32XR's mixer looks for 'data' in the first 0x40 bytes (marssound.c S_SetChannelData), and
    # ffmpeg writes a LIST chunk (its name) and a 'fact' chunk before it
    keep, i = b'', 12
    while i + 8 <= len(w):
        cid, cl = w[i:i + 4], struct.unpack('<I', w[i + 4:i + 8])[0]
        if cid in (b'fmt ', b'data'):
            keep += w[i:i + 8 + cl + (cl & 1)]
        i += 8 + cl + (cl & 1)
    return b'RIFF' + struct.pack('<I', 4 + len(keep)) + b'WAVE' + keep


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('iwad'); ap.add_argument('sounds'); ap.add_argument('doom2'); ap.add_argument('out')
    ap.add_argument('--rate', type=int, default=11025)
    ap.add_argument('--music', nargs='*', default=[], help='PWADs whose D_ lumps (FM music, VGM) go into X7MUSIC')
    a = ap.parse_args()
    d, L = wad(a.iwad, '>')
    if d[:4] != b'IWAD':
        sys.exit('add_sounds: %s is not an IWAD' % a.iwad)
    _, S = wad(a.sounds, '<')
    d2, D2 = wad(a.doom2, '<')
    d2l = {nm: (p, s) for nm, p, s in D2}
    snd = []
    with tempfile.TemporaryDirectory() as tmp:
        for nm, p, s in S:
            if nm in ('DS_START', 'DS_END'):
                continue
            if 'DS' + nm not in d2l:
                sys.exit('add_sounds: DS%s is not in %s' % (nm, a.doom2))
            pp, ss = d2l['DS' + nm]
            snd.append((nm, dmx_to_ima(d2[pp:pp + ss], a.rate, tmp)))
    # the directory right after the header (W_Init points at it in place: it must be in the first 3 MB, as D32XR's own
    # IWAD has it - tools/make_cart4.py), then the sounds, then the IWAD's data
    n, o = struct.unpack('>II', d[4:12])
    raw = [d[o + 16 * i + 8:o + 16 * i + 16].rstrip(b'\0') for i in range(n)]
    total = n + len(snd) + 2
    hdr = 12 + 16 * total
    data = bytearray(b'IWAD' + struct.pack('>II', total, 12) + bytes(16 * total))
    dirs = [(b'DS_START', 0, 0)]
    for nm, w in snd:
        data += b'\0' * ((-len(data)) & 15)
        dirs.append((nm.encode('ascii'), len(data), len(w)))
        data += w
    dirs.append((b'DS_END', 0, 0))
    data += b'\0' * ((-len(data)) & 15)
    sounds_end = len(data)
    # X7MUSIC: the games' FM music (their D_ lumps, each different one once), where the 68000 reads it (src-md/vgm.c
    # CARTX: through its 0x900000 window, one 1 MB of the cart at a time) - so from IWAD offset 0xD0000: with the
    # program (about 240 KB) before the IWAD the block starts at cart 0x100000-0x12FFFF and stays inside that 1 MB
    # (tools/make_romfs.py checks it).  'X7MU', the count, per blob its length, its first 16 bytes and its offset from
    # the block's start (32 bits each, big-endian; the 16 bytes as they are), then the blobs on 16-byte boundaries.
    blobs = []
    for pw in a.music:
        md, ML = wad(pw, '<')
        for nm, p, s in ML:
            if nm.startswith('D_') and s and md[p:p + s] not in blobs:
                blobs.append(md[p:p + s])
    if blobs:
        MUSIC_AT = 0xD0000
        if len(data) > MUSIC_AT:
            sys.exit('add_sounds: the sounds end at 0x%X, past the music block\'s place 0x%X' % (len(data), MUSIC_AT))
        data += b'\0' * (MUSIC_AT - len(data))
        head = bytearray(b'X7MU' + struct.pack('>I', len(blobs)))
        pos = (8 + 24 * len(blobs) + 15) & ~15
        body = bytearray()
        for b in blobs:
            head += struct.pack('>I', len(b)) + b[:16].ljust(16, b'\0') + struct.pack('>I', pos + len(body))
            body += b + b'\0' * ((-len(b)) & 15)
        head += b'\0' * ((-len(head)) & 15)
        block = bytes(head + body)
        dirs.append((b'X7MUSIC', len(data), len(block)))
        data += block
        data += b'\0' * ((-len(data)) & 15)
        print('add_sounds: X7MUSIC: %d pieces of FM music, %d bytes, at IWAD offset 0x%X' % (len(blobs), len(block), MUSIC_AT))
    used = [(p, s) for nm, p, s in L if s]
    first = min(p for p, s in used)
    last = max(p + s for p, s in used)
    delta = len(data) - first
    data += d[first:last]
    allx = [(raw[i], L[i][1] + delta if L[i][2] else 0, L[i][2]) for i in range(n)] + dirs
    for i, (nm, p, s) in enumerate(allx):
        data[12 + 16 * i:28 + 16 * i] = struct.pack('>II', p, s) + nm.ljust(8, b'\0')
    open(a.out, 'wb').write(data)
    print('add_sounds: %d sounds, %d bytes (IMA ADPCM, at most %d Hz), first in the IWAD (to 0x%X); IWAD %d -> %d bytes'
          % (len(snd), sounds_end - 12, a.rate, sounds_end, len(d), len(data)))


if __name__ == '__main__':
    main()
