#!/usr/bin/env python3
"""Real-hardware float harness, host side (docs/PORT.md 'Real-hardware float test harness').

    python3 -I scripts/hwfloat/compare.py model [OUT]     run every case of build/hwfloat/cases.bin through ee.py; writes a result
                                                         file in the harness's format (default build/hwfloat/results/eepy.bin) and
                                                         OUT.rules.json (per record: the ee.VU_EDGE rules it met, or why ee.py
                                                         could not run it)
    python3 -I scripts/hwfloat/compare.py A.bin B.bin [--rules R.json] [--show N] [--only PREFIX]
                                                         compare two result files record by record: counts per case group, the
                                                         VU_EDGE rules of the differing records (from R.json, default the eepy
                                                         one), and the first N differences with their inputs

The stubs run identically on the PS2, in PCSX2 and here (the same bytes, the same inputs), so a difference is the arithmetic.
Known limits of ee.py, reported rather than counted: the FPU's FCR31 flag bits are not modelled (only the condition bit 23 is
compared against ee.py), and ops ee.py does not implement (VRSQRT, VITOF, VMAX/VMINI, ...) are 'no model'.
"""
from fractions import Fraction
import json, os, struct, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'mipsdiff'))
import ee as EEM

D = 'build/hwfloat'
STUB_BASE, IN_BASE, OUT_BASE = 0x01800000, 0x01810000, 0x01820000

def die(m): sys.stderr.write('compare.py: %s\n' % m); sys.exit(2)

def load_cases():
    c = open(os.path.join(D, 'cases.bin'), 'rb').read()
    if c[:4] != b'KXHC': die('cases.bin: bad magic')
    ver, n, stubsz = struct.unpack_from('<3I', c, 4)
    stubs = c[32:32 + stubsz]
    p = 32 + (stubsz + 15) // 16 * 16
    meta = json.load(open(os.path.join(D, 'cases.json')))
    out = []
    for i in range(n):
        cid, entry, inl, outl = struct.unpack_from('<4I', c, p)
        inp = c[p + 48:p + 48 + inl]
        m = meta[i]; assert m['id'] == cid and m['entry'] == entry
        out.append(dict(m, inp=inp)); p += (48 + inl + 15) // 16 * 16
    return c[4:12], c[16:32], stubs, out

def game_ranges():
    g = open(os.path.join(D, 'game.bin'), 'rb').read(); n = struct.unpack_from('<I', g, 4)[0]; p = 8; out = []
    for _ in range(n):
        a, l = struct.unpack_from('<2I', g, p); out.append((a, g[p + 8:p + 8 + l])); p += 8 + l
    return out

def read_result(path):
    b = open(path, 'rb').read()
    if b[:4] != b'KXHR': die('%s: not a harness result' % path)
    h = dict(version=b[4], cases_ver=struct.unpack_from('<I', b, 8)[0], ncases=struct.unpack_from('<I', b, 12)[0],
             hash=b[16:32].hex(), model=b[32:48].rstrip(b'\0').decode(errors='replace'), romver=b[48:64].rstrip(b'\0').decode(errors='replace'))
    recs = {}; p = 64
    while p + 16 <= len(b):
        cid, outl, st, _ = struct.unpack_from('<4I', b, p)
        recs[cid] = (st, b[p + 16:p + 16 + outl]); p += 16 + (outl + 15) // 16 * 16
    return h, recs

# ---------------------------------------------------------------- Python models (ee.py's float functions, operation by operation)
def _cvt(i): return EEM.q2f(Fraction(i))
def _mul(a, b): return EEM.q2f(EEM.f2q(a) * EEM.f2q(b), (a ^ b) >> 31)
def _div(a, b):
    neg = (a ^ b) >> 31
    return ((0x80000000 if neg else 0) | EEM.FLT_MAX) if EEM.f2q(b) == 0 else EEM.q2f(EEM.f2q(a) / EEM.f2q(b), neg)
RU = []; _E = []
def _table():
    import eetable
    return eetable.table()
def _tdiv(a, b):
    """div.s as ee.py does it: the float table first (docs/PORT.md 'Float table'), then the model"""
    r = _table().lookup_div(a, b) if _table() else None
    return _div(a, b) if r is None else r
def _tmul(a, b):
    r = _table().lookup_mul(a, b) if _table() else None
    return _mul(a, b) if r is None else r
