"""Naming tier (docs/TOOLS.md "Naming tier"): bundles of about 40 matched but unnamed functions, the CPU-built context an agent reads,
and the checked application of its proposals.

  python3 -I scripts/naming.py build [--size 40]      add bundles to config/naming_bundles.tsv for matched functions still unnamed and
                                                      not in a todo bundle; existing rows (ids, status) are kept, new ids continue
                                                      after the highest (build/naming/ID.* files are never reused)
  python3 -I scripts/naming.py peek                    next bundle id with status todo (or `none`)
  python3 -I scripts/naming.py context ID              write build/naming/ID.md (the agent's input) and print its path
  python3 -I scripts/naming.py apply ID FILE           validate the proposals in FILE (addr<TAB>name<TAB>confidence<TAB>evidence<TAB>reason,
                                                      or addr<TAB>skip<TAB><TAB><TAB>missing; evidence_problem()), rename
                                                      with fn.py, make split + make verify; commit, or restore every touched file to HEAD
                                                      on failure. Only batch.sh runs it (KOFXI_NAMING_APPLY=1); needs a clean tree.
  python3 -I scripts/naming.py status                  bundles per status
  python3 -I scripts/naming.py backfill                desc comments (`/* desc: reason */` above the function) from build/naming/*.result.txt

Bundles: matched queue rows still named FUN_xxxxxxxx, labelled with a subsystem (the most common prefix of the named functions within
two calls, else of the nearest named function by address), ordered scene, hud/gfx, cam first (docs/PASS-PLAN.md), then by address."""
import collections, glob, os, re, struct, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))   # fntrace (-I leaves scripts/ off the path)

ELF = os.environ.get('ORIG', 'orig/SLPS_256.60')
GAME = ((0x12E830, 0x1A8250), (0x2FDFF0, 0x358400))
game = lambda a: any(lo <= a < hi for lo, hi in GAME)
BUN = 'config/naming_bundles.tsv'
PRIO = ['scene', 'hud', 'gfx', 'cam']
UTIL = {'math', 'rand', 'array', 'pool', 'list', 'max', 'min', 'float', 'sce', 'task', 'slots', 'mem', 'str', 'debug', 'crash'}   # helpers called from everywhere: no subsystem
NAME_RE = re.compile(r'^[a-z][a-z0-9]*_[A-Za-z][A-Za-z0-9]*(_[2-9])?$')   # NAME_2..9 only for an identical body (reason says so)
ALT_RE = re.compile(r'Alt(?![a-z])')   # no 'Alt' names: name by usage, or NAME_2 with 'identical body to X'
# user review of bundle n124 (2026-12-30): no names that only restate an id (scene_Id04Exit: find what the scene/id is, or skip),
# and `Stub` only for a function whose body is empty or returns a constant (checked on the original's instructions)
ID_RE = re.compile(r'(?:^|_|[a-z])Id[0-9A-Fa-f]{1,4}(?![a-z])')
STUB_RE = re.compile(r'Stub(?![a-z])')
FIXES = 'config/naming_fixes.tsv'   # corrections from the user's reviews, applied with the next bundle (see apply())
KNOW = ['docs/LOG.md', 'docs/PORT.md'] + sorted(glob.glob('docs/PORT-*.md'))   # existing knowledge quoted per function (context())
def trivial(a, size):
    """the original's instructions are only `jr ra`, nops and at most one constant into v0 (li/lui/ori/move from zero)"""
    e = open(ELF, 'rb').read(); ws = [struct.unpack('<I', e[a - 0xFFF00 + k:a - 0xFFF00 + k + 4])[0] for k in range(0, max(size, 8), 4)]
    ws = [w for w in ws if w != 0]
    if not ws or ws[0] == 0x03E00008 and len(ws) == 1: return True
    jr = [w for w in ws if w == 0x03E00008]
    rest = [w for w in ws if w != 0x03E00008]
    const = lambda w: (w >> 16) in (0x2402, 0x3402, 0x3C02, 0x2C02) or w in (0x0000102D, 0x00001021, 0x00001025)
    return len(jr) == 1 and len(rest) <= 1 and all(const(w) for w in rest)
