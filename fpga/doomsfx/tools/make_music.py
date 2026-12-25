#!/usr/bin/env python3
"""make_music.py <the disc's .cue | a folder of TrackNN.wav> <out folder> - the music of fpga/doomsfx: each CD audio track of the disc as
MUSnn.BIN (nn: the track's number on the disc, as the game asks for it) for the SD card's DOOM32X_SDFX folder.

Kit 5 (V16): STEREO, the whole track - the core plays the file as a stream, so there is no 4 MB limit any more.
Kit 6 (V18): 44,100 Hz, the disc's own rate - every sample of the track, nothing filtered away (word 1 bit 1).
--22k: 22,050 Hz as V17's files (a 95-tap windowed-sinc low-pass at 10 kHz, then every other sample).  IMA ADPCM (tools/ima_enc.c, compiled
here with cc: the model's decoder inside the encoder), a decoder a side.  The header of model/doomsfx.h: 'MU', word 1
= 1 (stereo), the count of frames; then a byte a frame - the left sample's nibble high, the right one's low.  Padded
to 4 KB.  A track whose two sides are the same is written mono ('MU', 0: two samples a byte), as kit 3's files.
These files need the kit 5 core (mega-pro.rbf): DOOM32X_SDFX up to V15 and its kit 3 core cannot play them.
The tracks are the owner's: the files go to the SD card, never into a repository."""
import os, re, struct, subprocess, sys, tempfile, wave
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))


def tracks(cue):
    c = open(cue).read()
    binf = os.path.join(os.path.dirname(cue), re.search(r'FILE "([^"]+)"', c).group(1))
    t = [(int(n), kind, int(m) * 4500 + int(s) * 75 + int(f))
         for n, kind, m, s, f in re.findall(r'TRACK (\d+) (\S+).*?INDEX 01 (\d+):(\d+):(\d+)', c, re.S)]
    total = os.path.getsize(binf) // 2352
    return binf, [(n, k, st, (t[i + 1][2] if i + 1 < len(t) else total)) for i, (n, k, st) in enumerate(t)]


def main():
    half = '--22k' in sys.argv
    args = [a for a in sys.argv[1:] if a != '--22k']
    cue, out = args[0], args[1]
    os.makedirs(out, exist_ok=True)
    enc = os.path.join(tempfile.gettempdir(), 'doomsfx_ima_enc')
    subprocess.check_call(['cc', '-O2', '-o', enc, os.path.join(HERE, 'ima_enc.c')])
    n = np.arange(-47, 48)
    h = np.sinc(2 * 10000 / 44100 * n) * np.hamming(95)
    h /= h.sum()
    srcs = []                                   # (the track's number, a function that gives its samples: n x 2)
    if os.path.isdir(cue):                      # a folder of TrackNN.wav (44,100 Hz, 16-bit, stereo), as a disc is built from
        for fn in sorted(os.listdir(cue)):
            m = re.match(r'Track(\d+)\.wav$', fn, re.I)
            if not m:
                continue
            def rd(path=os.path.join(cue, fn)):
                w = wave.open(path, 'rb')
                if (w.getnchannels(), w.getframerate(), w.getsampwidth()) != (2, 44100, 2):
                    sys.exit('make_music: %s is not 44,100 Hz 16-bit stereo' % path)
                d = np.frombuffer(w.readframes(w.getnframes()), '<i2').astype(np.float64).reshape(-1, 2)
                w.close()
                return d
            srcs.append((int(m.group(1)), rd))
    else:
        binf, tl = tracks(cue)
        for num, kind, st, en in tl:
            if kind != 'AUDIO':
                continue
            def rd(st=st, en=en):
                with open(binf, 'rb') as f:
                    f.seek(st * 2352)
                    return np.frombuffer(f.read((en - st) * 2352), '<i2').astype(np.float64).reshape(-1, 2)
            srcs.append((num, rd))
    made = 0
    if True:
        for num, rd in srcs:
            raw = rd()
            sides = [raw[:, 0], raw[:, 1]]
            if np.array_equal(sides[0], sides[1]):
                sides = sides[:1]
            nibs = []
            for x in sides:
                y = np.convolve(x, h, mode='same')[::2] if half else x
                y = np.clip(np.round(y), -32768, 32767).astype('<i2')
                b = np.frombuffer(subprocess.run([enc], input=y.tobytes(), stdout=subprocess.PIPE, check=True).stdout, np.uint8)
                nibs.append(np.stack([b >> 4, b & 15], axis=1).reshape(-1)[:len(y)])
            if len(sides) == 2:
                body = ((nibs[0] << 4) | nibs[1]).astype(np.uint8).tobytes()
            else:
                m = np.concatenate([nibs[0], np.zeros(len(nibs[0]) & 1, np.uint8)])
                body = ((m[0::2] << 4) | m[1::2]).astype(np.uint8).tobytes()
            data = struct.pack('>HHI', 0x4D55, (1 if len(sides) == 2 else 0) | (0 if half else 2), len(y)) + body
            data += bytes(-len(data) % 4096)
            open(os.path.join(out, 'MUS%02d.BIN' % num), 'wb').write(data)
            made += 1
            print('MUS%02d.BIN: %.1f s, %d bytes, %s, %s Hz' % (num, len(y) / (22050 if half else 44100), len(data), 'stereo' if len(sides) == 2 else 'mono', '22,050' if half else '44,100'))
    print('make_music: %d tracks' % made)


if __name__ == '__main__':
    main()
