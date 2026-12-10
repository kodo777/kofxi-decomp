"""FPU census of the game functions (docs/FLOAT-AUDIT.md): per queue row, the FPU instructions in the ORIGINAL code (so matched and unmatched
rows alike): cvt.w.s (float->int), cvt.s.w, c.s/bc1 (float decisions), div.s, sqrt, madd/msub (EE accumulator ops), lwc1/swc1 to memory.
Writes build/floataudit/fpu_functions.tsv and prints a table by name prefix. Usage: python3 -I scripts/fpu_census.py   (read-only)"""
import struct, re, collections, csv, os
D = open('orig/SLPS_256.60', 'rb').read()
def w(a): return struct.unpack_from('<I', D, a - 0xFFF00)[0]
rows = []
for l in open('docs/QUEUE.md'):
    c = [x.strip() for x in l.split('|')]
    if len(c) > 9 and c[1].isdigit(): rows.append((int(c[2], 16), int(c[4]), c[3], c[8]))
names = {}
for l in open('config/symbol_addrs.txt'):
    m = re.match(r'(\w+) = (0x[0-9A-Fa-f]+);', l)
    if m: names.setdefault(int(m.group(2), 16), m.group(1))
out = []
for a, size, name, st in rows:
    k = collections.Counter(); calls = []
    for i in range(0, size, 4):
        x = w(a + i); op = x >> 26; rs = (x >> 21) & 31; fn = x & 63; base = (x >> 21) & 31
        if op == 0x11:
            if rs == 0x10:   # .S
                if fn == 0x24: k['cvt.w.s'] += 1
                elif fn >= 0x30: k['c.s'] += 1
                elif fn == 0x03: k['div.s'] += 1
                elif fn in (0x04, 0x16): k['sqrt/rsqrt'] += 1
                elif fn in (0x1c, 0x1d, 0x1e, 0x1f, 0x18, 0x19, 0x1a, 0x1b): k['madd/msub/acc'] += 1
                elif fn in (0x28, 0x29): k['max/min'] += 1
                else: k['arith.s'] += 1
            elif rs == 0x14 and fn == 0x20: k['cvt.s.w'] += 1
            elif rs == 0x08: k['bc1'] += 1
            elif rs == 0x04: k['mtc1'] += 1
            elif rs == 0x00: k['mfc1'] += 1
        elif op == 0x31: k['lwc1.mem' if base != 29 else 'lwc1.sp'] += 1
        elif op == 0x39: k['swc1.mem' if base != 29 else 'swc1.sp'] += 1
        elif op == 0x03: calls.append(((x & 0x3FFFFFF) << 2) | (a & 0xF0000000))
    fp = sum(v for kk, v in k.items() if kk not in ('lwc1.sp', 'swc1.sp'))
    if fp: out.append((a, size, names.get(a, name), st, k, calls))
pref = lambda n: (n.split('_')[0] if '_' in n and not n.startswith('FUN_') else 'FUN')
with (os.makedirs('build/floataudit', exist_ok=True), open('build/floataudit/fpu_functions.tsv', 'w'))[1] as f:
    keys = ['cvt.w.s', 'cvt.s.w', 'c.s', 'bc1', 'div.s', 'sqrt/rsqrt', 'madd/msub/acc', 'max/min', 'arith.s', 'lwc1.mem', 'swc1.mem', 'mtc1', 'mfc1']
    f.write('addr\tname\tstatus\tsize\tprefix\t' + '\t'.join(keys) + '\tcallees\n')
    for a, size, n, st, k, calls in out:
        f.write('0x%x\t%s\t%s\t%d\t%s\t%s\t%s\n' % (a, n, st, size, pref(n), '\t'.join(str(k[x]) for x in keys), ' '.join(names.get(c, 'FUN_%08x' % c) for c in sorted(set(calls)))))
g = collections.defaultdict(lambda: [0, 0, 0, 0, 0])
for a, size, n, st, k, calls in out:
    p = pref(n); g[p][0] += 1; g[p][1] += k['cvt.w.s']; g[p][2] += k['c.s']; g[p][3] += k['swc1.mem']; g[p][4] += k['madd/msub/acc']
print('%d of %d game functions use the FPU' % (len(out), len(rows)))
print('%-12s %5s %8s %6s %9s %6s' % ('prefix', 'funcs', 'cvt.w.s', 'c.s', 'swc1.mem', 'madd'))
for p, v in sorted(g.items(), key=lambda x: -x[1][0]): print('%-12s %5d %8d %6d %9d %6d' % (p, *v))
