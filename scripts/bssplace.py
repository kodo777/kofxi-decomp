#!/usr/bin/env python3
"""Fixed .bss placement for C units that own a .bss range (docs/TOOLS.md '.bss placement').

A unit's file-local or function-local statics are zero-initialised storage of its own object. CodeWarrior gives each one
its own `.bss` section, and the original linker put them at addresses GNU ld cannot reproduce from one input-section glob
(0x199510: four 4-byte statics 8 bytes apart, in an order that is neither declaration nor section order). So a unit whose
config/cfiles.tsv row has a range at or above BSS_LO (the .bss region) gets each static placed by name, at the address of
the config/symbol_addrs.txt entry of the same name, which must lie inside that range:

  bssplace.py units                    the units with a .bss range (for the Makefile)
  bssplace.py obj build/src/U.c.o      after the compile: every .bss section holding exactly one local object symbol NAME
                                       is renamed .bss.NAME (a new .shstrtab at the end of the file); refuses a .bss section
                                       with several symbols, a static without a symbol_addrs entry, or one outside the range
  bssplace.py ld build/slps.ld         after make split: drops the unit's `U.c.o(.bss)` from .main_bss and adds one NOLOAD output
                                       section per static at its address (before splat's /DISCARD/). NOLOAD: nothing in the image changes; the
                                       code's relocations to the statics resolve to the original addresses.
Exit 0 done (also: nothing to do), 1 refused (the reason on stderr), 2 usage."""
import os, re, struct, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BSS_LO, BSS_HI = 0x405700, 0x405700 + 0x19F6880       # config/splat.base.yaml: the bss segment


def die(m): print('bssplace: ' + m, file=sys.stderr); sys.exit(1)


def bss_units():
    """{unit: (start, end)} for cfiles rows with a range in the .bss region"""
    out = {}
    for l in open(os.path.join(R, 'config/cfiles.tsv')):
        c = l.rstrip('\n').split('\t')
        if len(c) < 5 or c[0].startswith('#'): continue
        v = [int(x, 16) for x in c[3:] if x.startswith('0x')]
        for i in range(0, len(v) - 1, 2):
            if BSS_LO <= v[i] < BSS_HI:
                if not v[i + 1] <= BSS_HI: die('%s: .bss range 0x%X-0x%X leaves the .bss region' % (c[0], v[i], v[i + 1]))
                if c[0] in out: die('%s has two .bss ranges' % c[0])
                out[c[0]] = (v[i], v[i + 1])
    return out


def symaddrs():
    s = {}
    for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
        m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)', l)
        if m: s[m.group(1)] = int(m.group(2), 16)
    return s


def statics_of(unit, rng, sy):
    """[(address, name)] of the symbol_addrs entries inside the unit's .bss range"""
    return sorted((a, n) for n, a in sy.items() if rng[0] <= a < rng[1])


def obj(path):
    unit = os.path.basename(path)[:-len('.c.o')]
    rng = bss_units().get(unit)
    if rng is None: return 0
    b = bytearray(open(path, 'rb').read())
    if b[:4] != b'\x7fELF' or b[4] != 1 or b[5] != 1: die('%s: not a 32-bit little-endian ELF' % path)
    shoff, = struct.unpack_from('<I', b, 0x20); shentsize, shnum, shstrndx = struct.unpack_from('<HHH', b, 0x2E)
    sh = [list(struct.unpack_from('<10I', b, shoff + i * shentsize)) for i in range(shnum)]
    strtab = lambda off, i: bytes(b[sh[i][4] + off:b.index(b'\0', sh[i][4] + off)]).decode()
    names = [strtab(s[0], shstrndx) for s in sh]
    symi = next((i for i, s in enumerate(sh) if s[1] == 2), None)
    if symi is None: die('%s: no symbol table' % path)
    syms = {}
    for k in range(sh[symi][5] // 16):
        st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from('<IIIBBH', b, sh[symi][4] + 16 * k)
        if st_info >> 4 == 0 and st_info & 15 == 1:   # a function-local static is NAME$N (CodeWarrior's numbering)
            syms.setdefault(st_shndx, []).append(strtab(st_name, sh[symi][6]).split('$')[0])
    sy = symaddrs(); placed = dict((n, a) for a, n in statics_of(unit, rng, sy))
    new = {}
    for i, (s, n) in enumerate(zip(sh, names)):
        if n != '.bss' or s[5] == 0: continue
        v = syms.get(i, [])
        if len(v) != 1: die('%s: a .bss section holds %d local objects (%s); one per section expected' % (path, len(v), ' '.join(v) or '-'))
        if v[0] not in placed:
            die('%s: static %s has no config/symbol_addrs.txt entry inside the unit\'s .bss range 0x%X-0x%X%s' % (
                path, v[0], rng[0], rng[1], ' (it is at 0x%X)' % sy[v[0]] if v[0] in sy else ''))
        new[i] = '.bss.' + v[0]
    if not new: return 0
    # a new .shstrtab at the end of the file (4-aligned): the old names plus the new ones
    tab = bytearray(b[sh[shstrndx][4]:sh[shstrndx][4] + sh[shstrndx][5]])
    for i, n in new.items(): sh[i][0] = len(tab); tab += n.encode() + b'\0'
    while len(b) % 4: b.append(0)
    sh[shstrndx][4] = len(b); sh[shstrndx][5] = len(tab); b += tab
    for i, s in enumerate(sh): struct.pack_into('<10I', b, shoff + i * shentsize, *s)
    open(path, 'wb').write(b)
    print('bssplace: %s: %s' % (path, ' '.join(sorted(new.values()))))
    return 0


def ld(path):
    units = bss_units()
    t = open(path).read()
    if '/* bssplace.py: begin */' in t: print('bssplace: %s: already placed (make split rewrites it)' % path); return 0
    if not units: return 0
    sy = symaddrs(); out = []
    for u, rng in sorted(units.items(), key=lambda x: x[1]):
        line = '        build/src/%s.c.o(.bss);\n' % u
        if line not in t: die('%s: no line %r in .main_bss (unit not split yet?)' % (path, line.strip()))
        t = t.replace(line, '', 1)
        st = statics_of(u, rng, sy)
        if not st: die('%s: no config/symbol_addrs.txt entry inside its .bss range 0x%X-0x%X' % (u, rng[0], rng[1]))
        for a, n in st:
            out.append('    .bss.%s.%s 0x%X (NOLOAD) : { build/src/%s.c.o(.bss.%s) }' % (u, n, a, u, n))
    # inside splat's SECTIONS, before its /DISCARD/ catch-all (which would otherwise take the renamed sections)
    d = '\n    /DISCARD/ :\n'
    if t.count(d) != 1: die('%s: expected one /DISCARD/ block' % path)
    t = t.replace(d, '\n    /* bssplace.py: begin */\n' + '\n'.join(out) + '\n    /* bssplace.py: end */\n' + d, 1)
    open(path, 'w').write(t)
    print('bssplace: %s: %d statics of %d unit(s) placed' % (path, len(out), len(units)))
    return 0


def main(a):
    if a == ['units']: print(' '.join(sorted(bss_units()))); return 0
    if len(a) == 2 and a[0] == 'obj': return obj(a[1])
    if len(a) == 2 and a[0] == 'ld': return ld(a[1])
    print(__doc__, file=sys.stderr); return 2


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