def _dmg(inp, n):
    """gen.py dmg_stub: q, f, fq, gfq, then the console's mismatch count against the exact floor; ee.py's product is the
    truncated exact product, whose truncation is that floor, so the model's count is 0"""
    out = b''; H = 0x42C80000
    for k in range(n):
        t, c, g, _ = struct.unpack_from('<4I', inp, 16 + 16 * k)
        q = _tdiv(_cvt(t - (1 << 32) if t >> 31 else t), H)
        f = 0x3F800000 if c >> 31 else _tdiv(_cvt(c), H)
        fq = _tmul(f, q); gfq = _tmul(g, fq)
        out += struct.pack('<5I', q, f, fq, gfq, 0) + b'\0' * (4 * 11)
        ru = {}                                     # the rules the record meets, as ee.py counts them (div_round, mul_low)
        T = _table()
        for x, y in ((t - (1 << 32) if t >> 31 else t, 100),) + (() if c >> 31 else ((c, 100),)):
            if T and T.lookup_div(_cvt(x), H) is not None: ru['hw_table'] = ru.get('hw_table', 0) + 1
            elif Fraction(x, y) != EEM.f2q(_div(_cvt(x), H)): ru['div_round'] = ru.get('div_round', 0) + 1
        e = _E[0] if _E else _E.append(EEM.EE(bytearray(0x1000), bytearray(EEM.SPR_SIZE))) or _E[0]
        e.vu_edge = {}; [e._mulchk(a, b) if not (T and T.lookup_mul(a, b) is not None) else e._edge('hw_table') for a, b in ((f, q), (g, fq))]
        [e._mulchk(a, b) for a, b in tuple((_cvt(s1), gfq) for s1 in range(1, 400))]
        ru.update(e.vu_edge)
        RU.append({'rules': ru})
    return out
PYMODEL = {'damage': _dmg}   # by case tag

# ---------------------------------------------------------------- ee.py run
def model(outp, quiet=False):
    ver, chash, stubs, cs = load_cases()
    ram = bytearray(EEM.RAM_SIZE)
    for a, data in game_ranges(): ram[a:a + len(data)] = data
    ram[STUB_BASE:STUB_BASE + len(stubs)] = stubs
    # one EE for the whole run: registers and VU0/FPU state carry from record to record and case to case, as on the PS2
    # (a stub loads what it reads, but flags and untouched registers persist); only gpr, the step count and the rule counts reset
    e = EEM.EE(ram); e.code_ranges = [(0x100000, 0x358400), (STUB_BASE, IN_BASE)]; e.max_steps = 20_000_000
    def run(entry, inp, outl):
        ram[IN_BASE:IN_BASE + len(inp)] = inp
        ram[OUT_BASE:OUT_BASE + outl] = b'\xCD' * outl
        e.gpr[:] = [0] * 32; e.gprh[:] = [0] * 32; e.steps = 0; e.vu_edge.clear()   # in place: decoded instructions hold these lists
        e.call(entry, args=(IN_BASE, OUT_BASE), sp=0x01FF0000)
        return bytes(ram[OUT_BASE:OUT_BASE + outl]), {k: v for k, v in e.vu_edge.items() if v}
    res = bytearray(64); res[:4] = b'KXHR'; res[4] = 1; res[8:16] = ver; res[16:32] = chash
    res[32:48] = b'ee.py'.ljust(16, b'\0'); res[48:64] = b'model'.ljust(16, b'\0')
    rules = {}
    for c in cs:
        n, rec, sweep = c['n'], c['rec'], 'sweep' in c['tags']
        rr = []
        if sweep or 'batch' in c['tags']:           # one run (sweep: the status flag is cumulative; batch: speed); rules for the whole case
            try: out, ru = run(c['entry'], c['inp'], c['out_len']); rr = [{'rules': ru}]
            except (EEM.Unsupported, EEM.Hardware, EEM.Fault, EEM.Timeout) as x: out = b'\xCD' * c['out_len']; rr = [{'nomodel': str(x)}]
        elif 'pymodel' in c['tags']:                # too many steps for the interpreter: ee.py's float functions directly (PYMODEL),
            del RU[:]; out = PYMODEL[next(t for t in c['tags'] if t in PYMODEL)](c['inp'], n); rr = list(RU)   # and the stub itself on its first records as a check
            for k in range(min(3, n)):
                size = (len(c['inp']) - 16) // n
                one = struct.pack('<I', 1) + c['inp'][4:16] + c['inp'][16 + k * size:16 + (k + 1) * size]
                o, ru = run(c['entry'], one, rec)
                if set(rr[k]['rules']) != set(ru) - {'fcr31_flags'}: die('%s record %d: the Python model meets rules %s, the stub run in ee.py %s' % (c['name'], k, sorted(rr[k]['rules']), sorted(ru)))
                if o != out[k * rec:(k + 1) * rec]: die('%s record %d: the Python model and the stub run in ee.py differ:\n  py %s\n  ee %s' % (c['name'], k, fmt_words(out[k * rec:(k + 1) * rec]), fmt_words(o)))
        else:                                       # record by record (n = 1), so each record has its own rules
            out = b''; head = c['inp'][4:16]; size = (len(c['inp']) - 16) // n
            for k in range(n):
                one = struct.pack('<I', 1) + head + c['inp'][16 + k * size:16 + (k + 1) * size]
                try: o, ru = run(c['entry'], one, rec); rr.append({'rules': ru})
                except (EEM.Unsupported, EEM.Hardware, EEM.Fault, EEM.Timeout) as x: o = b'\xCD' * rec; rr.append({'nomodel': str(x)})
                out += o
        rules[c['id']] = rr
        res += struct.pack('<4I', c['id'], len(out), 0, 0) + out + b'\0' * (-len(out) % 16)
        nm = sum(1 for r in rr if 'nomodel' in r)
        quiet or sys.stderr.write('  %-34s %5d records%s\n' % (c['name'], n, ', %d no model (%s)' % (nm, next(r['nomodel'] for r in rr if 'nomodel' in r)[:70]) if nm else ''))
    os.makedirs(os.path.dirname(outp) or '.', exist_ok=True)
    open(outp, 'wb').write(res)
    json.dump(rules, open(outp + '.rules.json', 'w'))
    quiet or print('compare.py: ee.py result %s (%d cases), rules %s.rules.json' % (outp, len(cs), outp))

