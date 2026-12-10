"""Rescore every parked/deferred row's saved attempt against the current headers and tools, next to its recorded best %.
  python3 -I scripts/parked_rescore.py [--no-build] [--order]
1. Compiles each nonmatching/<unit>.c of a parked or deferred queue row through scripts/check_nonmatching.py (gap.sh: same pipeline as the
   build, size floor and pads included; objects in build/nmcheck/) unless --no-build.
2. objdiff-cli of that object against build/target/<unit>.o: the unit's % now (its functions weighted by size) (the metric `fn.py check` reports and agents record).
3. When build/optsweep/parked_sweep.tsv is newer than the attempt objects' run (optsweep.py --parked), the best single-pragma variant's
   object is scored the same way (pragma %).
4. Writes build/rescore/parked_rescore.tsv (addr, status, recorded %, now %, pragma variant, pragma %, new best %, improved) and prints the
   improved rows (new best > recorded %, both rounded to 0.1) by new best %.
--order writes config/parked_order.txt for the next parked phase: the improved rows by new best %, with the `only` line, so `fn.py peek
--tier parked` takes only those (rows that did not improve wait for a later phase), and revives improved deferred rows (fn.py revive).
Read-only otherwise (build/ only)."""
import csv, json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
if any(a not in ('--no-build', '--order') for a in sys.argv[1:]): sys.exit(__doc__)
PY = sys.executable; OUT = 'build/rescore'; os.makedirs(OUT, exist_ok=True)

Q = {}
for l in open('docs/QUEUE.md'):
    c = [x.strip() for x in l.split('|')]
    if len(c) > 9 and c[1].isdigit(): Q[int(c[2], 16)] = c[8]
P = {int(l.split('\t')[0], 0): float(l.split('\t')[1]) for l in open('config/queue_pct.tsv') if l.strip() and not l.startswith('#')}
SYMS = {}
for l in open('config/symbol_addrs.txt'):
    m = re.match(r'(\w+) = (0x[0-9A-Fa-f]+);', l)
    if m and not m.group(1).startswith(('g_', 'D_')): SYMS.setdefault(int(m.group(2), 16), m.group(1))
rows = [(a, st, 'fun_%08x' % a) for a, st in sorted(Q.items()) if st in ('parked', 'deferred') and os.path.exists('nonmatching/fun_%08x.c' % a)]
print('%d parked/deferred rows with a saved attempt' % len(rows), flush=True)

if '--no-build' not in sys.argv:
    r = subprocess.run([PY, '-I', 'scripts/check_nonmatching.py'] + [u for _, _, u in rows], capture_output=True, text=True)
    print(r.stdout.strip().split('\n')[-1], flush=True)
subprocess.run([PY, '-I', 'scripts/gen_target_objs.py'], capture_output=True)

def pct(obj, unit, addr):
    t = 'build/target/%s.o' % unit
    if not (os.path.exists(obj) and os.path.exists(t)): return None
    d = subprocess.run(['tools/bin/objdiff-cli', 'diff', '-1', t, '-2', obj, '-o', '-', '--format', 'json'], capture_output=True, text=True)
    if d.returncode: return None
    # every function of the unit, weighted by size (a unit can start with a thunk: 0x30E8C0 is 16 bytes, its body 0x30E8D0 4256)
    j = json.loads(d.stdout); F = [s for s in j['left']['symbols'] if s.get('kind') == 'SYMBOL_FUNCTION' and int(s.get('size') or 0)]
    if not F or any(s.get('match_percent') is None for s in F): return None
    return sum(s['match_percent'] * int(s['size']) for s in F) / sum(int(s['size']) for s in F)

SW = {}
sweep = 'build/optsweep/parked_sweep.tsv'
if os.path.exists(sweep):
    for r in csv.DictReader(open(sweep), delimiter='\t'):
        if r['best_variant'] not in ('base', '') and r['best_diff'] not in ('None', ''): SW[int(r['addr'], 16)] = r['best_variant']
def vobj(unit, tag): return 'build/optsweep/%s/%s/%s.o' % (unit, re.sub(r'[^A-Za-z0-9]+', '_', tag), unit)

