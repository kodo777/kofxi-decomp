"""Sweep optimisation levels / single optimiser switches over nonmatching/<unit>.c against the original bytes.
Variants: -On[,p|,s] on the command line (n=0..4); project flags (-O4,p) plus `#pragma optimization_level n`; project flags plus a single
`#pragma opt_<x> off` (and with -O3 / -O2 as the base). A variant counts as MATCH when every unmasked word is identical.
Usage: python3 -I scripts/optsweep.py ADDR[,ADDR...] [--pairs]   (size from the queue; compiles with b198; scratch in build/optsweep/, nothing tracked)

Pragma check and parked sweep (2026-11-25). CodeWarrior ignores an unknown `#pragma` silently (a made-up name gives a byte-identical
object), so a pragma name only counts once it is shown to change code:
  --verify [N]   compile N (default 60) matched src/ units, spread by size, with -O4,p plus each candidate pragma (every boolean pragma name
                 found in mwccps2.exe, each `on` and `off`) and compare the objects with the plain -O4,p build. Writes
                 build/optsweep/pragma_effect.tsv (pragma, setting, units changed, units compiled, example unit); a setting that changes
                 nothing on any unit is either the default or not a real pragma, and --parked does not use it.
  --parked       every parked/deferred queue row with a nonmatching/ attempt: -O4,p alone, then -O4,p plus each effective single pragma
                 setting (from pragma_effect.tsv; run --verify first), `#pragma optimization_level 0..4` before the function with `reset`
                 after it, and `-char unsigned` (2026-12-10). Writes build/optsweep/parked_sweep.tsv (addr, status, group, base
                 differing words, best variant, its differing words, every improving variant) and prints the improved rows, grouped by
                 pragma and by address range (neighbours sharing a pragma = file-boundary evidence: CW pragmas are set per file or pushed
                 around a function). Differing words: relocated fields masked; a length mismatch counts as 9999 + |words|.
  --jobs N       compile threads (default 8)."""
import collections, csv, os, re, struct, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
sys.path.append(os.path.dirname(os.path.abspath(__file__)))
import calibrate as C
CC = 'tools/compilers/mwcps2-3.0.1b198-051011'; R = os.getcwd()
SW = ['common_subs', 'loop_invariants', 'propagation', 'dead_assignments', 'dead_code', 'strength_reduction', 'lifetimes', 'foldconstants',
      'optimizecontrolflow', 'arithtransformation', 'treetransformation', 'rebuildconditionals', 'rebuildlogicals', 'generateconditionalassignments',
      'unroll_loops', 'rotateloops', 'reverseloops', 'removeemptyloops', 'pointer_analysis', 'scalarize', 'decomposeaggregates', 'movepostops',
      'pulloutconstants', 'convertfpconsts', 'propagatemultiplydivideassignments', 'repositioncode', 'unpromotetypes', 'moveinvariantsinaddressexpr']
# numeric / dump-only pragma names: not on/off switches
NOT_BOOL = {'opt_unroll_count', 'opt_unroll_instr_count', 'opt_full_unroll_limit', 'opt_pointer_analysis_mode', 'opt_alwaysdumpopts', 'opt_dumptypes',
            'optimization_level', 'inline_depth', 'inline_max_auto_size', 'inline_max_size', 'inline_max_total_size', 'sdatathreshold'}
EXTRA = ['peephole', 'schedule', 'no_branch_likely', 'global_optimizer', 'optimize_for_size', 'auto_inline', 'dont_inline', 'always_inline',
         'cse_hard_reg_gpr', 'cse_hard_reg_fpr', 'cse_hard_reg_special', 'readonly_strings', 'float_constants']
JOBS = int(sys.argv[sys.argv.index('--jobs') + 1]) if '--jobs' in sys.argv else 8
OUT = R + '/build/optsweep'

def candidates():
    """Every boolean pragma name in the compiler binary: opt_* plus EXTRA."""
    b = open(CC + '/mwccps2.exe', 'rb').read()
    names = {m.decode() for m in re.findall(rb'(?<![A-Za-z0-9_])(opt_[a-z_]{3,60})\0', b)}
    return sorted(n for n in names | set(EXTRA) if n not in NOT_BOOL)

def queue():
    q = {}
    for l in open('docs/QUEUE.md'):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 9 and c[1].isdigit(): q[int(c[2], 16)] = (c[8], int(c[4]), c[3])
    return q

