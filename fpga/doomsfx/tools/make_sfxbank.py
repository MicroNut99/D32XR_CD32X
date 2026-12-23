#!/usr/bin/env python3
"""make_sfxbank.py <SOUNDS.WAD> <SFXBANK.BIN> - the bank of DOOM CD32X's FPGA sound core (fpga/doomsfx/model/doomsfx.h).

Every lump between DS_START and DS_END decoded to signed 16-bit mono at 11,025 Hz: Fusion's IMA ADPCM WAVs (format
0x11) and its Creative 2-bit ADPCM VOCs (tools/make_pain.py's decoder: src-md/cd/adpcm.c). Entry k is the k-th lump
after DS_START (k = 0: DS_START itself, empty), the number the game already gives the Sega CD's driver (marssound.c,
S_sfx[].lump - start). Big-endian 16-bit words: 'SB', the count, 4 words an entry (first sample's word, length), the
samples. The file is the owner's game data: it goes to the SD card, never into a repository."""
import struct, sys

IMA_STEP = [7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97,
            107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724,
            796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026,
            4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500,
            20350, 22385, 24623, 27086, 29794, 32767]
IMA_IDX = [-1, -1, -1, -1, 2, 4, 6, 8]
VOC2 = [[(0, 0), (1, 1), (0, 0), (-1, 1)], [(1, -1), (3, 1), (-1, -1), (-3, 1)], [(2, -1), (6, 1), (-2, -1), (-6, 1)],
        [(4, -1), (12, 1), (-4, -1), (-12, 1)], [(8, -1), (24, 1), (-8, -1), (-24, 1)],
        [(16, -1), (48, 0), (-16, -1), (-48, 0)]]
RATE = 11025


def ima_wav(b):
    fmt, ch, rate = struct.unpack('<HHI', b[20:28])
    align = struct.unpack('<H', b[32:34])[0]
    assert fmt == 0x11 and ch == 1, (fmt, ch)
    p = 12
    data = None
    while p + 8 <= len(b):
        cid, n = b[p:p + 4], struct.unpack('<I', b[p + 4:p + 8])[0]
        if cid == b'data':
            data = b[p + 8:p + 8 + n]
            break
        p += 8 + n + (n & 1)
    out = []
    for o in range(0, len(data), align):
        blk = data[o:o + align]
        if len(blk) < 4:
            break
        pred = struct.unpack('<h', blk[:2])[0]
        idx = min(88, blk[2])
        out.append(pred)
        for byte in blk[4:]:
            for nib in (byte & 15, byte >> 4):
                st = IMA_STEP[idx]
                d = st >> 3
                if nib & 4: d += st
                if nib & 2: d += st >> 1
                if nib & 1: d += st >> 2
                pred = pred - d if nib & 8 else pred + d
                pred = max(-32768, min(32767, pred))
                idx = max(0, min(88, idx + IMA_IDX[nib & 7]))
                out.append(pred)
    return out, rate


def voc(b):
    p = struct.unpack('<H', b[20:22])[0]
    out, rate = [], RATE
    while p < len(b) and b[p] != 0:
        t = b[p]
        n = b[p + 1] | b[p + 2] << 8 | b[p + 3] << 16
        blk = b[p + 4:p + 4 + n]
        if t == 1:
            tc, pack, ref = blk[0], blk[1], blk[2]
            assert pack == 3, pack                 # 2-bit ADPCM
            rate = int(round(1e6 / (256 - tc)))
            v, lev = ref, 0
            out.append((v - 128) << 8)
            for byte in blk[3:]:
                for sh in (6, 4, 2, 0):
                    d, inc = VOC2[lev][(byte >> sh) & 3]
                    v = min(255, max(0, v + d)); lev += inc
                    out.append((v - 128) << 8)
        p += 4 + n
    return out, rate