def knowledge(a, names):
    """lines of docs/LOG.md and docs/PORT*.md that mention the function (its address as 0x..., FUN_ name or current name)"""
    keys = [re.compile(r'(?<![-\w])0x0*%X\b(?!-0x)' % a, re.I), re.compile(r'\bFUN_%08x\b' % a, re.I)] + [re.compile(r'\b%s\b' % re.escape(n)) for n in names if n and not unnamed(n)]
    out = []   # a range `0x176DB0-0x178560` is a file, not the function: not matched
    for p in sorted(KNOW, key=lambda p: p == 'docs/LOG.md'):   # the port docs first, then the log
        if not os.path.exists(p): continue
        L = open(p).read().split('\n')
        for k, l in enumerate(L, 1):
            if not any(r.search(l) for r in keys): continue
            j = k                                    # a wrapped markdown paragraph: join its continuation lines (indented, not a new item)
            while j < len(L) and j < k + 3 and re.match(r'^\s+[^\s-]', L[j]): l += ' ' + L[j]; j += 1
            l = ' '.join(l.split()); m = next((m for r in keys for m in [r.search(l)] if m), None)
            if m:   # an excerpt around the mention: 120 characters before, 200 after
                lo, hi = max(0, m.start() - 120), min(len(l), m.end() + 200)
                out.append('%s:%d: %s%s%s' % (p, k, '...' if lo else '', l[lo:hi], '...' if hi < len(l) else ''))
    return out
CONVENTION = '''Naming convention (docs/TOOLS.md "Naming tier"):
- Prefix = subsystem, from the existing ones: scene hud gfx cam actor side task fx snd file pad stage bullet obj result aft slots menu
  practice ... A new prefix only if none fits.
- scene_ vs menu_: a scene-table entry is scene_<Scene> (capitalised, e.g. scene_CharaSelect). Everything a scene owns uses
  scene_<Scene> as its stem: its task states, the tasks it or its director creates, its Init and Release (scene_CharaSelectLoop,
  scene_CharaSelectDirectorLoop, scene_CharaSelectPortraitTask, scene_CharaSelectRelease). A scene family that shares code uses the
  main scene's stem (scene_AttractLeaderSel + scene_LeaderSelect -> LeaderSelect). menu_ only for helpers used by more than one
  scene family (menu_resetSelectTimers, menu_isCharaUnavailable).
- Suffixes (scene_change(fn, task) only sets task->fn, so every handler is a state of some task):
  <stem>Task  the function passed to task_create (the first state of a task);
  <stem>Loop  a later state, installed with scene_change, that runs every frame until it switches;
  <stem>Exit  the last state: tears down and moves on (scene_gotoNext, task end);
  other later states: <stem><Phase> (scene_OrderSelectWaitExit);
  <stem>Init  one-off setup called directly; <stem>Release  frees what the scene/task loaded, called directly (never a state).
  A creator is <prefix>_create<Thing>Task (result_createTask, fx_createEffectTask). Task/Loop/Exit are never used for plain helpers.
- No 'Alt', 'New', 'Other': name by what differs in use. If two bodies are identical and nothing in their use differs, name the
  second NAME_2 and start its reason with "identical body to NAME".'''
RESERVED = set('auto break case char const continue default do double else enum extern float for goto if int long register return short '
               'signed sizeof static struct switch typedef union unsigned void volatile while main'.split())

def queue():
    out = {}
    for l in open('docs/QUEUE.md'):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 9 and c[1].isdigit(): out[int(c[2], 16)] = (c[3], int(c[4]) if c[4].isdigit() else 0, c[8], c[9])
    return out
def symnames():
    n = {}
    for l in open('config/symbol_addrs.txt'):
        m = re.match(r'(\w+) = (0x[0-9A-Fa-f]+);', l)
        if m: n.setdefault(int(m.group(2), 16), m.group(1))
    return n
def unnamed(name): return re.match(r'(FUN|func)_[0-9a-fA-F]{8}$', name) is not None
def prefix(name):
    if unnamed(name) or name.startswith(('D_', 'g_', 's_')): return None
    m = re.match(r'([a-z][a-z0-9]*)(?:_|[A-Z])', name)
    return m.group(1) if m else None

def callgraph():
    cache = 'build/naming/calls.tsv'
    if not os.path.exists(cache) or os.path.getmtime(cache) < os.path.getmtime(ELF):
        os.makedirs('build/naming', exist_ok=True)
        F = sorted(int(l.split('\t')[0], 16) for l in open('build/fp.tsv') if not l.startswith('addr'))
        import bisect
        with open(cache, 'w') as o:
            for lo, hi in GAME:
                d = subprocess.run(['mips64-linux-gnu-objdump', '-d', '-m', 'mips:5900', '--start-address=0x%x' % lo, '--stop-address=0x%x' % hi, ELF],
                                   capture_output=True, text=True).stdout
                for m in re.finditer(r'^\s+([0-9a-f]+):\t[0-9a-f]+ \tjal\t0x([0-9a-f]+)', d, re.M):
                    a = int(m.group(1), 16); i = bisect.bisect_right(F, a) - 1
                    if i >= 0: o.write('%x\t%s\n' % (F[i], m.group(2)))
    callees, callers = collections.defaultdict(set), collections.defaultdict(set)
    for l in open(cache):
        a, b = (int(x, 16) for x in l.split())
        callees[a].add(b); callers[b].add(a)
    return callees, callers

