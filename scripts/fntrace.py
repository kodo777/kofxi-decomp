#!/usr/bin/env python3
"""Runtime trace of functions in the port (the naming tier's `trace:` evidence; docs/TOOLS.md 'Naming tier').

  python3 -I scripts/fntrace.py run [--names N1,N2,...]   probe build of the functions (default: every matched function still
                                                         named FUN_/func_ in game code, scripts/naming.py) in build/port-trace/,
                                                         the practice and attract routes (scripts/native_fight.sh's pads, whole
                                                         run from boot) with PORT_PROBE_TRACE (port/tools/probe.c); writes
                                                         build/trace/fntrace.tsv
  python3 -I scripts/fntrace.py show ADDR                the trace line naming.py puts in a bundle's context
  python3 -I scripts/fntrace.py summary                  rewrite build/trace/fnsummary.tsv (addr, name, trace line) from the files
                                                         below (run does it too)

fntrace.tsv (local, never in git: derived from a run of the game): addr, name, route, calls, first frame, last frame, callers
(name:calls, most first). fnscenes.tsv: addr, name, route, scene (g_sceneId at the call), calls, frames, spans past the 16 stored,
spans of consecutive frames; scenes.tsv: route, frame, scene (every change of g_sceneId, sampled each frame). The trace line per function
gives, per route, the scenes it ran in (with the label of analysis/notes/SCENES.md when present, marked "label from notes,
unverified": a hint, not evidence), calls per frame, whether it
ran on every frame of the scene, and whether its spans start just after the route's scripted pad presses (config/port_routes/*.pads:
`input:` when at least 3 spans and 60% start within INPUT_LAG frames of a press). A name the probe build refuses (static, struct by value) is dropped and listed. The routes: practice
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
SCN = os.path.join(R, 'build/trace/fnscenes.tsv'); TLN = os.path.join(R, 'build/trace/scenes.tsv'); SUM = os.path.join(R, 'build/trace/fnsummary.tsv')
INPUT_LAG = 8
PAD_RE = re.compile(r'--pad\s+(\d+)(?:\+(\d+))?:([A-Z0-9_,]+)')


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
    rows, scen, tl = [], [], []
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
            p = l.rstrip('\n').split('\t')
            if p[0] == 'S':
                _, idx, nm, sc, n, fr, more, sp = p
                scen.append((addr(nm) or 0, nm, route, int(sc, 16), int(n), int(fr), int(more), sp)); continue
            if p[0] == 'T': tl.append((route, int(p[1]), int(p[2], 16))); continue
            idx, nm, ra, n, first, last = p
            g = agg[nm]; g[0] += int(n); g[1] = min(g[1], int(first)); g[2] = max(g[2], int(last)); g[3][caller(int(ra, 16))] += int(n)
        for nm, (n, first, last, cs) in agg.items():
            rows.append((addr(nm) or 0, nm, route, n, first, last, ','.join('%s:%d' % kv for kv in cs.most_common(4))))
        print('fntrace: %s: %d of %d functions reached' % (route, len(agg), len(names)))
    with open(OUT, 'w') as o:
        o.write('# scripts/fntrace.py run: %d functions probed; addr name route calls first last callers\n' % len(names))
        o.write('# probed\t%s\n' % ','.join(names))
        for r in sorted(rows): o.write('0x%x\t%s\t%s\t%d\t%d\t%d\t%s\n' % r)
    with open(SCN, 'w') as o:
        o.write('# scripts/fntrace.py run: addr name route scene calls frames more spans\n')
        for r in sorted(scen): o.write('0x%x\t%s\t%s\t0x%x\t%d\t%d\t%d\t%s\n' % r)
    with open(TLN, 'w') as o:
        o.write('# scripts/fntrace.py run: route frame scene (g_sceneId changes, sampled every frame)\n')
        for r in tl: o.write('%s\t%d\t0x%x\n' % r)
    print('fntrace: wrote %s, %s, %s (%d functions summarised)' % (OUT, SCN, TLN, summary()))


def load_scenes():
    """({addr: [(route, scene, calls, frames, more, [(a, b), ...])]}, {route: [(frame, scene)]}); empty without the files"""
    sc, tl = collections.defaultdict(list), collections.defaultdict(list)
    if os.path.exists(SCN):
        for l in open(SCN):
            if l.startswith('#'): continue
            a, nm, route, s_, n, fr, more, sp = l.rstrip('\n').split('\t')
            sc[int(a, 16)].append((route, int(s_, 16), int(n), int(fr), int(more), [tuple(map(int, x.split('-'))) for x in sp.split(',') if x]))
    if os.path.exists(TLN):
        for l in open(TLN):
            if l.startswith('#'): continue
            route, f, s_ = l.rstrip('\n').split('\t'); tl[route].append((int(f), int(s_, 16)))
    return sc, tl


def scene_labels():
    """{scene id: label} from analysis/notes/SCENES.md (local notes, optional): its Label, else its Task column"""
    p = os.path.join(R, 'analysis/notes/SCENES.md'); lab = {}
    if not os.path.exists(p): return lab
    for l in open(p):
        c = [x.strip() for x in l.split('|')]
        if len(c) < 5 or not re.match(r'(0x[0-9a-fA-F]+|\d+)$', c[1]): continue
        v = c[3] or c[4]
        if v and int(c[1], 0) not in lab: lab[int(c[1], 0)] = v
    return lab


def pad_events(route):
    """[(frame, frames held, buttons)] of the route's scripted presses"""
    txt = ' '.join(open(os.path.join(R, p)).read() for p in next(r[2] for r in ROUTES if r[0] == route))
    return [(int(f), int(d or 1), b) for f, d, b in PAD_RE.findall(txt)]


