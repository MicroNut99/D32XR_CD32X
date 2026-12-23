#!/usr/bin/env python3
"""kos_data.py <m68k.elf> <m68k.bin> <objcopy>, kos_data.py --file cd/cd.bin - CARTSD (build.sh, V13): the 68000 program's initialised data and the Sub-CPU's program Kosinski
compressed in the ROM (src-md/crt0.s unpacks it with the Sub-CPU program's own Kos_Decomp): about 6 KB of the 4 MB, so
Fusion's IWAD fits beside the SD card's code with every picture as it is."""
import os, subprocess, sys, tempfile


def decomp(s):
    out = bytearray(); p = 0
    def desc():
        nonlocal p
        v = s[p] | s[p + 1] << 8; p += 2
        return v
    d = desc(); n = 16
    def bit():
        nonlocal d, n
        b = d & 1; d >>= 1; n -= 1
        if n == 0:
            d = desc(); n = 16
        return b
    while True:
        if bit():
            out.append(s[p]); p += 1
            continue
        if bit():
            a, b = s[p], s[p + 1]; p += 2
            off = ((b >> 3) << 8 | a) - 8192
            c = b & 7
            if c:
                c += 2
            else:
                c = s[p]; p += 1
                if c == 0:
                    return bytes(out), p
                if c == 1:
                    continue
                c += 1
        else:
            h = bit(); c = (h << 1 | bit()) + 2
            off = s[p] - 256; p += 1
        for _ in range(c):
            out.append(out[off])


def comp(d):
    n = len(d); INF = 1 << 30
    cost = [INF] * (n + 1); cost[n] = 0; how = [None] * n
    pos = {}
    cands = []
    for i in range(n):                      # the earlier places that start with the same two bytes
        k = d[i:i + 2]
        cands.append(list(pos.get(k, ()))[-400:])
        pos.setdefault(k, []).append(i)
    for i in range(n - 1, -1, -1):
        cost[i] = 9 + cost[i + 1]; how[i] = (1, 0)
        best = {}
        for j in cands[i]:
            off = i - j
            if off > 8192:
                continue
            m = 2
            while m < 256 and i + m < n and d[j + m] == d[i + m]:
                m += 1
            for l in range(2, m + 1):
                if off <= 256 and l <= 5: c = 12
                elif 3 <= l <= 9: c = 18
                elif l >= 10: c = 26
                else: continue
                if c + cost[i + l] < cost[i]:
                    cost[i] = c + cost[i + l]; how[i] = (l, off)
    out = bytearray(2); at = 0; nb = 0; v = 0
    def bit(b):
        nonlocal at, nb, v
        v |= b << nb; nb += 1
        if nb == 16:
            out[at] = v & 255; out[at + 1] = v >> 8
            at = len(out); out.extend(b'\0\0'); nb = 0; v = 0
    i = 0
    while i < n:
        l, off = how[i]
        if l == 1:
            bit(1); out.append(d[i])
        elif off <= 256 and l <= 5:
            bit(0); bit(0); bit((l - 2) >> 1); bit((l - 2) & 1); out.append(256 - off)
        else:
            o = 8192 - off
            bit(0); bit(1); out.append(o & 255)
            if l <= 9:
                out.append((o >> 8) << 3 | (l - 2))
            else:
                out.append((o >> 8) << 3); out.append(l - 1)
        i += l
    bit(0); bit(1); out.extend(b'\0\xf0\0')
    out[at] = v & 255; out[at + 1] = v >> 8
    return bytes(out)


def main():
    if sys.argv[1] == '--file':             # the Sub-CPU program, in place (cd.s's .incbin)
        d = open(sys.argv[2], 'rb').read()
        c = comp(d)
        if decomp(c)[0] != d:
            sys.exit('kos_data: the packed file does not unpack to the same bytes')
        open(sys.argv[2], 'wb').write(c + b'\0' * (len(c) & 1))
        print('kos_data: %s %d -> %d' % (sys.argv[2], len(d), len(c)))
        return
    elf, binf, objcopy = sys.argv[1:4]
    t = tempfile.mkdtemp(); a, b = os.path.join(t, 't'), os.path.join(t, 'd')
    subprocess.check_call([objcopy, '-O', 'binary', '-j', '.text', elf, a])
    subprocess.check_call([objcopy, '-O', 'binary', '-j', '.data', elf, b])
    text, data = open(a, 'rb').read(), open(b, 'rb').read()
    whole = open(binf, 'rb').read()
    if whole != text + data:
        sys.exit('kos_data: %s is not .text + .data' % binf)
    c = comp(data)
    if decomp(c)[0] != data:
        sys.exit('kos_data: the packed data does not unpack to the same bytes')
    c += b'\0' * (-(len(text) + len(c)) % 4)
    open(binf, 'wb').write(text + c)
    print('kos_data: .text %d, .data %d -> %d' % (len(text), len(data), len(c)))


if __name__ == '__main__':
    main()