def bundles_read():
    if not os.path.exists(BUN): return []
    out = []
    for l in open(BUN):
        if l.startswith('#') or not l.strip() or l.startswith('id\t'): continue
        r = l.rstrip('\n').split('\t'); out.append(dict(id=r[0], subsystem=r[1], status=r[2], renames=r[3], addrs=r[4]))
    return out
def bundles_write(B):
    with open(BUN, 'w') as f:
        f.write('# naming tier bundles (scripts/naming.py build): id, subsystem, status todo|done|failed|empty, renames applied, function addresses\n')
        f.write('id\tsubsystem\tstatus\trenames\taddrs\n')
        for b in B: f.write('%s\t%s\t%s\t%s\t%s\n' % (b['id'], b['subsystem'], b['status'], b['renames'], b['addrs']))

def build(size):
    Q = queue(); N = symnames(); callees, callers = callgraph()
    old = bundles_read()   # kept as they are (ids, status, history); new bundles continue the numbering
    pending = {int(x, 16) for b in old if b['status'] == 'todo' for x in b['addrs'].split(',') if x}
    cand = sorted(a for a, (n, s, st) in Q.items() if st == 'matched' and unnamed(n) and game(a) and a not in pending)
    named = sorted(a for a in N if game(a) and prefix(N[a]) and prefix(N[a]) not in UTIL)
    import bisect
    def label(a):
        c = collections.Counter()
        near = set(callees[a]) | set(callers[a])
        for x in list(near): near |= callees[x] | callers[x]
        for x in near:
            p = prefix(N.get(x, ''))
            if p and p not in UTIL: c[p] += 2 if x in callers[a] else 1   # who calls it says more than what it calls
        if c: return c.most_common(1)[0][0]
        i = bisect.bisect_left(named, a)
        best = min((abs(named[j] - a), named[j]) for j in (i - 1, i) if 0 <= j < len(named))[1] if named else None
        return prefix(N[best]) if best else 'misc'
    lab = {a: label(a) for a in cand}
    groups = collections.defaultdict(list)
    for a in cand: groups[lab[a]].append(a)
    order = sorted(groups, key=lambda s: (PRIO.index(s) if s in PRIO else len(PRIO), min(groups[s])))
    B = list(old); k = max([int(b['id'][1:]) for b in old] + [0])
    for s in order:
        g = groups[s]
        for i in range(0, len(g), size):
            k += 1
            B.append(dict(id='n%03d' % k, subsystem=s, status='todo', renames='0', addrs=','.join('%x' % a for a in g[i:i + size])))
    bundles_write(B)
    print('%d unnamed matched functions in %d new bundles (%s); %d bundles kept' % (len(cand), len(B) - len(old), ', '.join('%s %d' % (s, len(groups[s])) for s in order[:12]), len(old)))

def cstring(a):
    elf = open(ELF, 'rb').read(); o = a - 0xFFF00
    if not (0 <= o < len(elf)): return None
    e = elf.find(b'\0', o, o + 200)
    if e < 0: return None
    raw = elf[o:e]
    try: s = raw.decode('shift_jis')
    except UnicodeDecodeError: s = raw.decode('latin-1')
    return s if s and all(ch.isprintable() for ch in s) else None

def actor_members():
    """include/actor.h members: offset -> (name, comment without the census tail)."""
    M = {}
    for l in open('include/actor.h'):
        m = re.match(r'\s+[\w ]+?\s+\**(\w+)(?:\[[^\]]*\])*;\s*/\* 0x([0-9A-Fa-f]+) (?:was \w+ )?(.*?)\s*\*/', l)
        if m and not m.group(1).startswith('pad'):
            M[int(m.group(2), 16)] = (m.group(1), m.group(3).split(' | ')[0])
    return M
def descs():
    """name -> its description: the /* desc: */ comment above the definition in src/, or config/naming_desc.tsv."""
    D = {}
    for f in glob.glob('src/*.c'):
        for m in re.finditer(r'/\* desc: (.*?) \*/\n[^\n(]*?\b(\w+)\s*\(', open(f).read()): D[m.group(2)] = m.group(1)
    if os.path.exists('config/naming_desc.tsv'):
        for l in open('config/naming_desc.tsv'):
            r = l.rstrip('\n').split('\t')
            if len(r) >= 3 and not l.startswith('#'): D.setdefault(r[1], r[2])
    return D