def one(row):
    a, st, u = row
    now = pct('build/nmcheck/%s.o' % u, u, a)
    tag = SW.get(a); pp = pct(vobj(u, tag), u, a) if tag else None
    return a, st, u, P.get(a), now, tag, pp
with ThreadPoolExecutor(8) as ex: res = list(ex.map(one, rows))

out, imp = [], []
for a, st, u, rec, now, tag, pp in res:
    best = max([x for x in (now, pp) if x is not None], default=None)
    better = best is not None and round(best, 1) > round(rec if rec is not None else -1, 1)
    out.append((a, st, rec, now, tag, pp, best, better))
    if better: imp.append((a, st, rec, now, tag, pp, best))
f2 = lambda x: '-' if x is None else '%.1f' % x
def variant_note(tag, p):   # how to apply the winning optsweep.py --parked variant in the source
    if tag.startswith('optimization_level'):
        n = tag.split()[1]
        return ('with `#pragma optimization_level %s` just before the function and `#pragma optimization_level reset` right after it, it scores %s%% '
                '(optsweep.py --parked): try it, and if it matches, keep the pair (it is per function; level 4 is not the same as -O4,p)' % (n, p))
    if tag == '-char unsigned':
        return ('compiled with -char unsigned it scores %s%% (optsweep.py --parked): plain char behaves as unsigned here; the build has no per-unit '
                'flags, so write `unsigned char` for the function\'s plain `char` variables, casts and pointers instead' % p)
    return ('with `#pragma %s` at the top of the file it scores %s%% (optsweep.py --parked): try it, and if it matches, keep it (push/pop around '
            'the function if the unit is merged later)' % (tag, p))
with open(OUT + '/parked_rescore.tsv', 'w') as f:
    f.write('addr\tstatus\trecorded_pct\tnow_pct\tpragma_variant\tpragma_pct\tnew_best\timproved\n')
    for a, st, rec, now, tag, pp, best, better in out:
        f.write('0x%x\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n' % (a, st, f2(rec), f2(now), tag or '-', f2(pp), f2(best), 'yes' if better else 'no'))
imp.sort(key=lambda x: (-x[6], x[0]))
miss = sum(1 for x in out if x[3] is None)
print('%s: %d rows, %d improved since their recorded best, %d no longer than recorded or equal, %d not scored' % (
    OUT + '/parked_rescore.tsv', len(out), len(imp), len(out) - len(imp) - miss, miss))
for a, st, rec, now, tag, pp, best in imp:
    print('  0x%06X %-8s recorded %5s  now %5s  %s' % (a, st, f2(rec), f2(now), ('pragma %s %s' % (tag, f2(pp))) if tag else ''))
if '--order' in sys.argv:
    with open('config/parked_order.txt', 'w') as f:
        f.write('# parked phase pick order (fn.py peek --tier parked takes listed rows first, in this order). Written by scripts/parked_rescore.py --order\n'
                '# on %s: rows whose saved attempt (or its best single-pragma variant, optsweep.py --parked) now scores above the recorded best %%,\n'
                '# by the new best %%. `only`: unlisted rows are not picked this phase (they wait for a later one).\nonly\n' % __import__('datetime').date.today().isoformat())
        for a, st, rec, now, tag, pp, best in imp:
            why = 'rescore %s: the saved attempt scores %s%% now (recorded %s%%)' % (__import__('datetime').date.today().isoformat(), f2(now), f2(rec))
            if pp is not None and pp > (now or 0): why += '; ' + variant_note(tag, f2(pp))
            f.write('0x%x\t%s\twas %s\t%s\n' % (a, f2(best), f2(rec), why))
    rv = [a for a, st, *_ in imp if st == 'deferred']   # the parked tier picks parked rows only: an improved deferred row is revived
    for a in rv: subprocess.run([PY, '-I', 'scripts/fn.py', 'revive', '0x%x' % a], capture_output=True)
    print('config/parked_order.txt: %d rows, only; %d deferred rows revived (fn.py revive)' % (len(imp), len(rv)))
