#!/usr/bin/env python3
"""make_sd_dir.py <the disc's files> <out folder> - CARTSD=1 (build.sh): the SD card's DOOM32XSD/ folder.

Copies the disc's WADs (the files of its root, no folders) into <out folder> and writes DIR.BIN there: the
listing the game's WAD menu reads (src-md/sd_fs.c sd_dir), in the Sega CD's ReadDir form - per file its name,
a 0 byte, its size (4 bytes, big-endian), its flags (1 byte: 0, a file).

Left out: SOUNDS.WAD (Fusion's sound effects in the Sega CD's own format; with no Sega CD the game plays the
IWAD's through the 32X's PWM) and the folders (VIDEO/: the FMV intro streams through the Sega CD; the SIGIL
music folders: Fusion's streamed PCM, played by the Sega CD).
"""
import os, shutil, struct, sys

LEAVE_OUT = {'SOUNDS.WAD', 'DIR.BIN'}

def main():
    src, out = sys.argv[1], sys.argv[2]
    os.makedirs(out, exist_ok=True)
    names = sorted(n for n in os.listdir(src)
                   if os.path.isfile(os.path.join(src, n)) and n.upper() not in LEAVE_OUT)
    listing = bytearray()
    total = 0
    for n in names:
        up = n.upper()
        size = os.path.getsize(os.path.join(src, n))
        if len(up) >= 20:
            sys.exit('make_sd_dir: %s: the name is too long for the game (sd_fs.c SD_NAMELEN)' % n)
        shutil.copyfile(os.path.join(src, n), os.path.join(out, up))
        listing += up.encode('ascii') + b'\0' + struct.pack('>I', size) + b'\0'
        total += size
        print('    %-24s %10d' % (up, size))
    if len(names) > 11:
        sys.exit('make_sd_dir: %d files: sd_fs.c keeps 12 at most (DIR.BIN is one)' % len(names))
    open(os.path.join(out, 'DIR.BIN'), 'wb').write(listing)
    print('    %d files, %.1f MB, DIR.BIN %d bytes' % (len(names), total / 1048576, len(listing)))

if __name__ == '__main__':
    main()