AIVM = 'docs/AI-VM.md'
ACTORISH = {'actor', 'com', 'bullet', 'fx', 'side', 'cmd'}   # prefixes whose code works on Actor pointers

def context(bid):
    B = {b['id']: b for b in bundles_read()}
    if bid not in B: sys.exit('no bundle %s' % bid)
    b = B[bid]; Q = queue(); N = symnames(); callees, callers = callgraph()
    nm = lambda a: N.get(a, 'FUN_%08x' % a)
    units = {}
    for l in open('config/cfiles.tsv'):
        r = l.rstrip('\n').split('\t')
        if len(r) >= 3 and r[1].startswith('0x'): units[(int(r[1], 16), int(r[2], 16))] = r[0]
    def unit_of(a): return next((u for (lo, hi), u in units.items() if lo <= a < hi), None)
    os.makedirs('build/naming', exist_ok=True)
    AM = actor_members(); D = descs()
    import fntrace; TR, TRP = fntrace.load()                 # the runtime trace (scripts/fntrace.py run; local, optional)
    funcs = sorted(int(l.split('\t')[0], 16) for l in open('build/fp.tsv') if not l.startswith('addr'))
    namedf = [x for x in funcs if x in N and not unnamed(N[x])]
    import bisect
    addrs = [int(x, 16) for x in b['addrs'].split(',')]
    def vmish(x): n = N.get(x, ''); return prefix(n) == 'com' or n.startswith('bullet_cmd') or x == 0x141cf0   # AI VM or object script VM
    def nbrs(a): i = bisect.bisect_left(namedf, a); return namedf[max(0, i - 2):i + 2]
    near_com = b['subsystem'] == 'com' or any(vmish(x) for a in addrs for x in callers[a] | callees[a] | set(nbrs(a)))
    out = ['# Naming bundle %s (subsystem guess: %s)' % (bid, b['subsystem']), '',
           'Propose a name for each function below. Write ONLY the file `build/scratch/naming-%s.tsv`, one line per function:' % bid,
           '`ADDR<TAB>name<TAB>confidence<TAB>evidence<TAB>reason`, or `ADDR<TAB>skip<TAB><TAB><TAB>what evidence is missing`',
           '(ADDR as in the headings, e.g. 0x13d0c0).', '',
           '- Style: `prefix_camelCase` like the existing names (scene_AttractRanking, cam_resetScroll, actor_getSide, task_create,',
           '  callQueueA_clear). The prefix is the subsystem (scene, hud, cam, actor, side, task, gfx, snd, file, pad, menu, ...).',
           '- Name only from evidence in this file, the sources or `fn.py info`. The evidence column cites at least one item, several',
           '  separated by ` ; `, each one of:',
           '  `string:<the string>`  `caller:<named caller> <how it uses this function>`  `member:<struct.field it reads or writes>`',
           '  `table:<table symbol>[<index>]` (scene table, op table, callback array)  `task:<task_create/scene_change site>`',
           '  `pattern:<identical body to named function>`  `trace:<when/where it runs, from the function\'s trace line below>`',
           '  A line without evidence is rejected. A `caller:` must name one of the function\'s callers, a `pattern:` an existing',
           '  function, a `trace:` a function the trace saw running.',
           '- confidence: `confirmed` (the evidence names the role directly) or `likely` (clear behaviour plus evidence). No `guess`:',
           '  write a `skip` line saying what is missing instead. A wrong name is worse than FUN_.',
           '- func_XXXXXXXX names inside merged units are in scope like FUN_xxxxxxxx; a merged file and its neighbours are one source',
           '  file, so their prefix should normally match the file\'s other names.',
           '- Names must be new (not used by another function) and unique in your file. Do not edit any other file, do not run fn.py rename:',
           '  batch.sh applies and verifies the file after you stop. Tools: read src/, include/, docs/, and `python3 -I scripts/fn.py info ADDR`.',
           '- reason: one sentence saying what the function does; it is kept as a comment above the function.',
           '- No name that only restates an id (scene_Id04Exit, scene_Id307_A): find what the scene or id is (its table entry, its',
           '  strings, the docs, the trace) and name that, or write a skip line. Rejected by the checker.',
           '- `Stub` only for a function whose body is empty or only returns a constant (checked on the original\'s instructions).',
           '- `known:` lines under a function quote what docs/LOG.md and docs/PORT*.md already say about it, and `note:` its queue row',
           '  note: use that knowledge (it often says what the function is, e.g. which file it loads), but cite real evidence.', ''] + CONVENTION.split('\n') + ['',
           '## Background', '',
           '- Most of these functions were skipped by earlier naming rounds, so look past the body: how the callers use the result, the',
           '  named neighbours (functions next to it by address are usually from the same source file; their descriptions are given), and',
           '  the docs below. Still skip rather than invent.',
           '- Actor (fighter/bullet/effect object, include/actor.h): its members are named with comments; where a function reaches an',
           '  offset that is an Actor member, the member is listed under the function (only meaningful if the pointer is an Actor).',
           '- docs/AI-VM.md: the CPU AI script VM (com_ prefix: g_comOpStart/Done/Cond handlers, control block actor +0x208..+0x260,',
           '  object script ops g_opTable / bullet_cmd*). %s' % ('It is included in full at the end of this file.' if near_com else 'Read it if a function touches these.'),
           '- Other docs worth a look when relevant: docs/ACTOR-CENSUS.md, docs/SCENES.md if present, and src/ around the neighbours.',
           '- trace (where given): the port ran the routes with this function probed (scripts/fntrace.py): calls, first and last frame and',
           '  the callers that called it; in [...] the scenes it ran in (g_sceneId; a quoted label is from the notes and unverified: a hint',
           '  only, never the evidence by itself: cite the scene id and what the function does there), calls per active frame, its',
           '  spans of consecutive frames, `active on every frame of the scene` (from a per-frame scene timeline), and `input:` when its spans start just after the route\'s scripted',
           '  pad presses (buttons listed). Cite these in a `trace:` item (e.g. `trace:every frame of scene 0x303 GAME PLAY`). `not reached`',
           '  means it never ran on those routes (it may still run elsewhere).', '']
    for a in (int(x, 16) for x in b['addrs'].split(',')):
        u = unit_of(a); src = open('src/%s.c' % u).read() if u and os.path.exists('src/%s.c' % u) else ''
        body = ''
        m = re.search(r'^[^\n;]*\b%s\s*\([^;{]*\)\s*\{' % re.escape(nm(a)), src, re.M)
        if m:
            d = 0; j = m.end() - 1
            for i in range(j, len(src)):
                if src[i] == '{': d += 1
                elif src[i] == '}':
                    d -= 1
                    if d == 0: body = src[m.start():i + 1]; break
        lines = body.split('\n')
        if len(lines) > 90: body = '\n'.join(lines[:90] + ['    /* ... %d more lines */' % (len(lines) - 90)])
        strs = []
        for s in sorted(set(re.findall(r'\b(s_[0-9a-f]{6})\b', body))):
            t = cstring(int(s[2:], 16))
            if t: strs.append('%s "%s"' % (s, t[:60]))
        strs += ['"%s"' % x[:60] for x in re.findall(r'"((?:[^"\\]|\\.)*)"', body)][:6]
        globs = sorted(set(re.findall(r'\b(g_\w+|D_[0-9A-Fa-f]+)\b', body)))[:20]
        out += ['## %s (0x%x, %d bytes, src/%s.c)' % (nm(a), a, Q.get(a, ('', 0, ''))[1], u),
                'callers: %s' % (' '.join(sorted(nm(x) for x in callers[a])[:12]) or '-'),
                'callees: %s' % (' '.join(sorted(nm(x) for x in callees[a])[:16]) or '-')]
        tl = fntrace.line(a, nm(a), TR, TRP) if TR is not None else None
        if tl: out.append(tl)
        for k in knowledge(a, [nm(a)])[:6]: out.append('known: ' + k)
        rn = Q.get(a, ('', 0, '', ''))[3]
        rn = re.sub(r'^src/\w+\.c;?\s*', '', rn)          # the note column often holds only the unit's file
        if rn: out.append('note: ' + rn[:300])
        if strs: out.append('strings: ' + '; '.join(strs[:8]))
        if globs: out.append('globals: ' + ' '.join(globs))
        for x in nbrs(a):
            out.append('neighbour %s0x%x %s%s' % ('-' if x < a else '+', abs(x - a), N[x], (': ' + D[N[x]][:160]) if N[x] in D else ''))
        if prefix(N.get(a, '')) in ACTORISH or any(prefix(N.get(x, '')) in ACTORISH for x in callers[a] | callees[a]) or 'Actor' in body:
            offs = sorted({int(o, 16) for o in re.findall(r'0x([0-9a-fA-F]{2,3})\b', body)} & set(AM))
            for o in offs[:10]: out.append('actor +0x%X = %s: %s' % (o, AM[o][0], AM[o][1][:140]))
        out += ['```c', body or '(definition not found)', '```', '']
    if near_com and os.path.exists(AIVM): out += ['', '# Appendix: %s' % AIVM, ''] + open(AIVM).read().split('\n')
    p = 'build/naming/%s.md' % bid
    open(p, 'w').write('\n'.join(out) + '\n'); print(p)

