#!/usr/bin/env python3
"""A mipsdiff base image from the port's own state (docs/PORT.md 'Verifying attempts': base images).

usage: python3 -I scripts/portsnap.py PORT.bin OUT.bin [--exe build/port/kofxi]

PORT.bin is `build/port/kofxi ... --dump-at N PORT.bin` (RAM 0x100000-0x2000000, then the 16 KB scratchpad: the snapshot
layout). Words that hold a host function of the port (relocated code pointers, callbacks the game stored: task entries)
become that function's MIPS address, by name (FUN_xxxxxxxx, func_XXXXXXXX second entry points, or config/symbol_addrs.txt), as
scripts/bootcmp.py translates them. A word is translated only when it is a host function's start and differs from the ELF's
load image at that address (float constants such as 2.0f-2.2f fall in the port's text range too; static data is left alone).
A host function start with no MIPS address is listed and makes the exit status 1 (the image would send the interpreter into
host code); other words in the text range are counted.

Such an image is an input only: mipsdiff runs the original and the attempt from the same bytes, so it decides equivalence
on the state the port reached (e.g. the title screen, which no PCSX2 snapshot holds yet). It is not a reference for what the
PS2 holds there: that stays fnstat's and bootcmp's job against PCSX2 captures. Rows verified on such a base name it
(sha1 in config/port_verified.tsv, like any base); keep the dump and its command line under build/mipsdiff/.
Exit 0 written, 1 untranslatable words (written anyway, listed), 2 usage."""
import os, re, struct, subprocess, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SIZE = 0x2000000 - 0x100000 + 0x4000
CODE_HI = 0x358400   # MIPS code (instructions are never pointers)


def text_range(exe):
    """the executable LOAD segment of the port (readelf): host code pointers fall inside it"""
    for l in subprocess.run(['readelf', '-lW', exe], capture_output=True, text=True, check=True).stdout.splitlines():
        p = l.split()
        if p and p[0] == 'LOAD' and p[-2] == 'E' or (p and p[0] == 'LOAD' and 'E' in p[-2:-1]):
            lo = int(p[2], 16); return lo, lo + int(p[5], 16)
    sys.exit('portsnap: no executable segment in %s' % exe)


def main(a):
    if len(a) not in (2, 4) or a[0].startswith('-') or (len(a) == 4 and a[2] != '--exe'):
        print(__doc__, file=sys.stderr); return 2
    exe = a[3] if len(a) == 4 else os.path.join(R, 'build/port/kofxi')
    d = bytearray(open(a[0], 'rb').read())
    if len(d) != SIZE: print('portsnap: %s is not a snapshot (%d bytes, want %d)' % (a[0], len(d), SIZE), file=sys.stderr); return 2
    sy = {}
    for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
        m = re.match(r'(\w+)\s*=\s*0x([0-9A-Fa-f]+)', l)
        if m: sy[m.group(1)] = int(m.group(2), 16)
    host = {}
    for l in subprocess.run(['nm', exe], capture_output=True, text=True, check=True).stdout.splitlines():
        p = l.split()
        if len(p) == 3 and p[1] in 'Tt':
            m = re.match(r'(?:FUN|func)_([0-9A-Fa-f]{8})$', p[2])
            mips = int(m.group(1), 16) if m else sy.get(p[2])
            v = int(p[0], 16)
            if mips is not None or v not in host: host[v] = (p[2], mips)
    TEXT_LO, TEXT_HI = text_range(exe)
    elf = open(os.path.join(R, 'orig/SLPS_256.60'), 'rb').read()
    img = elf[0x100:]            # the one LOAD segment: file offset 0x100 = 0x100000 (load_elf in port/ps2rt/ps2rt.c)
    done, other, bad = 0, 0, []
    for o in range(CODE_HI - 0x100000, SIZE, 4):
        w = struct.unpack_from('<I', d, o)[0]
        if not TEXT_LO <= w < TEXT_HI: continue
        n = host.get(w)
        x = 0x100000 + o if o < 0x1F00000 else 0x70000000 + o - 0x1F00000
        if n is None or (o + 4 <= len(img) and img[o:o + 4] == d[o:o + 4]): other += 1; continue
        if n[1] is not None: struct.pack_into('<I', d, o, n[1]); done += 1
        else: bad.append((x, w, n[0]))
    open(a[1], 'wb').write(d)
    print('portsnap: %s -> %s: %d host code pointers translated; %d other words in the port text range left as they are (data); '
          '%d host functions without a MIPS address' % (a[0], a[1], done, other, len(bad)))
    for x, w, n in bad[:40]: print('  0x%07X  %08X  %s' % (x, w, n))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
