#!/usr/bin/env python3
"""make_music.py <the disc's .cue> <out folder> - the music of fpga/doomsfx (kit 3): each CD audio track of the disc as
MUSnn.BIN (nn: the track's number on the disc, as the game asks for it) for the SD card's DOOM32X_SDFX folder.

Mono (the mean of the two sides), 22,050 Hz (a 95-tap windowed-sinc low-pass at 10 kHz, then every other sample), IMA
ADPCM (tools/ima_enc.c, compiled here with cc: the model's decoder inside the encoder); the header of
model/doomsfx.h (SFX_MUSIC_MAGIC). Padded to 4 KB (the MCU's bulk copy). A track over 4 MB stops the build (the room
beside the sound bank). The tracks are the owner's: the files go to the SD card, never into a repository."""
import os, re, struct, subprocess, sys, tempfile
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
MAX = 4 * 1024 * 1024


def tracks(cue):
    c = open(cue).read()
    binf = os.path.join(os.path.dirname(cue), re.search(r'FILE "([^"]+)"', c).group(1))
    t = [(int(n), kind, int(m) * 4500 + int(s) * 75 + int(f))
         for n, kind, m, s, f in re.findall(r'TRACK (\d+) (\S+).*?INDEX 01 (\d+):(\d+):(\d+)', c, re.S)]
    total = os.path.getsize(binf) // 2352
    return binf, [(n, k, st, (t[i + 1][2] if i + 1 < len(t) else total)) for i, (n, k, st) in enumerate(t)]


def main():
    cue, out = sys.argv[1], sys.argv[2]
    os.makedirs(out, exist_ok=True)
    enc = os.path.join(tempfile.gettempdir(), 'doomsfx_ima_enc')
    subprocess.check_call(['cc', '-O2', '-o', enc, os.path.join(HERE, 'ima_enc.c')])
    n = np.arange(-47, 48)
    h = np.sinc(2 * 10000 / 44100 * n) * np.hamming(95)
    h /= h.sum()
    binf, tl = tracks(cue)
    made = 0
    with open(binf, 'rb') as f:
        for num, kind, st, en in tl:
            if kind != 'AUDIO':
                continue
            f.seek(st * 2352)
            raw = np.frombuffer(f.read((en - st) * 2352), '<i2').astype(np.float64).reshape(-1, 2)
            mono = raw.mean(axis=1)
            y = np.convolve(mono, h, mode='same')[::2]
            y = np.clip(np.round(y), -32768, 32767).astype('<i2')
            nib = subprocess.run([enc], input=y.tobytes(), stdout=subprocess.PIPE, check=True).stdout
            data = struct.pack('>HHI', 0x4D55, 0, len(y)) + nib
            data += bytes(-len(data) % 4096)
            if len(data) > MAX:
                sys.exit('make_music: track %d is %d bytes, over the 4 MB beside the sound bank' % (num, len(data)))
            open(os.path.join(out, 'MUS%02d.BIN' % num), 'wb').write(data)
            made += 1
            print('MUS%02d.BIN: %.1f s, %d bytes' % (num, len(y) / 22050, len(data)))
    print('make_music: %d tracks' % made)


if __name__ == '__main__':
    main()
