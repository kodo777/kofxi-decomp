#!/usr/bin/env python3
"""The float table from a run of the table suite (docs/PORT.md 'Float table'; groups: scripts/mipsdiff/eetable.py).

    python3 -I scripts/hwfloat/table.py make RESULT [--out PATH]   RESULT: build/hwfloat/results/hw-table-*.bin (a console run of
                                       build/hwfloat/table/hwfloat.elf) -> config/eefloat_table.txt. An emulator result
                                       (pcsx2-table-*.bin) only with --out (a test table, never the config one)
    python3 -I scripts/hwfloat/table.py model [N]        run the first N records of every group's stubs in ee.py and check them
                                       against eetable.py's model (the stubs compute what the groups say; default 64)

Every stored value is the low 16 bits of the console's result; the value is the one with those bits nearest to the model's
result (the hardware is within a few ulp of it). Checks before writing: each value within 2^15 of the model; the chain's own
q and f equal the div group's (the same operation, measured twice); every fq value reached twice gives the same gfq; and the
console's check of (int)(s1 * gfq), s1 = 1..S1_MAX, is reported (mismatches are not part of the table: the final multiply stays
the model's, counted where it is at risk)."""
import json, os, struct, sys, collections
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(R)
sys.path.insert(0, os.path.join(R, 'scripts', 'mipsdiff')); sys.path.insert(0, os.path.join(R, 'scripts', 'hwfloat'))
import eetable as T
D = 'build/hwfloat/table'

def die(m): print('table.py: ' + m, file=sys.stderr); sys.exit(1)

def cases():
    c = open(os.path.join(D, 'cases.bin'), 'rb').read()
    return c[24:32].hex(), json.load(open(os.path.join(D, 'cases.json')))

def records(path):
    b = open(path, 'rb').read()
    if b[:4] != b'KXHR': die('%s: not a harness result' % path)
    h = dict(hash=b[24:32].hex(), model=b[32:48].rstrip(b'\0').decode(), romver=b[48:64].rstrip(b'\0').decode())
    out = {}; p = 64
    while p + 16 <= len(b):
        cid, outl, st, _ = struct.unpack_from('<4I', b, p); out[cid] = b[p + 16:p + 16 + outl]; p += 16 + (outl + 15) // 16 * 16
    return h, out

def near(model, lo16):
    """the bits with low half lo16 nearest to model (same sign)"""
    m = model & 0x7FFFFFFF; c = (m & ~0xFFFF) | lo16
    best = min((c - 0x10000, c, c + 0x10000), key=lambda v: abs(v - m))
    return (model & 0x80000000) | (best & 0x7FFFFFFF)