def describe(name, desc, before=None):
    """Write `/* desc: ... */` directly above the definition of NAME in src/ (below its `/* NAME 0xADDR, N bytes */` header); replaces an older desc.
    Returns the file written (or None); BEFORE, if given, collects each file's text before its first comment (for desc_guard)."""
    desc = ' '.join(desc.replace('*/', '* /').split())
    if not desc: return False
    import textwrap
    w = textwrap.wrap('desc: ' + desc, 128)
    com = '/* ' + '\n * '.join(w) + ' */\n'
    for p in glob.glob('src/*.c'):
        t = open(p).read()
        # the definition line (column 0, a type before the name, no call or assignment before it): the comment goes right above it
        m = re.search(r'^(?=[A-Za-z_][^\n;=(]*\b%s\s*\([^;{]*\)\s*\{)' % re.escape(name), t, re.M)
        if not m: continue
        head = t[:m.start()]
        old = re.search(r'/\* desc: (?:[^*]|\*(?!/))*\*/\n$', head)
        if old: head = head[:old.start()]
        if before is not None: before.setdefault(p, t)
        open(p, 'w').write(head + com + t[m.start():]); return p
    return None

DESC = 'config/naming_desc.tsv'
def obj(p, env):
    o = 'build/%s.o' % p
    r = sh(['make', '-s', o], env=env)
    return open(o, 'rb').read() if not r.returncode and os.path.exists(o) else None