def resample(x, rin):
    if rin == RATE or not x:
        return x
    n = int(len(x) * RATE / rin)
    out = []
    for i in range(n):
        t = i * rin / RATE
        k = int(t); f = t - k
        a = x[k]; b = x[k + 1] if k + 1 < len(x) else 0
        # (22,050 -> 11,025: the mean of the pair, a little low-pass before dropping every other sample)
        if rin == 2 * RATE:
            out.append((a + b) // 2)
        else:
            out.append(int(round(a + (b - a) * f)))
    return out


def pack_sounds(path):
    """--pack (22 Dec 2026, the owner: the sound packs, a choice in the Audio options): a sound mod's sounds by their
    PC names - a WAD's DSxxx lumps (DMX format) or a folder of DSxxx[.ogg/.wav/.flac/no extension] files - {xxx: bytes}"""
    import os
    out = {}
    if os.path.isdir(path):
        for f in sorted(os.listdir(path)):
            st = os.path.splitext(f)[0].upper()
            if st.startswith('DS'):
                out[st[2:]] = open(os.path.join(path, f), 'rb').read()
        return out
    d = open(path, 'rb').read()
    n, o = struct.unpack('<II', d[4:12])
    for i in range(n):
        p, sz = struct.unpack('<II', d[o + 16 * i:o + 16 * i + 8])
        nm = d[o + 16 * i + 8:o + 16 * i + 16].split(b'\0')[0].decode('latin1').upper()
        if nm.startswith('DS') and sz:
            out[nm[2:]] = d[p:p + sz]
    return out


def decode_any(b):
    """a sound file of any kind -> signed 16-bit mono at RATE: DMX (Doom's own lumps) here, the rest through ffmpeg"""
    import subprocess, tempfile, os
    if b[:2] == b'\x03\x00' and len(b) > 8:
        rate, n = struct.unpack('<HI', b[2:8])
        x = [(v - 128) << 8 for v in b[8 + 16:8 + n - 16]] or [(v - 128) << 8 for v in b[8:8 + n]]
        return resample(x, rate)
    with tempfile.NamedTemporaryFile(delete=False) as t:
        t.write(b)
    try:
        r = subprocess.run(['ffmpeg', '-v', 'error', '-i', t.name, '-ac', '1', '-ar', str(RATE), '-f', 's16le', '-'],
                           stdout=subprocess.PIPE, check=True).stdout
    finally:
        os.unlink(t.name)
    return list(struct.unpack('<%dh' % (len(r) // 2), r))


def main():
    args = sys.argv[1:]
    pack = None
    if '--pack' in args:
        k = args.index('--pack'); pack = pack_sounds(args[k + 1]); del args[k:k + 2]
    src, dst = args[0], args[1]
    d = open(src, 'rb').read()
    n, o = struct.unpack('<II', d[4:12])
    names = [(d[o + 16 * i + 8:o + 16 * i + 16].rstrip(b'\0').decode(), *struct.unpack('<II', d[o + 16 * i:o + 16 * i + 8]))
             for i in range(n)]
    i0 = next(i for i, x in enumerate(names) if x[0] == 'DS_START')
    i1 = next((i for i, x in enumerate(names) if x[0] == 'DS_END'), len(names))
    sounds = []
    default = {}
    taken = 0
    for nm, p, s in names[i0:i1]:
        b = d[p:p + s]
        if s == 0 or nm == 'DS_START':
            x = []
        elif b[:4] == b'RIFF':
            x, r = ima_wav(b); x = resample(x, r)
        elif b[:19] == b'Creative Voice File':
            x, r = voc(b); x = resample(x, r)
        else:
            sys.exit('make_sfxbank: %s: not a WAV or a VOC' % nm)
        default[nm] = x
        if pack and nm != 'DS_START' and nm.upper() in pack:
            try:
                x = decode_any(pack[nm.upper()]); taken += 1
                # its silent end cut (re-recorded sounds carry long quiet tails)
                k = len(x)
                while k > 0 and abs(x[k - 1]) < 200:
                    k -= 1
                x = x[:k]
            except Exception as e:
                print('make_sfxbank: %s from the pack failed (%s): the default' % (nm, e))
        sounds.append((nm, x))
    # a name that comes twice (Fusion's VILATK): the game looks it up from the end, so the first is never played - empty
    last = {nm: i for i, (nm, _) in enumerate(sounds)}
    sounds = [(nm, x if last[nm] == i else []) for i, (nm, x) in enumerate(sounds)]
    if pack is not None:
        # over 2 MB: the pack's sound that costs the most over the game's own goes back to the game's own, one at a
        # time (a long death or explosion kept whole rather than every sound cut short)
        limit = (0x200000 - 2 * (2 + 4 * len(sounds)) - 4096) // 2
        cur = dict(sounds)
        back = []
        while sum(len(x) for x in cur.values()) > limit:
            nm = max((n for n in cur if n.upper() in pack and n not in back), key=lambda n: len(cur[n]) - len(default[n]))
            cur[nm] = default[nm]; back.append(nm)
        sounds = [(nm, cur[nm] if last[nm] == i else []) for i, (nm, _) in enumerate(sounds)]
        taken -= len(back)
        print('make_sfxbank: %d of the pack\'s sounds back to the game\'s own to fit 2 MB: %s' % (len(back), ' '.join(back)))
    count = len(sounds)
    first = 2 + 4 * count
    hdr = [0x5342, count]
    body = []
    for nm, x in sounds:
        w = first + len(body)
        hdr += [w >> 16, w & 0xFFFF, len(x) >> 16, len(x) & 0xFFFF]
        body += [v & 0xFFFF for v in x]
    words = hdr + body
    words += [0] * (-len(words) % 2048)          # (4 KB units: the MCU's bulk copy takes whole units)
    if 2 * len(words) > 0x200000:
        sys.exit('make_sfxbank: %d bytes, over the 2 MB the bank has (cart 0x800000-0x9FFFFF, the music at 0xA00000)'
                 % (2 * len(words)))
    if pack is not None:
        print('make_sfxbank: %d of %d sounds from the pack, the rest the default' % (taken, count - 1))
    open(dst, 'wb').write(struct.pack('>%dH' % len(words), *words))
    print('make_sfxbank: %d sounds, %d samples (%.1f s), %d bytes' % (count - 1, len(body), len(body) / RATE, 2 * len(words)))


if __name__ == '__main__':
    main()
