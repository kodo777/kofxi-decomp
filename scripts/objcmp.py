"""Compare two relocatable ELF objects section by section: .text bytes (unmasked), relocations (offset,type,symbol,addend), function symbols.
Usage: python3 -I scripts/objcmp.py A.o B.o"""
import struct, sys
def load(p):
    d = open(p, 'rb').read()
    shoff, = struct.unpack_from('<I', d, 0x20); es, n, si = struct.unpack_from('<HHH', d, 0x2E)
    sh = []
    for i in range(n):
        nm, t, fl, ad, off, sz, lk, inf, al, ent = struct.unpack_from('<IIIIIIIIII', d, shoff + i * es)
        sh.append(dict(nm=nm, t=t, off=off, sz=sz, lk=lk, inf=inf, ent=ent, al=al))
    def s(tab, o): x = d[tab['off'] + o:]; return x[:x.index(b'\0')].decode()
    for h in sh: h['name'] = s(sh[si], h['nm'])
    sym = next(h for h in sh if h['t'] == 2); st = sh[sym['lk']]
    syms = []
    for i in range(sym['sz'] // 16):
        a, v, z, info, o, shn = struct.unpack_from('<IIIBBH', d, sym['off'] + i * 16)
        syms.append((s(st, a), v, z, info >> 4, info & 15, shn))
    out = dict(text={}, rel={}, funcs=[], syms=syms, secs=[(h['name'], h['sz'], h['al']) for h in sh if h['t'] == 1])
    for i, h in enumerate(sh):
        if h['t'] == 1: out['text']['%s#%d' % (h['name'], i)] = d[h['off']:h['off'] + h['sz']]
    for h in sh:
        if h['t'] in (9, 4):
            tgt = '%s#%d' % (sh[h['inf']]['name'], h['inf'])
            L = []
            for k in range(h['sz'] // h['ent']):
                o, info = struct.unpack_from('<II', d, h['off'] + k * h['ent']); ad = struct.unpack_from('<i', d, h['off'] + k * h['ent'] + 8)[0] if h['t'] == 4 else 0
                L.append((o, info & 255, syms[info >> 8][0] if info >> 8 < len(syms) else '?', ad))
            out['rel'][tgt] = sorted(L)
    for nm, v, z, b, t, shn in syms:
        if t == 2 or (t == 0 and b == 1 and shn and sh[shn]['name'] == '.text'): out['funcs'].append((nm, v, z))
    out['secfn'] = {}
    for nm, v, z, b_, ty, shn in syms:
        if ty == 2 and 0 < shn < len(sh): out['secfn'][shn] = nm
    out['names'] = ['%s#%d' % (h['name'], i) for i, h in enumerate(sh)]
    return out
a, b = load(sys.argv[1]), load(sys.argv[2])
ok = True
def rep(what, same):
    global ok
    print('%-52s %s' % (what, 'same' if same else 'DIFFERENT')); ok &= same
def by_fn(o):
    T, R = {}, {}
    for idx, fn in o['secfn'].items():
        k = o['names'][idx]; T[fn] = o['text'][k]; R[fn] = o['rel'].get(k, [])
    return T, R
Ta, Ra = by_fn(a); Tb, Rb = by_fn(b)
for fn in sorted(set(Ta) | set(Tb)):
    rep('%s: bytes %d vs %d, unmasked' % (fn, len(Ta.get(fn, b'')), len(Tb.get(fn, b''))), Ta.get(fn) == Tb.get(fn))
    rep('%s: relocs %d vs %d (offset,type,symbol,addend)' % (fn, len(Ra.get(fn, [])), len(Rb.get(fn, []))), Ra.get(fn) == Rb.get(fn))
fa = sorted(a['funcs']); fb = sorted(b['funcs'])
rep('function symbols %s' % [(n, v, z) for n, v, z in fa], fa == fb)
ga = sorted(s for s in a['syms'] if s[4] == 0 and s[5] == 0 and s[0]); gb = sorted(s for s in b['syms'] if s[4] == 0 and s[5] == 0 and s[0])
rep('undefined symbols (%d vs %d)' % (len(ga), len(gb)), ga == gb)
print('RESULT:', 'IDENTICAL (per function)' if ok else 'DIFFERENT'); sys.exit(0 if ok else 1)
