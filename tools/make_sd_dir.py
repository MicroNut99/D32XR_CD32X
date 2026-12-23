#!/usr/bin/env python3
"""make_sd_dir.py <the disc's files> <out folder> - CARTSD=1 (build.sh): the SD card's DOOM32X_SDFX/ folder.

Copies the disc's WADs (the files of its root, no folders) into <out folder> and writes DIR.BIN there: the
listing the game's WAD menu reads (src-md/sd_fs.c sd_dir), in the Sega CD's ReadDir form - per file its name,
a 0 byte, its size (4 bytes, big-endian), its flags (1 byte: 0, a file).

SOUNDS.WAD is copied too (Fusion's sound effects, for the Sega CD's PCM chip when one is attached). Left out: the folders (VIDEO/: the FMV intro streams through the Sega CD; the SIGIL
music folders: Fusion's streamed PCM, played by the Sega CD).
"""
import os, shutil, struct, sys

LEAVE_OUT = {'DIR.BIN'}
# the card's names (the menu shows a file's name): Fusion's DOOM.WAD is the whole Ultimate DOOM, E1-E4 (the owner,
# 22 Dec 2026: "lets name it DOOM Ultimate, so that it stays at the top of the menu")
RENAME = {'DOOM.WAD': 'DOOM_ULTIMATE.WAD'}
# the menu's order (DIR.BIN's): these first, the rest by name
FIRST = ['DOOM_ULTIMATE.WAD', 'DOOM_II.WAD']

def main():
    src, out = sys.argv[1], sys.argv[2]
    os.makedirs(out, exist_ok=True)
    names = sorted((n for n in os.listdir(src)
                    if os.path.isfile(os.path.join(src, n)) and n.upper() not in LEAVE_OUT),
                   key=lambda n: (FIRST.index(RENAME.get(n.upper(), n.upper())) if RENAME.get(n.upper(), n.upper()) in FIRST
                                  else len(FIRST), RENAME.get(n.upper(), n.upper())))
    listing = bytearray()
    total = 0
    for n in names:
        up = RENAME.get(n.upper(), n.upper())
        size = os.path.getsize(os.path.join(src, n))
        if len(up) >= 20:
            sys.exit('make_sd_dir: %s: the name is too long for the game (sd_fs.c SD_NAMELEN)' % n)
        shutil.copyfile(os.path.join(src, n), os.path.join(out, up))
        listing += up.encode('ascii') + b'\0' + struct.pack('>I', size) + b'\0'
        total += size
        print('    %-24s %10d' % (up, size))
    # sd_fs.c keeps the names of the files it has opened (SD_MAXFILES 12: DIR.BIN, SOUNDS.WAD, PLUTONIA.WAD for the
    # cart block, the games played since power-on), not the whole listing: the menu's own limit is 128 entries
    if len(names) > 24:
        sys.exit('make_sd_dir: %d files: more than the menu shows on one screen' % len(names))
    open(os.path.join(out, 'DIR.BIN'), 'wb').write(listing)
    print('    %d files, %.1f MB, DIR.BIN %d bytes' % (len(names), total / 1048576, len(listing)))

if __name__ == '__main__':
    main()