def size_of(a):
    return queue().get(a, (None, None))[1]

def compile_obj(src_text, o, flags, unit=None):
    """Compile src_text through scripts/gap.sh like the build (fixed environment and path, config/gap_pad.tsv, the size floor and
    config/size_small.txt, all keyed by the source's basename: so the source is written as <dir of o>/<unit>.c when unit is given)."""
    src = os.path.join(os.path.dirname(o), unit + '.c') if unit else o[:-2] + '.c'; open(src, 'w').write(src_text)
    if os.path.exists(o): os.remove(o)
    # some pragma settings send CW into an endless loop (opt_serializeassignments on: 2 of 400 units ran 43 min): a hung compile is a failure
    r = subprocess.run([R + '/scripts/gap.sh', 'mwcps2-3.0.1b198-051011', src, o] + flags + ['-i', R + '/src', '-i', R + '/include'],
                       capture_output=True, env=dict(os.environ, GAP_TIMEOUT=os.environ.get('CC_TIMEOUT', '60')))
    if r.returncode and os.path.exists(o): os.remove(o)
    return os.path.exists(o)

def score(o, addr, size, sym=None):
    """Differing words against the original (relocated fields masked); 9999 + |length difference| words on a length mismatch; None if missing."""
    try: new, rel = C.extract(o, sym or 'FUN_%08x' % addr, size)
    except Exception: return None
    orig = C.original(addr, size)
    while len(orig) > len(new) and orig[-4:] == b'\0\0\0\0': orig = orig[:-4]   # the queue size includes alignment padding after the function
    if len(new) != len(orig): return 9999 + abs(len(new) - len(orig)) // 4
    bad = 0
    for i in range(len(orig) // 4):
        a, = struct.unpack_from('<I', orig, i * 4); b, = struct.unpack_from('<I', new, i * 4)
        if i in rel: m = 0xFC000000 if (a >> 26) in (2, 3) else 0xFFFF0000; a &= m; b &= m
        bad += a != b
    return bad

SYMS = {}
for _l in open('config/symbol_addrs.txt'):   # renamed functions keep their address, not their FUN_ name (as in diffkind.py)
    _m = re.match(r'(\w+) = (0x[0-9A-Fa-f]+);', _l)
    if _m and not _m.group(1).startswith(('g_', 'D_')): SYMS.setdefault(int(_m.group(2), 16), _m.group(1))

# a definition head at column 0 through its closing brace (as scripts/permport.py span())
DEF = r'(?m)^[A-Za-z_][^\n;{=]*?\b(%s)\s*\([^;{]*\)\s*(?:$|(?=\{))'
def fn_span(t, fname):
    m = list(re.finditer(DEF % re.escape(fname), t))
    if len(m) != 1: return None
    i = t.index('{', m[0].end()); depth = 0
    for k in range(i, len(t)):
        depth += (t[k] == '{') - (t[k] == '}')
        if depth == 0: return m[0].start(), k + 1
    return None
# variants beyond the boolean pragmas (2026-12-10, docs/PRIOR-ART.md): a per-function optimisation level and unsigned plain char
def extra_variants():
    v = [('optimization_level %d around the function' % n, ['-O4,p'], ('wrap', '#pragma optimization_level %d\n' % n, '\n#pragma optimization_level reset\n'))
         for n in range(5)]
    return v + [('-char unsigned', ['-O4,p', '-char', 'unsigned'], '')]

def run(job):
    unit, addr, size, tag, flags, pragma = job
    d = '%s/%s' % (OUT, unit); os.makedirs(d, exist_ok=True)
    safe = re.sub(r'[^A-Za-z0-9]+', '_', tag); os.makedirs('%s/%s' % (d, safe), exist_ok=True); o = '%s/%s/%s.o' % (d, safe, unit)
    src = open('%s/nonmatching/%s.c' % (R, unit)).read()
    if 'build/asm_inc' in src: subprocess.run([sys.executable, '-I', R + '/scripts/inc_asm.py', '--src', 'nonmatching/%s.c' % unit], capture_output=True)
    if isinstance(pragma, tuple):   # ('wrap', before, after): around the function's definition only (a merged unit's other functions keep -O4,p)
        sp = fn_span(src, SYMS.get(addr) or 'FUN_%08x' % addr)
        if sp is None: return tag, None
        src = src[:sp[0]] + pragma[1] + src[sp[0]:sp[1]] + pragma[2] + src[sp[1]:]; pragma = ''
    if not compile_obj(pragma + src, o, flags, unit): return tag, None
    return tag, score(o, addr, size, SYMS.get(addr))

def verify(n):
    """Which pragma settings change code at all (on a corpus of matched src/ units)."""
    q = queue(); units = []
    for l in open('config/cfiles.tsv'):
        f = l.rstrip('\n').split('\t')
        if len(f) < 3 or l.startswith(('#', 'name\t')) or not os.path.exists('src/%s.c' % f[0]): continue
        try: a, e = int(f[1], 16), int(f[2], 16)
        except ValueError: continue
        if q.get(a, ('',))[0] == 'matched': units.append((e - a, f[0]))
    units.sort(); step = max(1, len(units) // n); corpus = [u for _, u in units[::step]][:n]
    os.makedirs(OUT + '/verify', exist_ok=True)
    def base(u): o = '%s/verify/%s__base.o' % (OUT, u); return u, (open(o, 'rb').read() if compile_obj(open('src/%s.c' % u).read(), o, ['-O4,p']) else None)
    with ThreadPoolExecutor(JOBS) as ex: ref = dict(ex.map(base, corpus))
    corpus = [u for u in corpus if ref[u] is not None]
    jobs = [(p, s, u) for p in candidates() for s in ('off', 'on') for u in corpus]
    def one(j):
        p, s, u = j; o = '%s/verify/%s__%s_%s.o' % (OUT, u, p, s)
        ok = compile_obj('#pragma %s %s\n' % (p, s) + open('src/%s.c' % u).read(), o, ['-O4,p'])
        return p, s, u, (open(o, 'rb').read() != ref[u]) if ok else None
    with ThreadPoolExecutor(JOBS) as ex: res = list(ex.map(one, jobs))
    eff = collections.defaultdict(list); fails = collections.Counter()
    for p, s, u, ch in res:
        if ch is None: fails[(p, s)] += 1
        elif ch: eff[(p, s)].append(u)
    with open(OUT + '/pragma_effect.tsv', 'w') as f:
        f.write('pragma\tsetting\tchanged\tcompiled\texample\n')
        for p in candidates():
            for s in ('off', 'on'):
                f.write('%s\t%s\t%d\t%d\t%s\n' % (p, s, len(eff[(p, s)]), len(corpus) - fails[(p, s)], (eff[(p, s)] or ['-'])[0]))
    print('%d corpus units; pragma settings that change code (units changed of %d):' % (len(corpus), len(corpus)))
    for (p, s), us in sorted([x for x in eff.items() if x[1]], key=lambda x: -len(x[1])): print('   #pragma %-48s %3d  e.g. %s' % (p + ' ' + s, len(us), us[0]))
    dead = [p for p in candidates() if not eff[(p, 'on')] and not eff[(p, 'off')]]
    print('no effect either way (default-only, or not a real pragma): %d: %s' % (len(dead), ' '.join(dead)))
    if fails: print('compile failures: %s' % dict(fails))

def parked():
    if not os.path.exists(OUT + '/pragma_effect.tsv'): sys.exit('optsweep --parked: run --verify first (build/optsweep/pragma_effect.tsv)')
    eff = [(r['pragma'], r['setting']) for r in csv.DictReader(open(OUT + '/pragma_effect.tsv'), delimiter='\t') if int(r['changed']) > 0]
    grp = {}
    if os.path.exists('docs/PARKED.tsv'):
        for r in csv.DictReader(open('docs/PARKED.tsv'), delimiter='\t'): grp[int(r['addr'], 16)] = r['group']
    if os.path.exists('config/parked_groups.tsv'):
        for l in open('config/parked_groups.tsv'):
            f = l.split()
            if len(f) >= 2 and not l.startswith('#'): grp[int(f[0], 16)] = f[1]
    rows = []
    for a, (st, size, name) in sorted(queue().items()):
        unit = 'fun_%08x' % a
        if st in ('parked', 'deferred') and os.path.exists('nonmatching/%s.c' % unit): rows.append((a, st, size, unit))
    jobs = []
    ev = extra_variants()
    for a, st, size, unit in rows:
        jobs.append((unit, a, size, 'base', ['-O4,p'], ''))
        for p, s in eff: jobs.append((unit, a, size, '%s %s' % (p, s), ['-O4,p'], '#pragma %s %s\n' % (p, s)))
        for t, fl, pr in ev: jobs.append((unit, a, size, t, fl, pr))
    print('%d rows x %d variants = %d compiles' % (len(rows), len(eff) + len(ev) + 1, len(jobs)), flush=True)
    with ThreadPoolExecutor(JOBS) as ex: res = list(ex.map(run, jobs))
    k = len(eff) + len(ev) + 1; out = []; hits = []
    for i, (a, st, size, unit) in enumerate(rows):
        r = res[i * k:(i + 1) * k]; base = r[0][1]
        ok = [(b, t) for t, b in r[1:] if b is not None]
        better = sorted((b, t) for b, t in ok if base is not None and b < base)
        best = better[0] if better else (base, 'base')
        out.append((a, st, grp.get(a, '-'), base, best[1], best[0], ';'.join('%s=%d' % (t, b) for b, t in better)))
        if better: hits.append((a, st, grp.get(a, '-'), base, better))
    with open(OUT + '/parked_sweep.tsv', 'w') as f:
        f.write('addr\tstatus\tgroup\tbase_diff\tbest_variant\tbest_diff\timproving\n')
        for a, st, g, b, t, bb, imp in out: f.write('0x%x\t%s\t%s\t%s\t%s\t%s\t%s\n' % (a, st, g, b, t, bb, imp))
    print('build/optsweep/parked_sweep.tsv: %d rows, %d improved by a single pragma, %d matched outright' % (len(rows), len(hits), sum(1 for h in hits if h[4][0][0] == 0)))
    for a, st, g, b, better in hits:
        print('  0x%06X %-8s %-2s base %5s -> %s' % (a, st, g, b, ', '.join('%s %d' % (t, x) for x, t in better[:4]) + (' ...' if len(better) > 4 else '')))
    by = collections.defaultdict(list)
    for a, st, g, b, better in hits:
        for x, t in better: by[t].append(a)
    print('by pragma (rows improved; address runs with gaps under 0x4000 joined):')
    for t, adds in sorted(by.items(), key=lambda x: -len(x[1])):
        runs, cur = [], [adds[0]]
        for x in adds[1:]:
            if x - cur[-1] < 0x4000: cur.append(x)
            else: runs.append(cur); cur = [x]
        runs.append(cur)
        print('  #pragma %-40s %3d  %s' % (t, len(adds), '  '.join(('0x%X' % r[0]) if len(r) == 1 else '[0x%X..0x%X: %d]' % (r[0], r[-1], len(r)) for r in runs)))

if '--verify' in sys.argv:
    i = sys.argv.index('--verify'); verify(int(sys.argv[i + 1]) if len(sys.argv) > i + 1 and sys.argv[i + 1].isdigit() else 60); sys.exit(0)
if '--parked' in sys.argv: parked(); sys.exit(0)
if len(sys.argv) < 2 or sys.argv[1].startswith('-'): sys.exit(__doc__)
for a in [int(x, 0) for x in sys.argv[1].split(',')]:
    unit = 'fun_%08x' % a; size = size_of(a); jobs = []
    for n in range(5):
        for s in ('', ',p', ',s'): jobs.append((unit, a, size, 'cmd -O%d%s' % (n, s), ['-O%d%s' % (n, s)], ''))
    for n in range(5): jobs.append((unit, a, size, 'pragma optimization_level %d (-O4,p)' % n, ['-O4,p'], '#pragma optimization_level %d\n' % n))
    for base in ('-O4,p', '-O3,p', '-O2,p', '-O1,p'):
        for sw in SW: jobs.append((unit, a, size, '%s + opt_%s off' % (base, sw), [base], '#pragma opt_%s off\n' % sw))
    if '--pairs' in sys.argv:
        import itertools
        for x, y in itertools.combinations(SW, 2): jobs.append((unit, a, size, '-O4,p + opt_%s off + opt_%s off' % (x, y), ['-O4,p'], '#pragma opt_%s off\n#pragma opt_%s off\n' % (x, y)))
    with ThreadPoolExecutor(JOBS) as ex: res = list(ex.map(run, jobs))
    ok = [r for r in res if r[1] is not None]; ok.sort(key=lambda r: r[1])
    base = next((b for t, b in res if t == 'cmd -O4,p'), None)
    print('0x%X (%d bytes, %d variants compiled): project flags -O4,p = %s words differ' % (a, size, len(ok), base))
    for t, b in ok[:int(os.environ.get('TOP', 6))]: print('   %-55s %s' % (t, 'MATCH' if b == 0 else '%d diff' % b))
