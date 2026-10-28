"""'Ideal link' check: resolve an object's MIPS relocations with the original addresses from a symbol map, then compare each
defined function's bytes with the original ELF at its address. No masking: a function passes only if every byte is identical.
Handles R_MIPS_26 (jal/j), HI16/LO16 pairs, R_MIPS_32. Any other relocation type or unmapped symbol is an error.
Usage: python3 -I scripts/linkcheck.py OBJ.o [--symbols calib/symbols.tsv]"""
import struct, sys
ELF = 'analysis/work/SLPS_256.60'
symf = sys.argv[sys.argv.index('--symbols') + 1] if '--symbols' in sys.argv else 'calib/symbols.tsv'
addr = {n: int(a, 0) for a, n in (l.split('\t') for l in open(symf).read().split('\n') if l.strip())}
d = open(sys.argv[1], 'rb').read()
orig = open(ELF, 'rb').read()
shoff, = struct.unpack_from('<I', d, 0x20); es, n, si = struct.unpack_from('<HHH', d, 0x2E)
sh = [dict(zip('nm t fl ad off sz lk inf al ent'.split(), struct.unpack_from('<IIIIIIIIII', d, shoff + i * es))) for i in range(n)]
def s(tab, o): x = d[tab['off'] + o:]; return x[:x.index(b'\0')].decode()
sym = next(h for h in sh if h['t'] == 2); st = sh[sym['lk']]
syms = [(s(st, a), v, z, info & 15, shn) for a, v, z, info, o, shn in (struct.unpack_from('<IIIBBH', d, sym['off'] + i * 16) for i in range(sym['sz'] // 16))]
res = {}
for idx, (nm, v, z, ty, shn) in enumerate(syms):
    if ty == 2 and 0 < shn < n:
        h = sh[shn]; res[nm] = (shn, bytearray(d[h['off'] + v:h['off'] + v + z]), v)
bad = 0
for nm, (shn, buf, base) in sorted(res.items()):
    if nm not in addr: print('%-16s SKIP (no address in symbol map)' % nm); continue
    rel = [h for h in sh if h['t'] == 9 and h['inf'] == shn]
    rl = []
    for h in rel:
        for k in range(h['sz'] // 8):
            o, info = struct.unpack_from('<II', d, h['off'] + k * 8); rl.append((o - base, info & 255, syms[info >> 8][0]))
    rl.sort(); err = None
    for i, (o, t, sn) in enumerate(rl):
        if sn not in addr: err = 'unmapped symbol %s' % sn; break
        w, = struct.unpack_from('<I', buf, o); S = addr[sn]
        if t == 4: w = (w & 0xFC000000) | (((S + ((w & 0x3FFFFFF) << 2)) >> 2) & 0x3FFFFFF)
        elif t == 5:
            lo = next((x for x in rl[i + 1:] if x[1] == 6 and x[2] == sn), None)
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
sys.exit(1 if bad else 0)
