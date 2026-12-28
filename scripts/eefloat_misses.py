#!/usr/bin/env python3
"""The float table's misses of a port run, split into gameplay and rendering/other (docs/PORT.md 'Float table').

    python3 -I scripts/eefloat_misses.py MISSFILE BINARY [--top N]

MISSFILE is a PORT_EEFLOAT_MISS file (eefloat.c: a totals line, then `ra op count first last a b` per call site), BINARY the port
executable that wrote it (non-PIE: addr2line names each return address's function). A site is gameplay when its function is
in a gameplay subsystem as the divider census classifies them (scripts/fdivcensus.py GAMEPLAY: actor_, com_, bullet_, ...),
or is one of the census's gameplay functions; everything else (rendering, effects, libraries, unnamed FUN_) is other. A gameplay
site whose original function has no FPU instruction of that kind (e.g. rand_unitFloat: the original divides in the soft
double, gcc narrows it to a float division) is not a hardware operation and is listed apart, not counted.
Prints the gameplay count first (the headline), its sites, then the other count and its busiest sites. Exit 0; 2 on a bad file."""
import os, subprocess, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(R, 'scripts'))
from fdivcensus import GAMEPLAY, load_elf, names
import bisect, json

def fpu_kinds():
    """function name -> the kinds of at-risk FPU operation the original's code has (div: div.s; sqrt: sqrt.s, rsqrt.s;
    mul: mul.s, madd.s, msub.s, mula.s, madda.s, msuba.s), or None when the name is not in the original"""
    word = load_elf(); nm = names()
    starts = sorted(int(x, 16) for x in json.load(open(os.path.join(R, 'build', 'labels.json'))))
    def kinds(name):
        a = next((x for x, n in nm.items() if n == name), None)
        if a is None:
            m = name.startswith('FUN_') and int(name[4:], 16)
            if not m: return None
            a = m
        i = bisect.bisect_right(starts, a); end = starts[i] if i < len(starts) else a + 0x4000
        k = set()
        for p in range(a, end, 4):
            w = word(p)
            if w is None or w >> 26 != 0x11 or (w >> 21) & 31 != 16: continue
            fn = w & 63
            if fn == 3: k.add('div')
            elif fn in (4, 22): k.add('sqrt')
            elif fn in (2, 24, 25, 28, 29, 30, 31): k.add('mul')
        return k
    return kinds

def census_gameplay():
    p = os.path.join(R, 'config', 'fdiv_census.tsv'); out = set()
    if os.path.exists(p):
        for l in open(p):
            f = l.rstrip('\n').split('\t')
            if len(f) > 4 and not l.startswith('#') and f[4] == 'gameplay': out.add(f[2])
    return out

def main(a):
    if len(a) < 2: print(__doc__); return 2
    top = int(a[a.index('--top') + 1]) if '--top' in a else 5
    lines = open(a[0]).read().splitlines()
    if not lines or not lines[0].startswith('# misses'): print('eefloat_misses: %s is not a PORT_EEFLOAT_MISS file' % a[0]); return 2
    hits = lines[0].split('table hits ')[1] if 'table hits ' in lines[0] else '?'
    rows = [l.split() for l in lines[1:] if l.strip()]
    names = subprocess.run(['addr2line', '-f', '-e', a[1]] + [r[0] for r in rows], capture_output=True, text=True).stdout.splitlines()[0::2] if rows else []
    gp = census_gameplay(); G, O, N = [], [], []; kinds = fpu_kinds(); kc = {}
    for r, fn in zip(rows, names):
        x = (int(r[2]), fn, r[1], r[3], r[4], ' '.join(r[5:7]) or '?')
        if not (fn.startswith(GAMEPLAY) or fn in gp): O.append(x); continue
        if fn not in kc: kc[fn] = kinds(fn)
        (G if kc[fn] is None or r[1] in kc[fn] else N).append(x)
    def agg(xs):
        d = {}
        for n, fn, op, fi, la, ab in xs:
            k = (fn, op); c = d.get(k, [0, fi, la, ab]); c[0] += n; c[1] = min(int(c[1]), int(fi)); c[2] = max(int(c[2]), int(la)); d[k] = c
        return sorted(((c[0], fn, op, c[1], c[2], c[3]) for (fn, op), c in d.items()), reverse=True)
    g, o = agg(G), agg(O)
    print('   float table, gameplay misses: %d at %d sites (table hits %s)' % (sum(x[0] for x in g), len(G), hits))
    for n, fn, op, fi, la, ab in g: print('     %s %s x%d (frames %s-%s; first operands %s)' % (fn, op, n, fi, la, ab))
    if N: print('   (not counted: %d in gameplay functions whose original has no FPU %s: the original computes them another way, e.g. the soft double: %s)'
                % (sum(x[0] for x in N), '/'.join(sorted({x[2] for x in N})), ', '.join(sorted({'%s %s' % (x[1], x[2]) for x in N}))))
    print('   float table, rendering/other misses: %d at %d sites%s' % (sum(x[0] for x in o), len(O), '; busiest: ' + ', '.join('%s %s x%d' % (fn, op, n) for n, fn, op, _, _, _ in o[:top]) if o else ''))
    return 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