def desc_guard(before, env):
    """Some units' code generation moves with the length of their source text (the CodeWarrior quirk behind GAP_ENV_PAD; e.g. 0x159A70
    allocates s1/s2/s3 differently with a 117-byte comment). Compile each file written by describe() with and without its new comments; where
    the object differs, drop the comments (the description goes to config/naming_desc.tsv instead). Returns the files reverted."""
    moved = []
    for p, plain in before.items():
        com = open(p).read(); a = obj(p, env)
        open(p, 'w').write(plain); b = obj(p, env)
        if a is not None and a == b: open(p, 'w').write(com)
        else: moved.append(p)
    return moved

def backfill():
    """desc comments for bundles applied before apply wrote them, from build/naming/*.result.txt (by address: later renames are followed)."""
    N = symnames(); n = miss = 0
    for f in sorted(glob.glob('build/naming/*.result.txt')):
        for l in open(f):
            m = re.match(r'renamed (0x[0-9a-f]+) \S+ \((\w+)\): (.*)', l)
            if not m: continue
            if describe(N.get(int(m.group(1), 16), ''), m.group(3)): n += 1
            else: miss += 1; print('no definition found for', m.group(1))
    print('%d desc comments written, %d not found' % (n, miss))

EVID_RE = re.compile(r'^(string|caller|member|table|task|pattern|trace):\s*\S')

def evidence_problem(a, evid, N, callers, TR, TRP):
    """why the evidence column fails (at least one item `kind:...`, items separated by ` ; `; caller: names one of the function's
    callers, pattern: an existing function, trace: a function the trace saw running), or ''"""
    items = [x.strip() for x in evid.split(' ; ') if x.strip()]
    if not items: return 'no evidence cited'
    names = {v: k for k, v in N.items()}
    for x in items:
        if not EVID_RE.match(x): return 'evidence item without a known kind: %s' % x[:50]
        kind, _, rest = x.partition(':'); w = (rest.split() or [''])[0]
        if kind == 'caller' and names.get(w) not in callers[a]: return 'caller:%s is not a caller of 0x%x' % (w, a)
        if kind == 'pattern' and w not in names: return 'pattern:%s names no function' % w
        if kind == 'trace' and (TR is None or a not in TR): return 'trace: evidence, but the trace never saw 0x%x run' % a
    return ''

def unit_name(a):
    for l in open('config/cfiles.tsv'):
        r = l.rstrip('\n').split('\t')
        if len(r) >= 3 and r[1].startswith('0x') and int(r[1], 16) <= a < int(r[2], 16): return r[0]
    return '?'

