#!/usr/bin/env python3
"""make_romfs.py <game.32x> <the disc's files> <out folder> [--groups "A.WAD,B.WAD;C.WAD;..."] [--limit MB]

CARTX=1 (build.sh, 22 Dec 2026): the Mega EverDrive X7's ROMs.  The X series has no MCU that reads files for the game
(SDCard-DeepStorage xseries/), so each ROM is the game's 4 MB (<game.32x>) followed, from cart 0x400000 (bank 8), by
a file table and the files the game would read from the SD card: DIR.BIN (the menu's listing of this ROM's games, as
tools/make_sd_dir.py writes it) and the group's WADs.  src-md/sd_fs.c (CARTX) reads them.

The table at 0x400000: b'RFS1', the count (32 bits, big-endian), per file 24 bytes of name (0-padded), its cart
offset, its size (32 bits each).  Files start on 16-byte boundaries.

A ROM is at most --limit MB (default 14: banks 0-27; 28-31 are the EverDrive's own).  One ROM per group; the name
of a group's ROM is its first WAD's (DOOM_ULTIMATE.32X, ...).
"""
import argparse, os, struct, sys

RENAME = {'DOOM.WAD': 'DOOM_ULTIMATE.WAD'}
BASE = 0x400000
DEFAULT_GROUPS = ('DOOM_ULTIMATE.WAD,RESURRECTION.WAD;DOOM_II.WAD;TNT_EVILUTION.WAD;DOOM2_TWID.WAD;'
                  'DEMONFEAR.WAD;REVOLUTION.WAD;SCYTHE.WAD')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('game'); ap.add_argument('disc'); ap.add_argument('out')
    ap.add_argument('--groups', default=DEFAULT_GROUPS)
    ap.add_argument('--limit', type=float, default=14.0)
    a = ap.parse_args()
    game = open(a.game, 'rb').read()
    # the table on the first 512 KB bank after the game (the game reaches past 4 MB with the SSF mapper); sd_fs.c
    # looks for it on banks 8-27
    base = max(BASE, (len(game) + 0x7FFFF) & ~0x7FFFF)
    game += b'\xff' * (base - len(game))
    files = {}
    for n in os.listdir(a.disc):
        p = os.path.join(a.disc, n)
        if os.path.isfile(p):
            files[RENAME.get(n.upper(), n.upper())] = p
    os.makedirs(a.out, exist_ok=True)
    limit = int(a.limit * 1048576)
    for group in a.groups.split(';'):
        wads = [w.strip().upper() for w in group.split(',') if w.strip()]
        missing = [w for w in wads if w not in files]
        if missing:
            sys.exit('make_romfs: not in %s: %s' % (a.disc, ', '.join(missing)))
        listing = bytearray()
        for w in wads:
            listing += w.encode('ascii') + b'\0' + struct.pack('>I', os.path.getsize(files[w])) + b'\0'
        entries = [('DIR.BIN', bytes(listing))] + [(w, open(files[w], 'rb').read()) for w in wads]
        entries.append(('X7MUMAP.BIN', b''))     # filled below, once the WADs' places are known (8 bytes an entry)
        # X7MUSIC.BIN: the IWAD's music block (tools/add_sounds.py), where it is in the game - no copy, only its place
        mu = next((i for i in range(0, min(len(game), 0x300000), 16) if game[i:i + 4] == b'X7MU'), None)
        nent = len(entries) + (1 if mu is not None else 0)
        table = bytearray(b'RFS1' + struct.pack('>I', nent))
        if mu is not None:
            cnt = struct.unpack('>I', game[mu + 4:mu + 8])[0]
            last = max(struct.unpack('>I', game[mu + 8 + 24 * k + 20:mu + 8 + 24 * k + 24])[0] +
                       struct.unpack('>I', game[mu + 8 + 24 * k:mu + 8 + 24 * k + 4])[0] for k in range(cnt))
            if (mu >> 20) != ((mu + last - 1) >> 20):
                sys.exit('make_romfs: the music block 0x%X-0x%X crosses a 1 MB line (the 68000 reads it through one)'
                         % (mu, mu + last))
            table += b'X7MUSIC.BIN'.ljust(24, b'\0') + struct.pack('>II', mu, last)
        pos = base + 8 + 32 * nent
        pos = (pos + 15) & ~15
        body = bytearray()
        # X7MUMAP.BIN: per music lump (D_) of the group's WADs, its cart offset in the WAD's copy and that of the same
        # music in the IWAD's X7MUSIC block (src-md/sd_fs.c rfs_music); same length and bytes
        mumap = bytearray()
        if mu is not None:
            cnt = struct.unpack('>I', game[mu + 4:mu + 8])[0]
            blobs = []
            for k in range(cnt):
                ln, = struct.unpack('>I', game[mu + 8 + 24 * k:mu + 12 + 24 * k])
                off, = struct.unpack('>I', game[mu + 28 + 24 * k:mu + 32 + 24 * k])
                blobs.append((game[mu + off:mu + off + ln], mu + off))
            p0 = pos
            for name, data in entries[:-1]:
                if name.endswith('.WAD'):
                    n, o = struct.unpack('<II', data[4:12])
                    for i in range(n):
                        lp, ls, ln8 = struct.unpack('<II8s', data[o + 16 * i:o + 16 * i + 16])
                        if ln8.startswith(b'D_') and ls:
                            hit = next((at for b, at in blobs if b == data[lp:lp + ls]), None)
                            if hit is not None:
                                mumap += struct.pack('>II', p0 + lp, hit)
                p0 += len(data) + ((-len(data)) & 15)
            if len(mumap) // 8 > 64:
                sys.exit('make_romfs: %d music lumps, more than sd_fs.c keeps (64)' % (len(mumap) // 8))
        entries[-1] = ('X7MUMAP.BIN', bytes(mumap))
        for name, data in entries:
            if len(name) >= 24:
                sys.exit('make_romfs: %s: the name is too long' % name)
            table += name.encode('ascii').ljust(24, b'\0') + struct.pack('>II', pos, len(data))
            pad = (-len(data)) & 15
            body += data + b'\0' * pad
            pos += len(data) + pad
        table += b'\0' * ((-len(table)) & 15)
        rom = bytearray(game) + table + body
        rom += b'\xff' * ((-len(rom)) % 0x80000)            # whole 512 KB banks
        if len(rom) > limit:
            sys.exit('make_romfs: %s: %.2f MB, more than %.1f MB' % ('+'.join(wads), len(rom) / 1048576, a.limit))
        out = os.path.join(a.out, wads[0].rsplit('.', 1)[0] + '.32X')
        open(out, 'wb').write(rom)
        print('    %-22s %5.2f MB: %s' % (os.path.basename(out), len(rom) / 1048576, ', '.join(wads)))


if __name__ == '__main__':
    main()
