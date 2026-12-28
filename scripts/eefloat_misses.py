#!/usr/bin/env python3
"""The float table's misses of a port run, split into gameplay and rendering/other (docs/PORT.md 'Float table').

    python3 -I scripts/eefloat_misses.py MISSFILE BINARY [--top N]

MISSFILE is a PORT_EEFLOAT_MISS file (eefloat.c: a totals line, then `ra op count first last a b` per call site), BINARY the port
executable that wrote it (non-PIE: addr2line names each return address's function). A site is gameplay when its function is
in a gameplay subsystem as the divider census classifies them (scripts/fdivcensus.py GAMEPLAY: actor_, com_, bullet_, ...),
or is one of the census's gameplay functions; everything else (rendering, effects, libraries, unnamed FUN_) is other. A gameplay
site whose original function has no FPU instruction of that kind (e.g. rand_unitFloat: the original divides in the soft
double, gcc narrows it to a float division) is not a hardware operation and is listed apart, not counted. For a product, gcc
may hand the operands over in either order; the original's order (fs, ft) is worked out from the original function's product
instructions (operand_order), and the site counts the products at risk in that order (eefloat.c logs both counts); a site
whose order is not decided counts the products at risk in either order. A site whose at-risk products are all rolls (an
integer n <= ROLL_N times a rand_unitFloat output, eefloat.c roll_shaped) and whose original product goes straight to
cvt.w.s (int_only) is covered by the console's roll check (config/eefloat_rolls.txt with its full exception list, which
ee.py and eefloat.c apply) when its original order is fs = n.
Prints the gameplay count first (the headline), its sites, then the other count and its busiest sites. Exit 0; 2 on a bad file."""
import os, subprocess, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(R, 'scripts'))
from fdivcensus import GAMEPLAY, load_elf, names, trace_f
import bisect, json
sys.path.insert(0, os.path.join(R, 'scripts', 'mipsdiff'))
from eetable import integral

MULFN = (2, 24, 25, 28, 29, 30, 31)     # mul.s, mula.s, madda.s, madd.s, msub.s, msuba? (fn 31), the fs * ft forms

def operand_order(word, lo, hi, a, b):
    """which of the port's operands (a, b) was the original's fs: 'call' (a), 'reversed' (b) or None (not decided). Every
    product instruction of the original function [lo, hi) has its fs and ft traced (scripts/fdivcensus.py: a constant, an
    integer converted by cvt.s.w, or a float); an instruction decides when exactly one of the two mappings fits it (a constant
    must have the same bits, an integer operand an integral value, a float anything) and the mapping says something (it ties
    a constant or an integer to one side). The site's order is the decided one when every deciding instruction agrees"""
    def fits(k, x):
        if k[0] == 'const': return k[1] == x
        if k[0] == 'int': return integral(x, -(1 << 31), 1 << 31) is not None
        return True
    seen = set()
    for p in range(lo, hi, 4):
        w = word(p)
        if w is None or w >> 26 != 0x11 or (w >> 21) & 31 != 16 or (w & 63) not in MULFN: continue
        kfs, kft = trace_f(word, p, (w >> 11) & 31, lo), trace_f(word, p, (w >> 16) & 31, lo)
        if kfs[0] == 'float' and kft[0] == 'float': continue          # says nothing
        c, r = fits(kfs, a) and fits(kft, b), fits(kfs, b) and fits(kft, a)
        if c != r: seen.add('call' if c else 'reversed')
    return seen.pop() if len(seen) == 1 else None

def fpu_kinds():
    """function name -> the kinds of at-risk FPU operation the original's code has (div: div.s; sqrt: sqrt.s, rsqrt.s;
    mul: mul.s, madd.s, msub.s, mula.s, madda.s, msuba.s), or None when the name is not in the original"""
    word = load_elf(); nm = names()
    starts = sorted(int(x, 16) for x in json.load(open(os.path.join(R, 'build', 'labels.json'))))
    def span(name):
        a = next((x for x, n in nm.items() if n == name), None)
        if a is None:
            m = name.startswith('FUN_') and int(name[4:], 16)
            if not m: return None
            a = m
        i = bisect.bisect_right(starts, a); return a, (starts[i] if i < len(starts) else a + 0x4000)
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
    kinds.span = span; kinds.word = word
    return kinds

