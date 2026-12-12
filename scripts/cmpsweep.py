#!/usr/bin/env python3
"""Comparison-spelling sweep on parked attempts (docs/PRIOR-ART-3.md P3, measured on b198 2026-12-12).

b198 picks the slt destination from the comparison's spelling: `<` / `>=` give `slt(i) $vN` exactly when the emitted branch is
`bnez`, `<=` / `>` always go through `$at`. So `x >= K` and `x > K-1` (or `K <= x`) are the same test with a different
register. The sweep rewrites ONE comparison against an integer literal at a time and scores each variant with objdiff:

    x >= K  ->  x > K-1  |  K <= x          x > K   ->  x >= K+1 |  K < x
    x <= K  ->  x < K+1  |  K >= x          x < K   ->  x <= K-1 |  K > x

K-1 forms are skipped for K == 0 (unsigned semantics). Builds go through scripts/gap.sh (mwccps2.exe) like declsweep.py.

    python3 -I scripts/cmpsweep.py [ADDR ...] [-j N]     (default: every parked/deferred row with a nonmatching/ attempt)

Writes build/cmpsweep/report.tsv (addr, recorded %, attempt %, best %, best variant, comparisons, verdict) and
build/cmpsweep/<unit>/best.c. Verdicts: CMP_MATCH (100%), CMP_GAIN (above the attempt), NONE, NO_CMP (no literal comparison).
"""
import concurrent.futures, importlib.util, os, re, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_s = importlib.util.spec_from_file_location('declsweep', os.path.join(R, 'scripts', 'declsweep.py'))
D = importlib.util.module_from_spec(_s); _s.loader.exec_module(D)
D.OUT = 'build/cmpsweep'
OUT = D.OUT

NUM = r'(?:0x[0-9A-Fa-f]+|\d+)[uUlL]*'
# a comparison operator not part of <<, >>, ->, <<=, >>=; the right operand a bare literal ending the operand
CMP = re.compile(r'(?<![<>=!\-])(<=|>=|<|>)(?![<>=])\s*(%s)(?=\s*(?:\)|&&|\|\||;|\?|,|:))' % NUM)
FLIP = {'<': '>', '>': '<', '<=': '>=', '>=': '<='}


def lit(s):
    t = s.rstrip('uUlL'); return int(t, 16) if t.lower().startswith('0x') else int(t)


def fmt(v, like):
    suf = like[len(like.rstrip('uUlL')):]
    return ('0x%X' % v if like.lower().startswith('0x') else '%d' % v) + suf


LEFT = re.compile(r'((?:[A-Za-z_]\w*|\))(?:\s*(?:\[[^\]]*\]|\.\w+|->\w+))*)\s*$')   # simple left operand: name, member chain, or a ")"


def variants(lines, body_from):
    out = []
    for li in range(body_from, len(lines)):
        line = lines[li]
        if line.lstrip().startswith(('#', '/*', '*', '//')):
            continue
        for m in CMP.finditer(line):
            op, k = m.group(1), m.group(2); K = lit(k)
            alt = {'>=': ('>', K - 1), '>': ('>=', K + 1), '<=': ('<', K + 1), '<': ('<=', K - 1)}[op]
            if alt[1] >= 0:
                out.append(('L%d:%s%s->%s%s' % (li + 1, op, k, alt[0], fmt(alt[1], k)),
                            li, line[:m.start()] + alt[0] + ' ' + fmt(alt[1], k) + line[m.end():]))
            lm = LEFT.search(line[:m.start()])
            if lm and not lm.group(1).startswith(')'):
                a = lm.group(1).strip()
                new = line[:lm.start(1)] + k + ' ' + FLIP[op] + ' ' + a + line[m.end():]
                out.append(('L%d:swap(%s%s%s)' % (li + 1, a, op, k), li, new))
    return out


def probe(row):
    a, unit = row
    src = open(os.path.join(R, 'nonmatching', unit + '.c')).read().split('\n')
    lines = [l + '\n' for l in src]
    fname = 'FUN_%08x' % a
    start = next((i for i, l in enumerate(lines) if re.match(r'^[A-Za-z].*\b%s\s*\(' % fname, l) and not l.rstrip().endswith(';')), 0)
    base, _ = D.build(unit, 'base', lines)
    V = variants(lines, start)
    if not V:
        return a, unit, base, None, '-', 0, 'NO_CMP'
    best, bv, bl = base, '-', None
    for tag, li, new in V:
        L2 = list(lines); L2[li] = new
        p, c = D.build(unit, tag, L2)
        if p is not None and (best is None or p > best + 1e-6):
            best, bv, bl = p, tag, L2
    if bl:
        open(os.path.join(R, OUT, unit, 'best.c'), 'w').write(''.join(bl))
    verdict = 'CMP_MATCH' if best is not None and best >= 100 - 1e-9 and bv != '-' else ('CMP_GAIN' if bv != '-' else 'NONE')
    return a, unit, base, best, bv, len(V), verdict


def main():
    args = sys.argv[1:]; j = 12
    if '-j' in args:
        i = args.index('-j'); j = int(args[i + 1]); del args[i:i + 2]
    if any(x.startswith('-') for x in args):
        sys.exit(__doc__)
    os.chdir(R)
    st = {}
    for l in open('docs/QUEUE.md'):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 9 and c[1].isdigit():
            st[int(c[2], 16)] = c[8]
    want = {int(x, 16) for x in args}
    rows = [(a, 'fun_%08x' % a) for a, s in sorted(st.items())
            if (a in want if want else s in ('parked', 'deferred')) and os.path.exists('nonmatching/fun_%08x.c' % a)]
    import subprocess
    subprocess.run([sys.executable, '-I', 'scripts/gen_target_objs.py'], capture_output=True)
    os.makedirs(OUT, exist_ok=True)
    rec = {int(l.split('\t')[0], 0): l.split('\t')[1].strip() for l in open('config/queue_pct.tsv') if l.strip() and not l.startswith('#')}
    f2 = lambda x: '-' if x is None else '%.2f' % x
    res = []; cnt = {}
    with concurrent.futures.ProcessPoolExecutor(j) as ex:
        for fut in concurrent.futures.as_completed([ex.submit(probe, r) for r in rows]):
            try:
                a, unit, base, best, bv, n, v = fut.result()
            except Exception as e:   # one row's failure must not end the run
                print('error: %s' % e); continue
            cnt[v] = cnt.get(v, 0) + 1
            res.append((a, rec.get(a, '-'), f2(base), f2(best), bv, n, v))
            print('0x%x rec %s attempt %s best %s [%s] %d cmps %s' % (a, rec.get(a, '-'), f2(base), f2(best), bv, n, v), flush=True)
    with open(os.path.join(OUT, 'report.tsv'), 'w') as f:
        f.write('addr\trecorded\tattempt\tbest\tvariant\tcomparisons\tverdict\n')
        for r in sorted(res):
            f.write('0x%x\t%s\t%s\t%s\t%s\t%d\t%s\n' % r)
    print('%d rows: %s' % (len(res), ', '.join('%s %d' % kv for kv in sorted(cnt.items()))))


if __name__ == '__main__':
    main()
