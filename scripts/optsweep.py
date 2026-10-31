"""Sweep optimisation levels / single optimiser switches over nonmatching/<unit>.c against the original bytes.
Variants: -On[,p|,s] on the command line (n=0..4); project flags (-O4,p) plus `#pragma optimization_level n`; project flags plus a single
`#pragma opt_<x> off` (and with -O3 / -O2 as the base). A variant counts as MATCH when every unmasked word is identical.
Usage: python3 -I scripts/optsweep.py ADDR[,ADDR...]   (size from the queue; compiles with b198; scratch in build/optsweep/, nothing tracked)"""
import os, re, struct, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
sys.path.append(os.path.dirname(os.path.abspath(__file__)))
import calibrate as C
CC = 'tools/compilers/mwcps2-3.0.1b198-051011'; R = os.getcwd()
SW = ['common_subs', 'loop_invariants', 'propagation', 'dead_assignments', 'dead_code', 'strength_reduction', 'lifetimes', 'foldconstants',
      'optimizecontrolflow', 'arithtransformation', 'treetransformation', 'rebuildconditionals', 'rebuildlogicals', 'generateconditionalassignments',
      'unroll_loops', 'rotateloops', 'reverseloops', 'removeemptyloops', 'pointer_analysis', 'scalarize', 'decomposeaggregates', 'movepostops',
      'pulloutconstants', 'convertfpconsts', 'propagatemultiplydivideassignments', 'repositioncode', 'unpromotetypes', 'moveinvariantsinaddressexpr']
def size_of(a):
    for l in open('docs/QUEUE.md'):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 5 and c[2] == '0x%x' % a: return int(c[4])
def run(job):
    unit, addr, size, tag, flags, pragma = job
    d = '%s/build/optsweep/%s' % (R, unit); os.makedirs(d, exist_ok=True)
    safe = re.sub(r'[^A-Za-z0-9]+', '_', tag); src = '%s/%s.c' % (d, safe); o = '%s/%s.o' % (d, safe)
    open(src, 'w').write(pragma + open('%s/nonmatching/%s.c' % (R, unit)).read())
    if os.path.exists(o): os.remove(o)
    subprocess.run([R + '/tools/bin/wibo', 'mwccps2.exe', '-c', '-lang', 'c', '-sdatathreshold', '0'] + flags + ['-i', R + '/src', '-i', R + '/include', '-o', o, src],
                   cwd=CC, capture_output=True, env=dict(os.environ, MWCIncludes='/nonexistent'))
    try: new, rel = C.extract(o, 'FUN_%08x' % addr, size)
    except Exception: return tag, None
    orig = C.original(addr, size)
    if len(new) != len(orig): return tag, 9999 + abs(len(new) - len(orig)) // 4
    bad = 0
    for i in range(len(orig) // 4):
        a, = struct.unpack_from('<I', orig, i * 4); b, = struct.unpack_from('<I', new, i * 4)
        if i in rel: m = 0xFC000000 if (a >> 26) in (2, 3) else 0xFFFF0000; a &= m; b &= m
        bad += a != b
    return tag, bad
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
    with ThreadPoolExecutor(8) as ex: res = list(ex.map(run, jobs))
    ok = [r for r in res if r[1] is not None]; ok.sort(key=lambda r: r[1])
    base = next((b for t, b in res if t == 'cmd -O4,p'), None)
    print('0x%X (%d bytes, %d variants compiled): project flags -O4,p = %s words differ' % (a, size, len(ok), base))
    for t, b in ok[:int(os.environ.get('TOP', 6))]: print('   %-55s %s' % (t, 'MATCH' if b == 0 else '%d diff' % b))
