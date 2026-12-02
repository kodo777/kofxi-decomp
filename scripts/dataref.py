"""Classify code references into the data region [0x358400, 0x405700) as read / write / address-taken / string / jump table,
to estimate the .rodata/.data boundary (the ELF has no section headers). Writes build/dataref.tsv (addr, kind, from, op).
Usage: python3 -I scripts/dataref.py   (needs orig/SLPS_256.60, build/fp.tsv)"""
import os, struct, collections, re
e = open(os.environ.get('ORIG', 'orig/SLPS_256.60'), 'rb').read()
W = lambda a: struct.unpack_from('<I', e, a - 0xFFF00)[0]
LO, HI, CODE = 0x358400, 0x405700, 0x358400
LOADS = {0x20: 'lb', 0x21: 'lh', 0x23: 'lw', 0x24: 'lbu', 0x25: 'lhu', 0x27: 'lwu', 0x37: 'ld', 0x31: 'lwc1', 0x1E: 'lq', 0x1A: 'ldl', 0x1B: 'ldr', 0x22: 'lwl', 0x26: 'lwr'}
STORES = {0x28: 'sb', 0x29: 'sh', 0x2B: 'sw', 0x3F: 'sd', 0x39: 'swc1', 0x1F: 'sq', 0x2C: 'sdl', 0x2D: 'sdr', 0x2A: 'swl', 0x2E: 'swr'}
def is_string(a):
    o = a - 0xFFF00; s = e[o:o + 64]; n = s.find(b'\0')
    return n >= 4 and all(32 <= c < 127 or c in (9, 10, 13) for c in s[:n])
refs = []
for a in range(0x100000, CODE, 4):
    w = W(a)
    if w >> 26 != 0xF: continue
    rt = (w >> 16) & 31; hi = (w & 0xFFFF) << 16
    for j in range(1, 10):
        x = W(a + 4 * j); op = x >> 26; rs = (x >> 21) & 31; rt2 = (x >> 16) & 31; imm = struct.unpack('<h', struct.pack('<H', x & 0xFFFF))[0]
        if rs == rt and op in LOADS or op in STORES and rs == rt or op in (9, 0xD) and rs == rt:
            addr = hi + (imm if op != 0xD else x & 0xFFFF)
            if LO <= addr < HI:
                kind = 'load' if op in LOADS else 'store' if op in STORES else ('addr-string' if is_string(addr) else 'addr')
                refs.append((addr, kind, a + 4 * j, (LOADS | STORES).get(op, 'addiu' if op == 9 else 'ori')))
            break
        if rt2 == rt and op not in STORES and op != 4 and op != 5 and (op in LOADS or op in (9, 0xF, 0xD, 0xC, 8)) and rs != rt: break
# jump tables: words in the data region that are all code addresses (>=3 consecutive)
jt = []
a = LO
while a < HI:
    n = 0
    while a + 4 * n < HI and 0x100000 <= W(a + 4 * n) < CODE and W(a + 4 * n) % 4 == 0: n += 1
    if n >= 3: jt.append((a, n)); a += 4 * n
    else: a += 4
open('build/dataref.tsv', 'w').write(''.join('%06x\t%s\t%06x\t%s\n' % r for r in sorted(refs)))
B = 0x10000
tab = collections.defaultdict(collections.Counter)
for addr, kind, _, _ in refs: tab[(addr - LO) // B][kind] += 1
for s, n in jt: tab[(s - LO) // B]['jumptable'] += 1
print('%-9s %6s %6s %6s %6s %6s' % ('64K block', 'load', 'store', 'addr', 'string', 'jtbl'))
for k in sorted(tab):
    c = tab[k]; print('%06x   %6d %6d %6d %6d %6d' % (LO + k * B, c['load'], c['store'], c['addr'], c['addr-string'], c['jumptable']))
print('jump tables:', len(jt), ' first/last:', [hex(x[0]) for x in jt[:3]], [hex(x[0]) for x in jt[-3:]])
st = sorted(r[0] for r in refs if r[1] == 'store'); print('lowest stores:', [hex(x) for x in st[:8]])
