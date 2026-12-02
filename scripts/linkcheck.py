"""'Ideal link' check: resolve an object's MIPS relocations with the original addresses from a symbol map, then compare each
defined function's bytes with the original ELF at its address. No masking: a function passes only if every byte is identical.
Handles R_MIPS_26 (jal/j), HI16/LO16 pairs, R_MIPS_32. Any other relocation type or unmapped symbol is an error.
Usage: python3 -I scripts/linkcheck.py OBJ.o [--symbols calib/symbols.tsv] [--rodata ADDR]
--rodata: the object has exactly one .rodata section (e.g. a jump table); it is placed at ADDR, its relocations are resolved and its bytes
compared with the ELF, and every symbol defined in it (any name) resolves relative to ADDR.
calib/aliases.tsv (same format) adds names that only the frozen calibration sources use (old scalar names of struct members);
they are not given to splat, so the split asm keeps the struct name."""
import os, struct, sys
ELF = os.environ.get('ORIG', 'orig/SLPS_256.60')
symf = sys.argv[sys.argv.index('--symbols') + 1] if '--symbols' in sys.argv else 'calib/symbols.tsv'
addr = {n: int(a, 0) for f in (symf, 'calib/aliases.tsv') if os.path.exists(f) for a, n in (l.split('\t')[:2] for l in open(f).read().split('\n') if l.strip())}
rod = int(sys.argv[sys.argv.index('--rodata') + 1], 0) if '--rodata' in sys.argv else None
d = open(sys.argv[1], 'rb').read()
orig = open(ELF, 'rb').read()
shoff, = struct.unpack_from('<I', d, 0x20); es, n, si = struct.unpack_from('<HHH', d, 0x2E)
sh = [dict(zip('nm t fl ad off sz lk inf al ent'.split(), struct.unpack_from('<IIIIIIIIII', d, shoff + i * es))) for i in range(n)]
def s(tab, o): x = d[tab['off'] + o:]; return x[:x.index(b'\0')].decode()
sym = next(h for h in sh if h['t'] == 2); st = sh[sym['lk']]
syms = [(s(st, a), v, z, info & 15, shn) for a, v, z, info, o, shn in (struct.unpack_from('<IIIBBH', d, sym['off'] + i * 16) for i in range(sym['sz'] // 16))]
res = {}
secfn = {}
for idx, (nm, v, z, ty, shn) in enumerate(syms):
    if ty == 2 and 0 < shn < n:
        h = sh[shn]; res[nm] = (shn, bytearray(d[h['off'] + v:h['off'] + v + z]), v); secfn[shn] = nm
rodsec = [i for i, h in enumerate(sh) if h['t'] == 1 and s(sh[si], h['nm']) == '.rodata']
if rod is not None and len(rodsec) != 1: sys.exit('--rodata needs exactly one .rodata section, found %d' % len(rodsec))
def saddr(i):
    nm, v, z, ty, shn = syms[i]
    if nm in addr: return addr[nm]
    if rod is not None and shn == rodsec[0]: return rod + v
    if ty == 3 and shn in secfn and secfn[shn] in addr: return addr[secfn[shn]] + v   # section symbol of a text section
    return None
bad = 0
for nm, (shn, buf, base) in sorted(res.items()):
    if nm not in addr: print('%-16s SKIP (no address in symbol map)' % nm); continue
    rel = [h for h in sh if h['t'] == 9 and h['inf'] == shn]
    rl = []
    for h in rel:
        for k in range(h['sz'] // 8):
            o, info = struct.unpack_from('<II', d, h['off'] + k * 8); rl.append((o - base, info & 255, syms[info >> 8][0], info >> 8))
    rl.sort(); err = None
    sidx = [x[3] for x in rl]
    for i, (o, t, sn, _) in enumerate(rl):
        S = saddr(sidx[i])
        if S is None: err = 'unmapped symbol %s' % sn; break
        w, = struct.unpack_from('<I', buf, o)
        if t == 4: w = (w & 0xFC000000) | (((S + ((w & 0x3FFFFFF) << 2)) >> 2) & 0x3FFFFFF)
        elif t == 5:
            lo = next((x for x in rl[i + 1:] if x[1] == 6 and x[3] == sidx[i]), None)
            if lo is None: err = 'HI16 without LO16 for %s' % sn; break
            wl, = struct.unpack_from('<I', buf, lo[0]); ahl = ((w & 0xFFFF) << 16) + (wl & 0xFFFF if wl & 0x8000 == 0 else (wl & 0xFFFF) - 0x10000)
            v = S + ahl; w = (w & 0xFFFF0000) | (((v + 0x8000) >> 16) & 0xFFFF)
        elif t == 6:
            wl = w; ahl = (w & 0xFFFF) if not w & 0x8000 else (w & 0xFFFF) - 0x10000
            w = (w & 0xFFFF0000) | ((S + ahl) & 0xFFFF)
        elif t == 2: w = (S + w) & 0xFFFFFFFF
        else: err = 'unsupported reloc type %d' % t; break
        struct.pack_into('<I', buf, o, w)
    if err: print('%-16s ERROR %s' % (nm, err)); bad += 1; continue
    a = addr[nm] - 0xFFF00; o = orig[a:a + len(buf)]
    # CW pads functions? compare the object's function bytes against the original prefix of the same length
    ok = bytes(buf) == o
    if not ok:
        diff = [i for i in range(0, len(buf), 4) if bytes(buf[i:i + 4]) != o[i:i + 4]]
        print('%-16s MISMATCH %d words (first at +%#x) size obj=%d' % (nm, len(diff), diff[0], len(buf))); bad += 1
    else: print('%-16s MATCH  %d bytes @%#x (all relocs resolved with original symbol addresses)' % (nm, len(buf), addr[nm]))
if rod is not None:
    h = sh[rodsec[0]]; buf = bytearray(d[h['off']:h['off'] + h['sz']]); err = None
    for hh in (x for x in sh if x['t'] == 9 and x['inf'] == rodsec[0]):
        for k in range(hh['sz'] // 8):
            o, info = struct.unpack_from('<II', d, hh['off'] + k * 8)
            if (info & 255) != 2: err = 'unsupported rodata reloc type %d' % (info & 255); break
            S = saddr(info >> 8)
            if S is None: err = 'unmapped rodata symbol %s' % syms[info >> 8][0]; break
            w, = struct.unpack_from('<I', buf, o); struct.pack_into('<I', buf, o, (S + w) & 0xFFFFFFFF)
    o = orig[rod - 0xFFF00:rod - 0xFFF00 + len(buf)]
    if err: print('.rodata          ERROR', err); bad += 1
    elif bytes(buf) == o: print('.rodata          MATCH  %d bytes @%#x' % (len(buf), rod))
    else: print('.rodata          MISMATCH'); bad += 1
sys.exit(1 if bad else 0)