def scene_frames(tl, route, frames):
    """{scene: frames it was current} from the timeline (to the route's last frame)"""
    out = collections.Counter(); t = tl.get(route, [])
    for i, (f, s_) in enumerate(t):
        out[s_] += (t[i + 1][0] if i + 1 < len(t) else frames) - f
    return out


def scene_text(route, rows, tl, lab):
    """the per-scene part of a route's trace text"""
    frames = next(r[1] for r in ROUTES if r[0] == route); sf = scene_frames(tl, route, frames); parts = []
    for _, s_, n, fr, more, sp in sorted(rows, key=lambda r: -r[2])[:3]:
        nsp = len(sp) + more; name = '0x%x%s' % (s_, ' ("%s": label from notes, unverified)' % lab[s_] if s_ in lab else '')
        rng = 'range %d-%d, %d span%s' % (sp[0][0], sp[-1][1], nsp, '' if nsp == 1 else 's')
        if n == fr: t = 'scene %s: 1 call on each of %d active frame%s (%s)' % (name, fr, '' if fr == 1 else 's', rng)
        else: t = 'scene %s: %d calls on %d active frames, %.2g per active frame (%s)' % (name, n, fr, n / fr, rng)
        if sf.get(s_) and fr >= 0.95 * sf[s_] and sf[s_] >= 30:
            t += ', active on every frame of the scene' if fr >= sf[s_] else ', active on %d of the scene\'s %d frames' % (fr, sf[s_])
        parts.append(t)
    if len(rows) > 3: parts.append('%d more scenes' % (len(rows) - 3))
    starts = sorted(a for r in rows for a, _ in r[5]); ev = pad_events(route); hit = collections.Counter(); k = 0
    for s0 in starts:
        e = next((e for e in reversed(ev) if e[0] <= s0 <= e[0] + e[1] + INPUT_LAG), None)
        if e: k += 1; hit[e[2]] += 1
    if len(starts) >= 3 and k >= 0.6 * len(starts):
        parts.append('input: %d of %d spans start within %d frames of a scripted press (%s)' % (k, len(starts), INPUT_LAG, ', '.join('%s %d' % kv for kv in hit.most_common(3))))
    return '; '.join(parts)


def summary():
    """rewrite fnsummary.tsv (every probed function's trace line); returns the count"""
    t, probed = load()
    if t is None: return 0
    import naming as N
    cwd = os.getcwd(); os.chdir(R); q = N.queue(); os.chdir(cwd)
    rows = []
    for nm in sorted(probed):
        a = next((x for x, v in q.items() if v[0] == nm), None)
        if a is None and re.match(r'(FUN|func)_[0-9a-fA-F]{8}$', nm): a = int(nm[-8:], 16)
        if a is None: continue
        rows.append((a, nm, line(a, nm, t, probed)))
    with open(SUM, 'w') as o:
        o.write('# scripts/fntrace.py summary: addr name trace-line (what naming.py puts in a bundle context)\n')
        for r in sorted(rows): o.write('0x%x\t%s\t%s\n' % r)
    return len(rows)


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


_SC = None


def line(a, name, t=None, probed=None):
    """the context line for one function: where and when it ran (per route: calls, frames, callers, then its scenes, spans and
    scripted-input timing from fnscenes.tsv), or that it was probed and never ran, or None (not probed)"""
    global _SC
    if t is None: t, probed = load()
    if t is None or name not in probed: return None
    if a not in t: return 'trace: not reached on the routes (%s)' % '; '.join('%s: %s' % (r, ROUTE_DESC[r]) for r in ROUTE_DESC)
    if _SC is None: _SC = load_scenes() + (scene_labels(),)
    sc, tl, lab = _SC; out = []
    for r, n, f, l, cs in t[a]:
        x = '%s route (%s): %d calls, frames %d-%d, from %s' % (r, ROUTE_DESC[r], n, f, l, cs.replace(',', ', '))
        rows = [e for e in sc.get(a, []) if e[0] == r]
        if rows: x += ' [%s]' % scene_text(r, rows, tl, lab)
        out.append(x)
    return 'trace: ' + '; '.join(out)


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
    elif a == ['summary']: print('fntrace: %d functions in %s' % (summary(), SUM))
    else: print(__doc__); sys.exit(2)
