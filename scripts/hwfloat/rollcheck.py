#!/usr/bin/env python3
"""The roll check (docs/PORT.md 'Float table', 'Rolls'): random rolls (int)(rand_unitFloat() * (float)n) on the console.

    python3 -I scripts/hwfloat/rollcheck.py RESULT [--record]   read a run of build/hwfloat/roll/hwfloat.elf (or -pcsx2.elf):
                                                    per n the products tested and the mismatches of (int)(n * x) (fs = n)
                                                    and (int)(x * n) (fs = x) against the exact floor; --record writes
                                                    config/eefloat_rolls.txt (a hardware result hw-roll-*.bin only)
    python3 -I scripts/hwfloat/rollcheck.py model [CASES]     run the first CASES cases (default 2: the pairs, n = 1..64) in
                                                    ee.py and check them against the Python count (the model truncates, so 0
                                                    mismatches; the tested counts must equal rolls_tested(n))

The stub (gen.py troll_stub) tests, for every n = 1..ROLL_N and m = 1..n-1, the rand outputs x(r) for r = r0-1, r0, r0+1 with
r0 = ceil(m * 10^6 / n): the only x where n * x lands on or just above an integer, so the only place a product one ulp off can
move (int)(n * x). x is computed on the console through the game's own soft double, as rand_unitFloat does. The suite also
measures the single products of gen.py ROLL_PAIRS in both orders (miss sites whose operand order the report cannot decide). A clean run means
no roll (int)(rand_unitFloat() * n) or (int)(n * rand_unitFloat()), n <= ROLL_N, differs from the model on this console."""
import json, os, struct, sys
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(R)
sys.path.insert(0, os.path.join(R, 'scripts', 'hwfloat')); sys.path.insert(0, os.path.join(R, 'scripts', 'mipsdiff'))
D = 'build/hwfloat/roll'; OUT = 'config/eefloat_rolls.txt'

def die(m): print('rollcheck.py: ' + m, file=sys.stderr); sys.exit(1)

