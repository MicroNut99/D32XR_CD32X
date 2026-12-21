#!/usr/bin/env python3
"""make_audio_disc.py <the IDKFA disc's .cue> <out folder> [name] - CARTSD: the Sega CD's music disc (owner, 21 Dec 2026:
"create a CD folder like Diablo did for the SegaCD"). The game runs from the EverDrive's SD card; with a Sega CD attached
and this disc in its drive, the music is the disc's CD audio (src-md/crt0.s start_cd), as the 32X+CD build plays it.

<out folder> gets <name>.cue (default DOOM32XSD_CD), Track01.bin (a data track: 300 empty Mode 1 sectors, 4 s - a disc
must start with one) and Track02.wav ... TrackNN.wav: each AUDIO track of the given disc, its samples copied unchanged
(44,100 Hz, 16-bit, stereo), numbered as on that disc - the numbers the game asks for. The layout of DevilutionX
CD32X's DVFX 3 disc. Burn the .cue (an audio-and-data burner that takes WAVE tracks). Game data: the disc holds the
owner's music - never commit it."""
import os, re, struct, sys

cue, out = sys.argv[1], sys.argv[2]
name = sys.argv[3] if len(sys.argv) > 3 else 'DOOM32XSD_CD'
c = open(cue).read()
binf = os.path.join(os.path.dirname(os.path.abspath(cue)), re.search(r'FILE "([^"]+)"', c).group(1))
t = [(int(n), k, int(m) * 4500 + int(s) * 75 + int(f))
     for n, k, m, s, f in re.findall(r'TRACK (\d+) (\S+).*?INDEX 01 (\d+):(\d+):(\d+)', c, re.S)]
total = os.path.getsize(binf) // 2352
os.makedirs(out, exist_ok=True)
open(os.path.join(out, 'Track01.bin'), 'wb').write(bytes(2048 * 300))
lines = ['FILE "Track01.bin" BINARY', '  TRACK 01 MODE1/2048', '    INDEX 01 00:00:00']
nums = []
with open(binf, 'rb') as f:
    for i, (n, kind, st) in enumerate(t):
        if kind != 'AUDIO':
            continue
        en = t[i + 1][2] if i + 1 < len(t) else total
        size = (en - st) * 2352
        f.seek(st * 2352)
        hdr = b'RIFF' + struct.pack('<I', 36 + size) + b'WAVEfmt ' + struct.pack('<IHHIIHH', 16, 1, 2, 44100, 176400, 4, 16) \
            + b'data' + struct.pack('<I', size)
        with open(os.path.join(out, 'Track%02d.wav' % n), 'wb') as w:
            w.write(hdr)
            left = size
            while left:
                b = f.read(min(left, 1 << 22))
                if not b:
                    sys.exit('the .bin ends early at track %d' % n)
                w.write(b)
                left -= len(b)
        lines += ['FILE "Track%02d.wav" WAVE' % n, '  TRACK %02d AUDIO' % n, '    PREGAP 00:02:00', '    INDEX 01 00:00:00']
        nums.append(n)
        print('Track%02d.wav: %.1f s' % (n, size / 176400))
if nums != list(range(2, 2 + len(nums))):
    sys.exit('the audio tracks are not 2, 3, ... with no gap: %s' % nums)
open(os.path.join(out, name + '.cue'), 'w', newline='\r\n').write('\n'.join(lines) + '\n')
print('%s: Track01 (data) + %d audio tracks (Track02-Track%02d)' % (os.path.join(out, name + '.cue'), len(nums), nums[-1]))
