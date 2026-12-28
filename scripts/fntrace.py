#!/usr/bin/env python3
"""Runtime trace of functions in the port (the naming tier's `trace:` evidence; docs/TOOLS.md 'Naming tier').

  python3 -I scripts/fntrace.py run [--names N1,N2,...]   probe build of the functions (default: every matched function still
                                                         named FUN_/func_ in game code, scripts/naming.py) in build/port-trace/,
                                                         the practice and attract routes (scripts/native_fight.sh's pads, whole
                                                         run from boot) with PORT_PROBE_TRACE (port/tools/probe.c); writes
                                                         build/trace/fntrace.tsv
  python3 -I scripts/fntrace.py show ADDR                the trace line naming.py puts in a bundle's context

fntrace.tsv (local, never in git: derived from a run of the game): addr, name, route, calls, first frame, last frame, callers
(name:calls, most first). A name the probe build refuses (static, struct by value) is dropped and listed. The routes: practice
= boot, title, menus, character select, a Practice fight (frames to 6790); attract = boot, title, the attract demo's CPU fight
(frames to 4410). Exit 0, 2 usage or a build/route failure."""
import bisect, collections, os, re, subprocess, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(R, 'scripts'))
B = os.path.join(R, 'build/port-trace'); OUT = os.path.join(R, 'build/trace/fntrace.tsv')
ROUTES = (('practice', 6790, ['config/port_routes/practice.pads', 'config/port_routes/practice-hits.pads'],
           'boot -> title -> menus -> character select -> Practice fight'),
          ('attract', 4410, ['config/port_routes/attract.pads'], 'boot -> title -> attract demo (CPU fight)'))
ROUTE_DESC = dict((r[0], r[3]) for r in ROUTES)


def die(m): print('fntrace: ' + m, file=sys.stderr); sys.exit(2)


def default_names():
    import naming as N
    os.chdir(R)
    return sorted(n for a, (n, sz, st) in N.queue().items() if st == 'matched' and N.unnamed(n) and N.game(a))


def build(names):
    for attempt in range(4):
        log = os.path.join(R, 'build/trace/build.log')
        with open(log, 'w') as f:
            r = subprocess.run(['make', '-C', os.path.join(R, 'port'), 'B=' + B, 'PROBE=' + ','.join(names), B + '/kofxi', '-j%d' % os.cpu_count()],
                               stdout=f, stderr=subprocess.STDOUT)
        if r.returncode == 0: return names
        bad = set(re.findall(r'^(?:probegen: )?(\w+): (?:no renamed top-level definition|static|returns a struct by value|a struct parameter by value)',
                             open(log).read(), re.M))
        if not bad: die('probe build failed (%s)' % log)
        print('fntrace: dropped (the probe build refuses them): %s' % ' '.join(sorted(bad)))
        names = [n for n in names if n not in bad]
    die('probe build still failing after dropping names (%s)' % log)


def host_funcs(exe):
    sy = []
    for l in subprocess.run(['nm', '-n', exe], capture_output=True, text=True, check=True).stdout.splitlines():
        p = l.split()
        if len(p) == 3 and p[1] in 'Tt': sy.append((int(p[0], 16), re.sub(r'^__real_', '', p[2])))
    return sy


def run(names):
    os.makedirs(os.path.join(R, 'build/trace'), exist_ok=True)
    names = build(names)
    exe = B + '/kofxi'; hf = host_funcs(exe); ha = [a for a, _ in hf]
    def caller(ra):
        i = bisect.bisect_right(ha, ra) - 1
        return hf[i][1] if i >= 0 else '?'
    sym = {}
    for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
        m = re.match(r'(\w+)\s*=\s*0x([0-9A-Fa-f]+)', l)
        if m: sym[m.group(1)] = int(m.group(2), 16)
    addr = lambda n: int(n[4:], 16) if re.match(r'(FUN|func)_[0-9a-fA-F]{8}$', n) else sym.get(n)
    rows = []
    for route, frames, pads, _ in ROUTES:
        raw = os.path.join(R, 'build/trace/%s.raw' % route)
        if os.path.exists(raw): os.remove(raw)
        args = []
        for p in pads: args += open(os.path.join(R, p)).read().split()
        env = dict(os.environ, PORT_PROBE_TRACE=raw, PORT_STUBS='log', PORT_ATTEMPTS='explore')
        with open(os.path.join(R, 'build/trace/%s.log' % route), 'w') as f:
            r = subprocess.run(['timeout', '1800', exe, '--attempts', '--no-pace'] + args + ['--frames', str(frames)], cwd=R, env=env, stdout=f, stderr=subprocess.STDOUT)
        if r.returncode or not os.path.exists(raw): die('%s route exited %d (build/trace/%s.log)' % (route, r.returncode, route))
        agg = collections.defaultdict(lambda: [0, 1 << 30, 0, collections.Counter()])
        for l in open(raw):
            idx, nm, ra, n, first, last = l.rstrip('\n').split('\t')
            g = agg[nm]; g[0] += int(n); g[1] = min(g[1], int(first)); g[2] = max(g[2], int(last)); g[3][caller(int(ra, 16))] += int(n)
        for nm, (n, first, last, cs) in agg.items():
            rows.append((addr(nm) or 0, nm, route, n, first, last, ','.join('%s:%d' % kv for kv in cs.most_common(4))))
        print('fntrace: %s: %d of %d functions reached' % (route, len(agg), len(names)))
    with open(OUT, 'w') as o:
        o.write('# scripts/fntrace.py run: %d functions probed; addr name route calls first last callers\n' % len(names))
        o.write('# probed\t%s\n' % ','.join(names))
        for r in sorted(rows): o.write('0x%x\t%s\t%s\t%d\t%d\t%d\t%s\n' % r)
    print('fntrace: wrote %s' % OUT)


def load():
    """{addr: [(route, calls, first, last, callers)]} and the set of probed names, or (None, None) without a trace"""
    if not os.path.exists(OUT): return None, None
    t = collections.defaultdict(list); probed = set()
    for l in open(OUT):
        if l.startswith('# probed\t'): probed = set(l.rstrip('\n').split('\t')[1].split(',')); continue
        if l.startswith('#'): continue
        a, nm, route, n, first, last, cs = l.rstrip('\n').split('\t')
        t[int(a, 16)].append((route, int(n), int(first), int(last), cs))
    return t, probed


def line(a, name, t=None, probed=None):
    """the context line for one function: where and when it ran, or that it was probed and never ran, or None (not probed)"""
    if t is None: t, probed = load()
    if t is None or name not in probed: return None
    if a not in t: return 'trace: not reached on the routes (%s)' % '; '.join('%s: %s' % (r, ROUTE_DESC[r]) for r in ROUTE_DESC)
    return 'trace: ' + '; '.join('%s route (%s): %d calls, frames %d-%d, from %s' % (r, ROUTE_DESC[r], n, f, l, cs.replace(',', ', '))
                                 for r, n, f, l, cs in t[a])


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['run']:
        names = a[a.index('--names') + 1].split(',') if '--names' in a else default_names()
        run(names)
    elif a[:1] == ['show'] and len(a) == 2:
        x = int(a[1], 16); t, probed = load()
        if t is None: die('no %s (fntrace.py run)' % OUT)
        import naming as N
        os.chdir(R); nm = N.queue().get(x, ('FUN_%08x' % x,))[0]
        print(line(x, nm, t, probed) or 'not probed')
    else: print(__doc__); sys.exit(2)
