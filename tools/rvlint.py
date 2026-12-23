#!/usr/bin/env python3
"""rvlint.py <m68k.elf> - CARTSD=1 (CARTX 22 Dec 2026, the PRO from V12): no code that runs with RV = 1 may read the cart (0x880000-0x9FFFFF): on
the console that read never ends (the X7's SD probe, runs 5D01-5D03, and the first X7 DOOM: black screens).

Looks in the LINKED 68000 program at every function of src-md/x7_sd.h and sd_fs.c that runs with RV = 1 (all in work RAM) for an
address in the cart: a string or table gcc put in .rodata, a library call.  Any one stops the build."""
import re, shutil, subprocess, sys
P = next(p for p in ('/opt/d32xr-dk/opt/toolchains/sega/m68k-elf/bin/m68k-elf-', 'm68k-elf-') if shutil.which(p + 'nm'))
elf = sys.argv[1]
RV1 = re.compile(r'^(x_cs|x_spi|x_cmd|x_wsec|fb_byte|st_\w+|g_(cmd|idle|close|words|bytes|write|bank|cclear|cached|put)|put16|put32|ed_\w+|ram_(probe|finfo|select|block|tomem|go|song|songrd|roqwin))(\.|$)')
out = lambda *a: subprocess.run([P + a[0], *a[1:]], capture_output=True, text=True, check=True).stdout
bad, seen, cur = [], 0, None
for l in out('nm', elf).splitlines():
    f = l.split()
    if len(f) == 3 and RV1.match(f[2]) and 0x880000 <= int(f[0], 16) & 0xFFFFFF <= 0x9FFFFF:
        bad.append('%s is itself in the cart (%s)' % (f[2], f[0]))
for l in out('objdump', '-D', '-j', '.data', elf).splitlines():
    m = re.match(r'^[0-9a-f]+ <(.+)>:', l)
    if m:
        cur = m.group(1) if RV1.match(m.group(1)) else None
        seen += cur is not None
    elif cur and l.count('\t') >= 2:
        for a in re.findall(r'\b(?:0x)?((?:00)?(?:8[89]|9[0-9a-f])[0-9a-f]{4})\b', l.split('\t', 2)[2]):
            bad.append('%s: %s' % (cur, l.strip()))
if seen < 8:
    sys.exit('*** rvlint: only %d of the RV = 1 functions found in %s' % (seen, elf))
if bad:
    sys.exit('*** rvlint: code that runs with RV = 1 reads the cart:\n    ' + '\n    '.join(bad))
print('    rvlint: %d functions that run with RV = 1, none reads the cart' % seen)