# ---------------------------------------------------------------- comparison
def fmt_words(b): return ' '.join('%08X' % w for w in struct.unpack('<%dI' % (len(b) // 4), b[:len(b) // 4 * 4]))

def compare(a, b, rules_path, show, only=None, quiet=False, result=None):
    out = (lambda *x, **k: None) if quiet else print
    ver, chash, stubs, cs = load_cases()
    ha, ra = read_result(a); hb, rb = read_result(b)
    for h, p in ((ha, a), (hb, b)):
        if h['hash'] != chash.hex(): die('%s was made from another cases.bin (hash %s, current %s): rebuild or regenerate' % (p, h['hash'], chash.hex()))
    rules = json.load(open(rules_path)) if rules_path and os.path.exists(rules_path) else {}
    eepy = 'ee.py' in (ha['model'], hb['model'])
    out('A: %s (%s, ROMVER %s)\nB: %s (%s, ROMVER %s)' % (a, ha['model'], ha['romver'], b, hb['model'], hb['romver']))
    groups = {}; examples = []; rulecount = {}
    for c in cs:
        g = c['name'].rsplit('.', 1)[0]
        if only and not g.startswith(only): continue
        G = groups.setdefault(g, [0, 0, 0, 0])   # records, same, differ, no model
        if c['id'] not in ra or c['id'] not in rb: G[3] += c['n']; continue
        oa, ob = ra[c['id']][1], rb[c['id']][1]
        sweep = 'sweep' in c['tags']; rec = c['rec']; n = c['n']
        rr = rules.get(str(c['id']), [])
        size = (len(c['inp']) - 16) // n
        for k in range(n):
            x, y = oa[k * rec:(k + 1) * rec], ob[k * rec:(k + 1) * rec]
            info = rr[0] if (sweep or 'batch' in c['tags']) and rr else (rr[k] if k < len(rr) else {})
            G[0] += 1
            if eepy and 'nomodel' in info: G[3] += 1; continue
            if eepy and 'fpu' in c['tags']:          # FCR31: only the condition bit is modelled by ee.py
                x = x[:4] + struct.pack('<I', struct.unpack_from('<I', x, 4)[0] & 0x00800000)
                y = y[:4] + struct.pack('<I', struct.unpack_from('<I', y, 4)[0] & 0x00800000)
            if x == y: G[1] += 1; continue
            G[2] += 1
            for r in (info.get('rules') or {'(none)': 1}): rulecount.setdefault(g, {}).setdefault(r, 0); rulecount[g][r] += 1
            if len(examples) < show: examples.append((c['name'], k, c['inp'][16 + k * size:16 + (k + 1) * size], x, y, sorted(info.get('rules', {}))))
        if sweep:                                    # the cumulative status word after the records
            G[0] += 1
            if oa[n * rec:n * rec + 4] == ob[n * rec:n * rec + 4]: G[1] += 1
            else: G[2] += 1
    out('\n%-30s %8s %8s %8s %8s' % ('group', 'records', 'same', 'differ', 'no model'))
    for g, (t, s, d, nm) in groups.items():
        out('%-30s %8d %8d %8d %8d%s' % (g, t, s, d, nm, '   rules of the differing: ' + ', '.join('%s %d' % kv for kv in sorted(rulecount[g].items())) if g in rulecount else ''))
    tot = [sum(v[i] for v in groups.values()) for i in range(4)]
    out('%-30s %8d %8d %8d %8d' % ('total', *tot))
    for name, k, inp, x, y, ru in examples:
        out('\n%s record %d  rules %s\n  in  %s\n  A   %s\n  B   %s' % (name, k, ','.join(ru) or '-', fmt_words(inp), fmt_words(x), fmt_words(y)))
    if result is not None: result.update(groups)
    return 1 if tot[2] else 0

def main(argv):
    if not argv or argv[0].startswith('-'): die(__doc__)
    if argv[0] == 'model': return model(argv[1] if len(argv) > 1 else os.path.join(D, 'results', 'eepy.bin')) or 0
    if len(argv) < 2: die(__doc__)
    rules = os.path.join(D, 'results', 'eepy.bin.rules.json'); show = 12; only = None
    if '--only' in argv: only = argv[argv.index('--only') + 1]
    if '--rules' in argv: rules = argv[argv.index('--rules') + 1]
    if '--show' in argv: show = int(argv[argv.index('--show') + 1])
    return compare(argv[0], argv[1], rules, show, only)

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
