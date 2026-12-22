#!/usr/bin/env python3
"""make_x7sav.py <out> - DOOM32X.SAV, the X7 build's save file, empty (CARTX=1; src-md/sd_fs.c ram_savsec / x_savload).

The game never makes a file or touches the FAT: it only writes over this file's own 8 sectors, and only while they carry
its magic.  Two copies of 4 sectors: "D32XSAV1", the sector's place (0-3), the sum of its data, 500 bytes of data.
"""
import struct, sys
sec = lambda k: b'D32XSAV1' + struct.pack('>HH', k, 0) + bytes(500)
open(sys.argv[1], 'wb').write(b''.join(sec(k & 3) for k in range(8)))