def int_only(word, lo, hi, a, b):
    """whether every mul.s of the original function [lo, hi) whose operands fit (a, b) in some order feeds its result straight
    to cvt.w.s (the first instruction after it that reads the result register converts it to an integer, or CodeWarrior's
    unsigned conversion around it), and there is one"""
    def fits(k, x):
        if k[0] == 'const': return k[1] == x
        if k[0] == 'int': return integral(x, -(1 << 31), 1 << 31) is not None
        return True
    found = 0
    for p in range(lo, hi, 4):
        w = word(p)
        if w is None or w >> 26 != 0x11 or (w >> 21) & 31 != 16 or w & 63 != 2: continue
        fs, ft, fd = (w >> 11) & 31, (w >> 16) & 31, (w >> 6) & 31
        kfs, kft = trace_f(word, p, fs, lo), trace_f(word, p, ft, lo)
        if not (fits(kfs, a) and fits(kft, b) or fits(kfs, b) and fits(kft, a)) or kfs[0] == kft[0] == 'float': continue
        found += 1; ok = False
        for q in range(p + 4, min(hi, p + 4 * 12), 4):
            v = word(q)
            if v is None: break
            if v >> 26 == 0x11:
                rs, vfs, vft, vfn = (v >> 21) & 31, (v >> 11) & 31, (v >> 16) & 31, v & 63
                if rs == 16 and vfn == 36 and vfs == fd: ok = True; break                 # cvt.w.s ?, fd
                # CodeWarrior's unsigned conversion: c.le.s 2^31, fd; bc1tl; sub.s ?, fd, 2^31 (only for fd >= 2^31: never
                # a roll, n <= ROLL_N times x < 1); then cvt.w.s ?, fd
                other = vft if vfs == fd else vfs
                if rs == 16 and (vfn >= 48 or vfn == 1) and fd in (vfs, vft) and trace_f(word, q, other, lo) == ('const', 0x4F000000): continue
                if rs == 8: continue                                                        # bc1t/bc1f/bc1tl/bc1fl
                if rs in (16, 20) and (vfs == fd or (rs == 16 and vft == fd and vfn < 32)): break   # another reader
                if rs == 4 and vfs == fd: break                                             # mtc1 overwrites it
            if v >> 26 == 0x39 and (v >> 16) & 31 == fd: break                              # swc1 fd: stored as a float
        if not ok: return False
    return found > 0

def roll_record():
    """config/eefloat_rolls.txt: (mismatches fs = n, mismatches fs = x) of the console's roll check, or None (none recorded)"""
    p = os.environ.get('EEFLOAT_ROLLS', os.path.join(R, 'config', 'eefloat_rolls.txt'))   # EEFLOAT_ROLLS: tests
    if not os.path.exists(p): return None
    for l in open(p):
        f = l.split()
        if f and f[0] == 'result': return int(f[7]), int(f[8])
    return None

