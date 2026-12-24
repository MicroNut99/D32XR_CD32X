#!/usr/bin/env python3
"""mister_sums.py <game.32x> [--tail-ff N] - MISTER=1 (build.sh): the sums d32xr/mister_diag.h checks the cartridge with,
written into its mt_table, and the header's checksum made right again.  --tail-ff N: a test ROM whose last N bytes were
never loaded (0xFF), the sums of the whole one kept."""
import struct, sys
p = sys.argv[1]; d = bytearray(open(p, 'rb').read())
assert len(d) == 0x400000, 'the ROM is not 4 MB'
t = d.find(b'MXTBDIAG'); assert t >= 0 and d.find(b'MXTBDIAG', t + 1) < 0 and t % 4 == 0, 'mt_table'
T = 8 + 4 + 16 + 128 + 128
for m in range(0x8000, 0x40000, 4):                     # the IWAD's directory: TEXTURE1
    if d[m:m + 4] == b'IWAD':
        n, o = struct.unpack('>II', d[m + 4:m + 12])
        if 1000 < n < 10000 and m + o + 16 * n < len(d): break
else: sys.exit('no IWAD')
for k in range(n):
    a, s, nm = struct.unpack('>II8s', d[m + o + 16 * k:m + o + 16 * k + 16])
    if bytes([nm[0] & 127]) + nm[1:] == b'TEXTURE1': tex = (m + a) & ~3; break
else: sys.exit('no TEXTURE1')
skip = set(range(t, t + T, 4)) | {0x18C}
def tot(off, ln):
    v = struct.unpack('>%dI' % (ln // 4), d[off:off + ln])
    return (sum(v) - sum(struct.unpack('>I', d[x:x + 4])[0] for x in skip if off <= x < off + ln)) & 0xFFFFFFFF
sums = [tot(i << 17, 1 << 17) for i in range(32)]; fine = [tot(0x3E0000 + (i << 12), 1 << 12) for i in range(32)]
d[t + 8:t + T] = struct.pack('>I', tex) + d[tex:tex + 16] + struct.pack('>32I', *sums) + struct.pack('>32I', *fine)
d[0x18E:0x190] = struct.pack('>H', sum(struct.unpack('>%dH' % ((len(d) - 0x200) // 2), d[0x200:])) & 0xFFFF)
if '--tail-ff' in sys.argv:
    n = int(sys.argv[sys.argv.index('--tail-ff') + 1]); d[-n:] = b'\xff' * n
open(p, 'wb').write(d)
print('    mister_sums: the table at 0x%06X, TEXTURE1 at 0x%06X' % (t, tex))