def sh(args, **k): return subprocess.run(args, capture_output=True, text=True, **k)
def apply(bid, path):
    if os.environ.get('KOFXI_NAMING_APPLY') != '1': sys.exit('apply is run by batch.sh only (KOFXI_NAMING_APPLY=1)')
    if sh(['git', 'status', '--porcelain', '--untracked-files=no']).stdout.strip(): sys.exit('tree not clean')
    B = bundles_read(); b = next((x for x in B if x['id'] == bid), None)
    if not b: sys.exit('no bundle %s' % bid)
    addrs = {int(x, 16) for x in b['addrs'].split(',')}
    N = symnames(); used = {v for v in N.values()} | set(l.split('\t')[1] for l in open('calib/symbols.tsv') if '\t' in l)
    good, bad, seen, skipped = [], [], set(), []
    callees, callers = callgraph(); evidence = {}
    QS = {k: v[1] for k, v in queue().items()}
    import fntrace; TR, TRP = fntrace.load()
    for l in (open(path).read().split('\n') if os.path.exists(path) else []):
        if not l.strip() or l.startswith('#'): continue
        f = l.split('\t')
        if len(f) < 2: bad.append('malformed: %s' % l[:60]); continue
        try: a = int(f[0], 16)
        except ValueError: bad.append('bad address: %s' % f[0]); continue
        if f[1].strip() == 'skip': skipped.append('0x%x: %s' % (a, (f[4] if len(f) > 4 else f[-1]).strip())); continue
        if len(f) < 5: bad.append('0x%x %s: no evidence column (ADDR, name, confidence, evidence, reason)' % (a, f[1].strip())); continue
        name, conf, evid = f[1].strip(), f[2].strip(), f[3].strip()
        ep = evidence_problem(a, evid, N, callers, TR, TRP)
        f = f[:3] + f[4:]                                    # reason as before at f[3]
        why = ('not in the bundle' if a not in addrs else 'already named' if not unnamed(N.get(a, 'FUN_%08x' % a)) else
               'bad confidence (confirmed or likely; write a skip line instead of a guess)' if conf not in ('confirmed', 'likely') else
               ep if ep else 'bad name style' if not NAME_RE.match(name) or len(name) > 40 else
               'reserved' if name.lower() in RESERVED else 'name in use' if name in used or name in seen else
               'Alt name: name by usage, or NAME_2 with "identical body to NAME"' if ALT_RE.search(name) else
               'name only restates an id: name what the scene/id is, or skip' if ID_RE.search(name) else
               'Stub name for a function that is not empty or a constant return' if STUB_RE.search(name) and not trivial(a, QS.get(a, 0)) else
               '_N suffix without "identical body to" in the reason' if re.search(r'_[2-9]$', name) and 'identical body to' not in (f[3] if len(f) > 3 else '') else '')
        if why: bad.append('0x%x %s: %s' % (a, name, why)); continue
        seen.add(name); good.append((a, name, conf, f[3].strip() if len(f) > 3 else '')); evidence[a] = evid
    env = dict(os.environ, BATCH_RUNNING='1')
    def restore():
        sh(['git', 'restore', '--source=HEAD', '--staged', '--worktree', '--', 'src', 'include', 'nonmatching', 'calib', 'port', 'docs/QUEUE.md', 'config/symbol_addrs.txt', 'config/funcs_exclude.txt', 'config/native_fightpath.txt', DESC])
        sh(['make', '-s', 'split'], env=env)
    done = []
    fixes, FX, notes, fixdesc = [], [], [], []
    if os.path.exists(FIXES):
        FX = [l.rstrip('\n').split('\t') for l in open(FIXES)]
        for r in FX:
            if len(r) < 5 or r[0].startswith('#') or r[4] != 'todo': continue
            a, old, new, why = int(r[0], 16), r[1], r[2], r[3]
            cur = N.get(a, 'FUN_%08x' % a)
            if cur != old: r[4] = 'stale'; notes.append('fix 0x%x: name is %s, not %s: not applied' % (a, cur, old)); continue
            tgt = 'FUN_%08x' % a if new == '-' else new
            if new != '-' and (tgt in used or not NAME_RE.match(tgt)): r[4] = 'refused'; notes.append('fix 0x%x %s: name in use or bad style' % (a, tgt)); continue
            x = sh([sys.executable, '-I', 'scripts/fn.py', 'rename', hex(a), tgt, 'likely', '--no-split'], env=env)
            if x.returncode: notes.append('fix 0x%x: rename failed: %s' % (a, (x.stdout + x.stderr).strip()[-80:])); continue
            if new == '-':   # back to unnamed: drop the row, so the function is in a later bundle again
                L = [l for l in open('calib/symbols.tsv').read().split('\n') if l.strip() and l.split('\t')[1] != tgt]
                open('calib/symbols.tsv', 'w').write('\n'.join(L) + '\n')
            else: fixdesc.append((tgt, why))
            r[4] = 'done'; fixes.append('0x%x %s -> %s (user review: %s)' % (a, old, tgt, why))
    for a, name, conf, why in good:
        r = sh([sys.executable, '-I', 'scripts/fn.py', 'rename', hex(a), name, conf, '--no-split'], env=env)
        if r.returncode: bad.append('0x%x %s: rename failed: %s' % (a, name, (r.stdout + r.stderr).strip()[-80:])); continue
        done.append((a, name, conf, why))
    before, where = {}, {}
    for a, name, conf, why in done: where[name] = describe(name, why, before)
    for name, why in fixdesc: describe(name, why, before)
    status, msg = 'empty', ''
    if done or fixes:
        r = sh(['make', '-s', 'split'], env=env)
        v = sh(['make', '-s', 'verify'], env=env)
        moved = desc_guard(before, env) if r.returncode == 0 and 'MATCH' not in v.stdout else []
        if moved:
            with open(DESC, 'a') as f:
                for a, name, conf, why in done:
                    if where[name] in moved:
                        f.write('0x%x\t%s\t%s\n' % (a, name, ' '.join(why.split())))
                        notes.append('desc of %s kept in %s (a comment changes the code generation of %s)' % (name, DESC, where[name]))
            v = sh(['make', '-s', 'verify'], env=env)
        if r.returncode or 'MATCH' not in v.stdout:
            restore(); status = 'failed'; msg = 'make split/verify failed after %d renames; all restored' % len(done); done = []
            fixes = []; FX = [r[:4] + ['todo'] if len(r) >= 5 and r[4] == 'done' else r for r in FX]
        else: status = 'done'
    for x in B:
        if x['id'] == bid: x['status'] = status; x['renames'] = str(len(done))
    bundles_write(B)
    if FX: open(FIXES, 'w').write(''.join('\t'.join(r) + '\n' for r in FX if r != ['']))
    os.makedirs('build/naming', exist_ok=True)
    with open('build/naming/%s.result.txt' % bid, 'w') as f:
        f.write('bundle %s: %s, %d renamed, %d rejected, %d skipped\n' % (bid, status, len(done), len(bad), len(skipped)))
        for a, name, conf, why in done: f.write('renamed 0x%x %s (%s; %s): %s\n' % (a, name, conf, evidence.get(a, ''), why))
        for x in bad: f.write('rejected %s\n' % x)
        for x in skipped: f.write('skipped %s\n' % x)
        for x in fixes: f.write('fixed %s\n' % x)
        for x in notes: f.write(x + '\n')
        if msg: f.write(msg + '\n')
    paths = ['src', 'include', 'nonmatching', 'calib', 'port', 'docs/QUEUE.md', 'config/symbol_addrs.txt', 'config/funcs_exclude.txt', 'config/native_fightpath.txt', DESC, BUN, FIXES]
    sh(['git', 'add', '--'] + [p for p in paths if os.path.exists(p)])
    body = '\n'.join('0x%x %s (%s; %s)' % (a, n, c, evidence.get(a, '')) for a, n, c, _ in done)
    if fixes: body += '\n\nFixes from the user\'s review (config/naming_fixes.tsv):\n' + '\n'.join(fixes)
    us = sorted({unit_name(a) for a, *_ in done}) or ['-']
    sh(['git', 'commit', '-q', '-m', 'naming: %s (bundle %s, %s): %d renamed, %d rejected, %d skipped%s%s\n\n%s\n\nCo-Authored-By: Claude %s 5.5 <noreply@anthropic.com>' % (
        ', '.join(us[:4]) + (' +%d' % (len(us) - 4) if len(us) > 4 else ''), bid, b['subsystem'], len(done), len(bad), len(skipped), ', %d fixed' % len(fixes) if fixes else '', (' (' + msg + ')') if msg else '', body,
        {'opus': 'Opus', 'haiku': 'Haiku'}.get(os.environ.get('NAMING_MODEL', 'sonnet'), 'Sonnet'))])
    print('bundle %s: %s, %d renamed, %d rejected, %d skipped (build/naming/%s.result.txt)' % (bid, status, len(done), len(bad), len(skipped), bid))
    return 0 if status != 'failed' else 1

if __name__ == '__main__':
    a = sys.argv[1:]
    if not a: print(__doc__); sys.exit(2)
    if a[0] == 'build': build(int(a[a.index('--size') + 1]) if '--size' in a else 40)
    elif a[0] == 'peek': print(next((b['id'] for b in bundles_read() if b['status'] == 'todo'), 'none'))
    elif a[0] == 'context' and len(a) == 2: context(a[1])
    elif a[0] == 'apply' and len(a) == 3: sys.exit(apply(a[1], a[2]))
    elif a[0] == 'backfill': backfill()
    elif a[0] == 'status': print(dict(collections.Counter(b['status'] for b in bundles_read())))
    else: print(__doc__); sys.exit(2)