def rolls_tested(n):
    """the products the stub tests for n, per order"""
    k = 0
    for m in range(1, n):
        r0 = -(-m * 10 ** 6 // n)
        k += sum(1 for r in (r0 - 1, r0, r0 + 1) if 0 <= r < 10 ** 6)
    return k

def cases():
    c = open(os.path.join(D, 'cases.bin'), 'rb').read()
    return c, c[24:32].hex(), json.load(open(os.path.join(D, 'cases.json')))

def read(path):
    b = open(path, 'rb').read()
    if b[:4] != b'KXHR': die('%s: not a harness result' % path)
    h = dict(hash=b[24:32].hex(), model=b[32:48].rstrip(b'\0').decode(), romver=b[48:64].rstrip(b'\0').decode())
    out = {}; p = 64
    while p + 16 <= len(b):
        cid, outl, st, _ = struct.unpack_from('<4I', b, p); out[cid] = b[p + 16:p + 16 + outl]; p += 16 + (outl + 15) // 16 * 16
    return h, out

def per_n(cs, rec):
    rows = []
    for c in cs:
        if 'pair' in c['tags']: continue
        if c['id'] not in rec: die('case %s missing from the result' % c['name'])
        n0 = int(c['name'].rsplit('.', 1)[1])
        for k in range(c['n']):
            t, a, b, first = struct.unpack_from('<3Ii', rec[c['id']], 16 * k); rows.append((n0 + k, t, a, b, first))
    return rows

def exceptions(cs, rec):
    """every mismatch the console recorded: (n, r, order 0 fs = n / 1 fs = x, the console's product bits); dies when a case's
    list overflowed or disagrees with its per-n counts"""
    out = []
    for c in cs:
        if 'pair' in c['tags']: continue
        b = rec[c['id']]; o = 16 * c['n']; cnt, ovf = struct.unpack_from('<2I', b, o)
        if ovf: die('%s: %d mismatches beyond the exception list (ROLL_EXC)' % (c['name'], ovf))
        ex = [struct.unpack_from('<4I', b, o + 16 + 16 * k) for k in range(cnt)]
        per = sum(r[2] + r[3] for r in per_n([c], rec))
        if per != cnt: die('%s: %d mismatches counted per n, %d in the exception list' % (c['name'], per, cnt))
        out += ex
    return out

def pairs(cs, rec):
    """the r.pair case: per (a, b) of gen.py ROLL_PAIRS, the console's a*b, b*a, their cvt.w.s, and the model's product"""
    import eetable as T
    from gen import ROLL_PAIRS
    c = next(c for c in cs if 'pair' in c['tags']); out = []
    for k, (a, b, site) in enumerate(ROLL_PAIRS):
        ab, ba, iab, iba = struct.unpack_from('<4I', rec[c['id']], 16 * k)
        m = T.model_mul(a, b); out.append((a, b, site, ab, ba, iab, iba, m))
    return out

def report(path, record):
    _, chash, cs = cases(); h, rec = read(path)
    if h['hash'] != chash: die('%s was made from case list %s, build/hwfloat/roll/cases.bin is %s' % (path, h['hash'], chash))
    rows = per_n(cs, rec); bad = [r for r in rows if r[2] or r[3]]; wrong = [r for r in rows if r[1] != rolls_tested(r[0])]
    if wrong: die('%d n with a tested count other than the stub should give, e.g. n %d: %d (expected %d)' % (len(wrong), wrong[0][0], wrong[0][1], rolls_tested(wrong[0][0])))
    tot = sum(r[1] for r in rows)
    print('rollcheck: %s (%s, %s): n = 1..%d, %d products per order' % (os.path.basename(path), h['model'], h['romver'], rows[-1][0], tot))
    print('  (int)(n * x), fs = n: %d mismatches; (int)(x * n), fs = x: %d mismatches, in %d n' % (sum(r[2] for r in rows), sum(r[3] for r in rows), len(bad)))
    for r in bad[:20]: print('  n %d: n*x %d, x*n %d, first mismatching r %d' % (r[0], r[2], r[3], r[4]))
    pr = pairs(cs, rec); ex = exceptions(cs, rec)
    print('  exception list: %d entries (fs = n %d, fs = x %d)' % (len(ex), sum(1 for e in ex if e[2] == 0), sum(1 for e in ex if e[2] == 1)))
    for a, b, site, ab, ba, iab, iba, m in pr:
        print('  pair %s: %08X * %08X: a*b %08X, b*a %08X (model %08X; %s)' % (site, a, b, ab, ba, m, 'both as the model' if ab == ba == m else 'DIFFERS from the model'))
    if record:
        if not os.path.basename(path).startswith('hw-'): die('%s is not a hardware result (hw-roll-*.bin): nothing recorded' % path)
        with open(OUT, 'w') as o:
            o.write('# The roll check (scripts/hwfloat/rollcheck.py, docs/PORT.md "Float table"): (int)(rand_unitFloat() * n) on the console\n'
                    '# result, model, romver, case hash, n max, products per order, mismatches fs = n, mismatches fs = x; per n the mismatch\n'
                    '# counts; exc: every mismatch (n, r, order, the console\'s product bits); pair: single products in both orders\n')
            o.write('result %s %s %s %s %d %d %d %d\n' % (os.path.basename(path), h['model'], h['romver'], chash, rows[-1][0], tot, sum(r[2] for r in rows), sum(r[3] for r in rows)))
            for r in bad: o.write('mismatch %d %d %d %d\n' % (r[0], r[2], r[3], r[4]))
            o.write('exclist %d\n' % len(ex))
            for n, r_, order, bits in ex: o.write('exc %d %d %s %08X\n' % (n, r_, 'fs=n' if order == 0 else 'fs=x', bits))
            for a, b, site, ab, ba, iab, iba, m in pr: o.write('pair %08X %08X %08X %08X %08X %s\n' % (a, b, ab, ba, m, site))
        print('  recorded in %s' % OUT)
    return 1 if bad or any(not (x[3] == x[4] == x[7]) for x in pr) else 0

def model(ncases):
    import ee as EEM
    cbin, chash, cs = cases(); stubs = open(os.path.join(D, 'stubs.bin'), 'rb').read()
    ram = bytearray(EEM.RAM_SIZE)
    g = open(os.path.join(D, 'game.bin'), 'rb').read(); q = 8
    for _ in range(struct.unpack_from('<I', g, 4)[0]):
        a, l = struct.unpack_from('<2I', g, q); ram[a:a + l] = g[q + 8:q + 8 + l]; q += 8 + l
    ram[0x01800000:0x01800000 + len(stubs)] = stubs
    e = EEM.EE(ram); e.code_ranges = [(0x100000, 0x358400), (0x01800000, 0x01810000)]; e.max_steps = 10 ** 12
    p = 32 + (struct.unpack_from('<I', cbin, 12)[0] + 15) // 16 * 16; bad = 0
    for i, c in enumerate(cs):
        inl = struct.unpack_from('<I', cbin, p + 8)[0]; inp = cbin[p + 48:p + 48 + inl]; p += (48 + inl + 15) // 16 * 16
        if i >= ncases: continue
        ram[0x01810000:0x01810000 + len(inp)] = inp
        e.call(c['entry'], args=(0x01810000, 0x01820000), sp=0x01FF0000)
        if 'pair' in c['tags']:
            for a, b, site, ab, ba, iab, iba, m in pairs([c], {c['id']: bytes(ram[0x01820000:0x01820000 + c['out_len']])}):
                ok = ab == ba == m; bad += not ok
                print('  %s: %s %08X * %08X: a*b %08X, b*a %08X, model %08X%s' % (c['name'], site, a, b, ab, ba, m, '' if ok else ' DIFFERS'))
            continue
        rec1 = {c['id']: bytes(ram[0x01820000:0x01820000 + c['out_len']])}
        rows = per_n([c], rec1); ex = exceptions([c], rec1)
        if ex: print('  %s: exceptions %s' % (c['name'], ' '.join('%d/%d/%s' % (e[0], e[1], 'fs=n' if e[2] == 0 else 'fs=x') for e in ex[:8])))
        for n, t, a, b, first in rows:
            if t != rolls_tested(n) or a or b: bad += 1; print('  n %d: tested %d (expected %d), mismatches %d %d' % (n, t, rolls_tested(n), a, b))
        print('  %s: n %d..%d as the model (%d products per order)' % (c['name'], rows[0][0], rows[-1][0], sum(r[1] for r in rows)))
    print('rollcheck model: %s' % ('ALL EQUAL' if not bad else '%d differ' % bad)); return 1 if bad else 0

if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['model']: sys.exit(model(int(a[1]) if len(a) > 1 else 2))
    elif a and not a[0].startswith('-'): sys.exit(report(a[0], '--record' in a))
    else: print(__doc__); sys.exit(2)
