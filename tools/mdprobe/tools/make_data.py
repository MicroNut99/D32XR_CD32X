#!/usr/bin/env python3
"""make_data.py <out EDSDDATA.BIN> - the file the SD card probe (edsd) reads: 2 MB of a known pattern, no game data.

Four blocks of 512 KB; block b, word i (0..262143), big-endian:
    (i & 0xFFFF) ^ ((i >> 16) << 12) ^ seed,   seed = 0xD5A0 ^ ((b * 0x1F3D) & 0xFFFF)
(edpack's bank pattern with its own seeds), so the probe can tell where each block landed in the PSRAM.
"""
import struct
import sys


def block(b):
    seed = 0xD5A0 ^ ((b * 0x1F3D) & 0xFFFF)
    out = bytearray()
    for q in range(4):
        s = seed ^ (q << 12)
        out += struct.pack('>65536H', *[(i ^ s) & 0xFFFF for i in range(65536)])
    return bytes(out)


if __name__ == '__main__':
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    with open(sys.argv[1], 'wb') as f:
        for b in range(4):
            f.write(block(b))