def make(path, out):
    chash, cs = cases(); h, rec = records(path)
    if h['hash'] != chash: die('%s was made from case list %s, build/hwfloat/table/cases.bin is %s' % (path, h['hash'], chash))
    hw = os.path.basename(path).startswith('hw-')
    if out == T.PATH and not hw: die('%s is not a hardware result (hw-table-*.bin): an emulator table only with --out' % path)
    codes = {g: bytearray((n + 3) // 4) for g, n in T.SIZES}; exc = {}; far = []
    stat = collections.Counter()
    def put(g, i, model, val):
        if abs((val & 0x7FFFFFFF) - (model & 0x7FFFFFFF)) >= 0x8000 or (val ^ model) >> 31: far.append((g, i, model, val))
        k = T.code_of(model, val); codes[g][i >> 2] |= k << (2 * (i & 3)); stat[(g, k)] += 1
        if k == 3: exc[(g, i)] = val
        return val
    byname = {c['name']: c for c in cs}
    def u16s(name, n): return struct.unpack('<%dH' % n, rec[byname[name]['id']][:2 * n])
    DIV = {}
    for di, d in enumerate(T.DIVS):
        db = T.F(float(d))
        for k, n0 in enumerate(range(T.N_LO, T.N_HI, 0x8000)):
            for j, lo in enumerate(u16s('t.div.%d.%d' % (d, k), 0x8000)):
                n = n0 + j; m = T.model_div(T.cvt(n), db)
                DIV[(n, di)] = put('div', di * (T.N_HI - T.N_LO) + n - T.N_LO, m, near(m, lo))
    for k, h0 in enumerate(range(T.HP_LO, T.HP_HI, 0x8000)):
        for j, lo in enumerate(u16s('t.hp.%d' % k, 0x8000)):
            hh = h0 + j; m = T.model_mul(T.HUNDRED, DIV[(hh, 1)]); put('hp', hh - T.HP_LO, m, near(m, lo))
    for s0 in range(T.S0_HI):
        f = DIV[(s0, 0)]
        for j, lo in enumerate(u16s('t.p9.%d' % s0, T.D_HI - T.D_LO)):
            d = T.D_LO + j; m = T.model_mul(f, T.cvt(d)); put('p9', s0 * (T.D_HI - T.D_LO) + j, m, near(m, lo))
    mism = []; gfq_of = {}; twice = 0
    for ci in range(T.NF):
        f = T.ONE if ci == 0 else DIV[(T.NC[ci - 1], 0)]
        r = rec[byname['t.chain.%d' % ci]['id']]
        for ti in range(T.NTS):
            v = struct.unpack_from('<12H', r, 24 * ti); q = DIV[(T.TS_LO + ti, 0)]
            if v[0] != q & 0xFFFF or v[1] != f & 0xFFFF: die('t.chain.%d tsum %d: the chain\'s q/f (%04X %04X) differ from the div group\'s (%08X %08X): the same division gave two results' % (ci, T.TS_LO + ti, v[0], v[1], q, f))
            m = T.model_mul(f, q); fq = put('fq', ci * T.NTS + ti, m, near(m, v[2]))
            for gi, g in enumerate(T.G):
                m = T.model_mul(g, fq); gfq = put('gfq', (ci * T.NTS + ti) * len(T.G) + gi, m, near(m, v[3 + gi]))
                if (g, fq) in gfq_of:
                    twice += 1
                    if gfq_of[(g, fq)] != gfq: die('gfq of g %08X fq %08X measured twice: %08X and %08X' % (g, fq, gfq_of[(g, fq)], gfq))
                gfq_of[(g, fq)] = gfq
                if v[6 + gi]: mism.append((ci, T.TS_LO + ti, gi, v[6 + gi], v[9 + gi]))
    if far: die('%d values more than 2^15 from the model or of the other sign, e.g. %s' % (len(far), far[:3]))
    with open(out, 'w') as o:
        o.write('# The float table (docs/PORT.md "Float table"): scripts/hwfloat/table.py make, from a run of the table suite.\n'
                '# Groups and entry order: scripts/mipsdiff/eetable.py. Per group: offset, then 2-bit codes (4 per byte, entry 0 in the\n'
                '# low bits) against the model: 0 the model, 1 one higher in magnitude, 2 one lower, 3 listed as exc (hardware bits).\n')
        o.write('result %s %s %s %s\n' % (os.path.basename(path), h['model'], h['romver'], chash))
        for g, n in T.SIZES:
            b = codes[g]
            for off in range(0, len(b), 64): o.write('%s %d %s\n' % (g, off, b[off:off + 64].hex()))
        for (g, i), v in sorted(exc.items()): o.write('exc %s %d %08X\n' % (g, i, v))
    print('table.py: %s from %s (%s, %s)' % (out, os.path.basename(path), h['model'], h['romver']))
    for g, n in T.SIZES:
        print('  %-4s %7d entries: %s' % (g, n, ', '.join('%s %d' % (('model', 'one higher', 'one lower', 'other')[k], stat[(g, k)]) for k in range(4) if stat[(g, k)])))
    print('  chain: q and f equal the div group\'s in all %d records; %d gfq operations measured twice, the same' % (T.NF * T.NTS, twice))
    print('  final (int)(s1 * gfq), s1 = 1..%d: %d of %d rows with a mismatch against the exact floor%s' % (T.S1_MAX, len(mism), T.NF * T.NTS * len(T.G), (': e.g. ' + str(mism[:3])) if mism else ''))

PICK = {'t.div.100.0', 't.div.100.2', 't.div.112.1', 't.div.255.2', 't.div.896.3', 't.hp.0', 't.hp.1', 't.p9.0', 't.p9.60',
        't.p9.255', 't.chain.0', 't.chain.1', 't.chain.16', 't.chain.127'}

def model_check(n):
    import ee as EEM
    chash, cs = cases(); stubs = open(os.path.join(D, 'stubs.bin'), 'rb').read()
    bad = 0
    for c in cs:
        grp = c['name'].split('.')[1]
        if c['name'] not in PICK: continue
        ram = bytearray(EEM.RAM_SIZE); ram[0x01800000:0x01800000 + len(stubs)] = stubs
        k = min(n, c['n'])
        cbin = open(os.path.join(D, 'cases.bin'), 'rb').read()
        p = 32 + (struct.unpack_from('<I', cbin, 12)[0] + 15) // 16 * 16
        for i in range(c['id']): p += (48 + struct.unpack_from('<I', cbin, p + 8)[0] + 15) // 16 * 16
        inp = bytearray(cbin[p + 48:p + 48 + c['in_len']]); struct.pack_into('<I', inp, 0, k)
        ram[0x01810000:0x01810000 + len(inp)] = inp
        e = EEM.EE(ram); e.code_ranges = [(0x01800000, 0x01810000)]; e.max_steps = 50_000_000
        e.call(c['entry'], args=(0x01810000, 0x01820000), sp=0x01FF0000)
        o = bytes(ram[0x01820000:0x01820000 + k * c['rec']])
        prm = struct.unpack_from('<4i', inp, 16)
        for j in range(k):
            if grp == 'div': want = [T.model_div(T.cvt(prm[0] + j), prm[2] & 0xFFFFFFFF)]
            elif grp == 'hp': want = [T.model_mul(T.HUNDRED, T.model_div(T.cvt(prm[0] + j), T.F(112.0)))]
            elif grp == 'p9': want = [T.model_mul(T.model_div(T.cvt(prm[0]), T.F(100.0)), T.cvt(prm[1] + j))]
            else:
                q = T.model_div(T.cvt(prm[0] + j), T.F(100.0)); f = T.ONE if prm[2] else T.model_div(T.cvt(prm[1]), T.F(100.0))
                fq = T.model_mul(f, q); want = [q, f, fq] + [T.model_mul(g, fq) for g in T.G] + [0] * 6
            got = struct.unpack_from('<%dH' % (c['rec'] // 2), o, j * c['rec'])
            if list(got) != [w & 0xFFFF for w in want]: bad += 1; print('  %s record %d: stub %s, model %s' % (c['name'], j, [hex(x) for x in got], [hex(w & 0xFFFF) for w in want]))
        print('  %-14s %d records as the model' % (c['name'], k))
    print('table.py model: %s' % ('ALL EQUAL' if not bad else '%d differ' % bad)); return 1 if bad else 0

if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['make'] and len(a) >= 2: make(a[1], a[a.index('--out') + 1] if '--out' in a else T.PATH)
    elif a[:1] == ['model']: sys.exit(model_check(int(a[1]) if len(a) > 1 else 64))
    else: print(__doc__); sys.exit(2)