def pair_record():
    """config/eefloat_rolls.txt's measured pairs: {(a, b): (a*b, b*a, model)} (the roll suite's r.pair case)"""
    p = os.environ.get('EEFLOAT_ROLLS', os.path.join(R, 'config', 'eefloat_rolls.txt')); out = {}
    if os.path.exists(p):
        for l in open(p):
            f = l.split()
            if f and f[0] == 'pair': out[(int(f[1], 16), int(f[2], 16))] = tuple(int(x, 16) for x in f[3:6])
    return out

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
    gp = census_gameplay(); G, O, N, Z, C, P = [], [], [], [], [], []; kinds = fpu_kinds(); kc = {}
    for r, fn in zip(rows, names):
        x = (int(r[2]), fn, r[1], r[3], r[4], ' '.join(r[5:7]) or '?')
        if not (fn.startswith(GAMEPLAY) or fn in gp): O.append(x); continue
        if fn not in kc: kc[fn] = kinds(fn)
        if kc[fn] is not None and r[1] not in kc[fn]: N.append(x); continue
        if r[1] == 'mul' and len(r) >= 9:
            sp = kinds.span(fn); o = sp and operand_order(kinds.word, sp[0], sp[1], int(r[5], 16), int(r[6], 16))
            n = int(r[7]) if o == 'call' else int(r[8]) if o == 'reversed' else int(r[2])
            x = (n, fn, r[1], r[3], r[4], x[5] + ('; original order: %s' % ('fs = first' if o == 'call' else 'fs = second') if o else '; order not decided: either'))
            if n == 0: Z.append((int(r[2]),) + x[1:]); continue
            if len(r) >= 10 and int(r[9]) == int(r[2]) and sp and int_only(kinds.word, sp[0], sp[1], int(r[5], 16), int(r[6], 16)):
                # every at-risk product of the site is a roll, (int)(n * x) in the original: the console's roll check decides
                # the console's roll check with its full exception list: the port returns the console's product for every
                # listed (n, r), so a roll converted straight to int is exact; fs = n is the list the port applies
                import eetable
                rl = eetable.rolls(); fsn = o == 'call' and integral(int(r[5], 16), 1, 1 << 31) is not None or o == 'reversed' and integral(int(r[6], 16), 1, 1 << 31) is not None
                if rl and fsn: C.append(x); continue
                x = x[:5] + (x[5] + ('; a roll: %s' % ('no console roll record with its exception list yet' if not rl else 'fs = rand, the port applies the fs = n list only')),)
        if r[1] == 'mul' and int(r[2]) == 1 and len(r) >= 7:
            # one at-risk product (its operands logged): a pair the roll suite measured in both orders settles it
            a_, b_ = int(r[5], 16), int(r[6], 16); pr = pair_record(); v = pr.get((a_, b_)) or pr.get((b_, a_))
            if v and v[0] == v[1] == v[2]: P.append(x); continue
            if not v: x = x[:5] + (x[5] + '; not in the roll suite\'s pairs' + ('' if pr else ' (no console record yet)'),)
        G.append(x)
    def agg(xs):
        d = {}
        for n, fn, op, fi, la, ab in xs:
            k = (fn, op); c = d.get(k, [0, fi, la, ab]); c[0] += n; c[1] = min(int(c[1]), int(fi)); c[2] = max(int(c[2]), int(la)); d[k] = c
        return sorted(((c[0], fn, op, c[1], c[2], c[3]) for (fn, op), c in d.items()), reverse=True)
    g, o = agg(G), agg(O)
    print('   float table, gameplay misses: %d at %d sites (table hits %s)' % (sum(x[0] for x in g), len(G), hits))
    for n, fn, op, fi, la, ab in g: print('     %s %s x%d (frames %s-%s; first operands %s)' % (fn, op, n, fi, la, ab))
    if C: print('   (covered by the console\'s roll check and its exceptions, config/eefloat_rolls.txt: %d roll products (int)(n * rand) at %s)'
                % (sum(x[0] for x in C), ', '.join(sorted({x[1] for x in C}))))
    if P: print('   (measured on the console in both orders, as the model: %s)' % ', '.join('%s %s (%s)' % (x[1], x[2], x[5].split(';')[0]) for x in P))
    if Z: print('   (not counted: %d products at risk only in the other operand order than the original\'s: %s)'
                % (sum(x[0] for x in Z), ', '.join(sorted({x[1] for x in Z}))))
    if N: print('   (not counted: %d in gameplay functions whose original has no FPU %s: the original computes them another way, e.g. the soft double: %s)'
                % (sum(x[0] for x in N), '/'.join(sorted({x[2] for x in N})), ', '.join(sorted({'%s %s' % (x[1], x[2]) for x in N}))))
    print('   float table, rendering/other misses: %d at %d sites%s' % (sum(x[0] for x in o), len(O), '; busiest: ' + ', '.join('%s %s x%d' % (fn, op, n) for n, fn, op, _, _, _ in o[:top]) if o else ''))
    return 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
