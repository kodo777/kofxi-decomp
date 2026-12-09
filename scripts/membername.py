"""Member naming tier: names for the offset-named members of struct Actor (include/actor.h: s002, b8c, h3a4, ...), run like the function
naming tier (scripts/naming.py, docs/TOOLS.md "Naming tier"): batch.sh `--tier members N` gives each bundle to $NAMING_MODEL, which writes
proposals only; batch.sh then runs `KOFXI_NAMING_APPLY=1 membername.py apply`, which validates, renames, compiles, verifies and commits.
  python3 -I scripts/membername.py build [--size N]   bundles of offset-named members (offset order, N = 20) -> config/member_bundles.tsv;
                                                      existing rows are kept, new bundles are numbered after the highest id
  python3 -I scripts/membername.py peek | status
  python3 -I scripts/membername.py context ID         write build/members/ID.md (the agent's instructions and evidence)
  KOFXI_NAMING_APPLY=1 python3 -I scripts/membername.py apply ID PROPOSALS.tsv
Proposals: old<TAB>new<TAB>confirmed|likely|guess<TAB>reason (one sentence). Apply, per accepted member: the declaration in include/actor.h
(its comment becomes `0xOFF was OLD (conf): reason | old comment`) and every `->old` / `.old` in src/ and nonmatching/ are renamed, then each
touched file is compiled; a file that fails to compile used another struct's member of the same name, so it is reverted and compiled again;
if it still fails (both structs in one file) or a header other than actor.h uses the name, the member is rejected. Then make split + make
verify (parallel: actor.h rebuilds every unit); not MATCH -> everything restored, bundle `failed`. Result: build/members/ID.result.txt,
commit `members: bundle ID (Actor): k renamed, j rejected`."""
import collections, glob, os, re, subprocess, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
PY = sys.executable
HDR, BUN, STRUCT = 'include/actor.h', 'config/member_bundles.tsv', 'Actor'
OFFNAME = re.compile(r'^[sfhbicw][0-9a-f]{2,3}$')          # census names: type letter + offset (and the older s18)
NEWNAME = re.compile(r'^[a-z][A-Za-z0-9]{1,23}$')           # lowerCamelCase, 2..24 chars
RESERVED = set('auto break case char const continue default do double else enum extern float for goto if int long register return short '
               'signed sizeof static struct switch typedef union unsigned void volatile while asm inline'.split())
CONVENTION = """Convention: lowerCamelCase, 2..24 characters, the member's meaning (not its type): e.g. `facing`, `hitstopTimer`, `comboCount`,
`stateFlags`, `animFrame`, `posX`/`velY` for vector parts, `isAirborne` for a 0/1 flag. Counters/timers end in Count/Timer, bit words in
Flags/Bits. A member whose meaning you cannot tell from the evidence: leave it out (no proposal) rather than invent one; `guess` is fine
when the evidence points one way but is thin. Two members must not get the same name; names already in the struct are listed below."""

def members():
    """[(name, offset, line_index, line)] of struct Actor's members (pad/unk arrays excluded)."""
    L = open(HDR).read().split('\n'); out = []
    for i, l in enumerate(L):
        m = re.match(r'\s+[A-Za-z_][\w ]*?\**\s*\b([a-z]\w*)(\[[^]]*\])*;\s*/\* 0x([0-9A-Fa-f]+)', l)
        if m and not m.group(1).startswith(('pad', 'unk')): out.append((m.group(1), int(m.group(3), 16), i, l))
    return out
def bundles_read():
    if not os.path.exists(BUN): return []
    return [dict(zip(('id', 'struct', 'status', 'renames', 'members'), l.rstrip('\n').split('\t'))) for l in open(BUN) if l.strip() and not l.startswith('#')]
def bundles_write(B):
    with open(BUN, 'w') as f:
        f.write('# member naming bundles (scripts/membername.py): id struct status renames members\n')
        for b in B: f.write('\t'.join(b[k] for k in ('id', 'struct', 'status', 'renames', 'members')) + '\n')
def sh(args, **k): return subprocess.run(args, capture_output=True, text=True, **k)
def symnames():
    return {int(m.group(2), 16): m.group(1) for m in (re.match(r'(\w+) = 0x([0-9A-Fa-f]+);', l) for l in open('config/symbol_addrs.txt')) if m}
def tok(name): return re.compile(r'(->|\.)\s*%s\b' % re.escape(name))
def code_files(): return sorted(glob.glob('src/*.c') + glob.glob('nonmatching/*.c'))
def header_files(): return sorted(f for f in glob.glob('include/*.h') + glob.glob('src/*.h') if f != HDR)

def build(size):
    B = bundles_read(); taken = {m for b in B if b['status'] in ('todo', 'done') for m in b['members'].split(',')}
    todo = [n for n, o, i, l in members() if OFFNAME.match(n) and n not in taken]
    k = max([int(b['id'][1:]) for b in B] or [0])
    for j in range(0, len(todo), size):
        k += 1; B.append(dict(id='m%03d' % k, struct=STRUCT, status='todo', renames='0', members=','.join(todo[j:j + size])))
    bundles_write(B); print('%d offset-named %s members in %d new bundles; %d bundles in all' % (len(todo), STRUCT, (len(todo) + size - 1) // size, len(B)))

def enclosing(t, pos):
    """name of the function definition the position is in (the last definition line before it)."""
    best = None
    for m in re.finditer(r'^[A-Za-z_][^\n;=(]*\b(\w+)\s*\([^;{]*\)\s*\{', t[:pos], re.M): best = m.group(1)
    return best or '?'
def context(bid):
    b = next((x for x in bundles_read() if x['id'] == bid), None)
    if not b: sys.exit('no bundle %s' % bid)
    M = {n: (o, l) for n, o, i, l in members()}; N = symnames()
    cen = {int(r[0], 16): r for r in (l.rstrip('\n').split('\t') for l in open('docs/actor/actor_census.tsv')) if r[0].startswith('0x')}
    nm = lambda f: N.get(int(f[4:], 16), f) if re.match(r'FUN_[0-9a-f]{8}$', f) else f
    files = {f: open(f).read() for f in code_files()}
    out = ['# Member naming bundle %s: struct %s (include/actor.h)' % (bid, STRUCT), '',
           'Task: propose a name for each member below of `struct Actor`, the fighter object (0x60C bytes; the work area of the Actor tasks,',
           'see the comment at the top of include/actor.h). Write ONLY the proposals file named in your prompt, one line per member you name:',
           '`old<TAB>new<TAB>confirmed|likely|guess<TAB>reason` (reason: one sentence; it is kept in the member\'s comment). Change no other file.',
           'You may Read/Grep the sources (src/, include/, docs/ACTOR-CENSUS.md) and run `python3 -I scripts/fn.py info ADDR`.', '', CONVENTION, '',
           'Names already in the struct: ' + ', '.join(sorted(n for n in M if not OFFNAME.match(n))), '']
    for n in b['members'].split(','):
        if n not in M: out += ['## %s (gone: renamed or removed since the bundle was built; skip it)' % n, '']; continue
        o, l = M[n]; c = cen.get(o)
        out += ['## %s (0x%03X)' % (n, o), '```c', l.strip(), '```']
        if c: out.append('census: widths %s, %s loads, %s stores, %s functions (ops %s); examples: %s' % (c[1], c[2], c[3], c[4], c[8] if len(c) > 8 else '-',
                                                                                                    ' '.join(nm(x) for x in c[6].split())))
        uses = []
        for f, t in files.items():
            for m in tok(n).finditer(t):
                ls = t.rfind('\n', 0, m.start()) + 1; le = t.find('\n', m.end())
                uses.append((enclosing(t, m.start()), f, t[ls:le].strip()))
        by = collections.OrderedDict()
        for fn, f, line in uses: by.setdefault((fn, f), []).append(line)
        out.append('uses by name: %d in %d functions%s' % (len(uses), len(by), ' (some may be another struct\'s member of the same name)' if uses else ''))
        for (fn, f), lines in list(by.items())[:8]:
            out.append('- %s (%s): %s' % (fn, f, ' | '.join(dict.fromkeys(lines[:3]))[:300]))
        out.append('')
    os.makedirs('build/members', exist_ok=True); p = 'build/members/%s.md' % bid
    open(p, 'w').write('\n'.join(out) + '\n'); print(p)

def compiles(f, env):
    if f.startswith('src/'):
        o = 'build/src/%s.o' % os.path.basename(f)
        if os.path.exists(o): os.remove(o)
        return sh(['make', '-s', o], env=env).returncode == 0
    os.makedirs('build/membercheck', exist_ok=True)
    return sh(['scripts/gap.sh', 'mwcps2-3.0.1b198-051011', os.path.abspath(f), 'build/membercheck/%s.o' % os.path.basename(f), '-O4,p',
               '-i', R + '/src', '-i', R + '/include'], env=env).returncode == 0

def apply(bid, path):
    if os.environ.get('KOFXI_NAMING_APPLY') != '1': sys.exit('apply is run by batch.sh only (KOFXI_NAMING_APPLY=1)')
    if sh(['git', 'status', '--porcelain', '--untracked-files=no']).stdout.strip(): sys.exit('tree not clean')
    B = bundles_read(); b = next((x for x in B if x['id'] == bid), None)
    if not b: sys.exit('no bundle %s' % bid)
    env = dict(os.environ, BATCH_RUNNING='1')
    inb = set(b['members'].split(',')); M = {n: (o, i) for n, o, i, l in members()}
    good, bad, seen = [], [], set()
    for l in (open(path).read().split('\n') if os.path.exists(path) else []):
        if not l.strip() or l.startswith('#'): continue
        f = l.split('\t')
        if len(f) < 3: bad.append('malformed: %s' % l[:60]); continue
        old, new, conf = f[0].strip(), f[1].strip(), f[2].strip(); why = ' '.join(f[3].split()) if len(f) > 3 else ''
        err = ('not in the bundle' if old not in inb else 'no longer a member' if old not in M else 'bad confidence' if conf not in ('confirmed', 'likely', 'guess')
               else 'bad name style (lowerCamelCase, 2..24 chars)' if not NEWNAME.match(new) else 'reserved word' if new in RESERVED
               else 'name already in the struct' if new in M or new in seen else 'a macro of that name exists' if sh(['grep', '-rqw', '#define %s' % new, 'src', 'include']).returncode == 0 else '')
        if err: bad.append('%s %s: %s' % (old, new, err)); continue
        seen.add(new); good.append((old, new, conf, why))
    def restore():
        sh(['git', 'restore', '--source=HEAD', '--staged', '--worktree', '--', 'src', 'include', 'nonmatching'])
    done = []
    for old, new, conf, why in good:
        hdr_uses = [h for h in header_files() if tok(old).search(open(h).read())]
        if hdr_uses: bad.append('%s %s: used in %s (rename by hand)' % (old, new, ' '.join(hdr_uses))); continue
        H = open(HDR).read().split('\n'); o, i = M[old]; line0 = H[i]
        cm = re.search(r'/\* 0x[0-9A-Fa-f]+\s*(.*?)\s*\*/\s*$', line0)
        rest = cm.group(1) if cm else ''
        H[i] = re.sub(r'\b%s\b(?=(\[[^]]*\])*;)' % re.escape(old), new, line0, count=1)
        H[i] = re.sub(r'/\*.*\*/\s*$', '/* 0x%03X was %s (%s): %s%s */' % (o, old, conf, why.replace('*/', '* /'), (' | ' + rest) if rest else ''), H[i])
        open(HDR, 'w').write('\n'.join(H))
        orig = {}
        for f in code_files():
            t = open(f).read()
            if tok(old).search(t): orig[f] = t; open(f, 'w').write(tok(old).sub(lambda m: m.group(1) + new, t))
        failing = [f for f in orig if not compiles(f, env)]
        for f in failing: open(f, 'w').write(orig[f])          # another struct's member of the same name: keep this file's spelling
        still = [f for f in failing if not compiles(f, env)]
        if still:
            for f, t in orig.items(): open(f, 'w').write(t)
            H[i] = line0; open(HDR, 'w').write('\n'.join(H))
            for f in still: compiles(f, env)
            bad.append('%s %s: %s uses both Actor and another struct with that member (rename by hand)' % (old, new, ' '.join(still))); continue
        done.append((old, new, conf, why, len(orig) - len(failing)))
    status = 'empty'
    if done:
        r = sh(['make', '-s', 'split'], env=env)
        v = sh(['make', '-s', '-j%d' % (os.cpu_count() or 4), 'verify'], env=env)
        if r.returncode or 'MATCH' not in v.stdout:
            restore(); sh(['make', '-s', 'split'], env=env); status = 'failed'; msg = 'make split/verify failed after %d renames; all restored' % len(done); done = []
        else: status = 'done'; msg = ''
    else: msg = ''
    for x in B:
        if x['id'] == bid: x['status'] = status; x['renames'] = str(len(done))
    bundles_write(B)
    os.makedirs('build/members', exist_ok=True)
    with open('build/members/%s.result.txt' % bid, 'w') as f:
        f.write('bundle %s: %s, %d renamed, %d rejected\n' % (bid, status, len(done), len(bad)))
        for old, new, conf, why, nf in done: f.write('renamed %s -> %s (%s, %d files): %s\n' % (old, new, conf, nf, why))
        for x in bad: f.write('rejected %s\n' % x)
        if msg: f.write(msg + '\n')
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import renamelog   # rename history (permport.py ports old-name permuter results)
    for x in done: renamelog.append('member', x[0], x[1], 'membername.py %s' % bid)
    sh(['git', 'add', '--', 'src', 'include', 'nonmatching', BUN] + ([renamelog.LOG] if done else []))
    body = '\n'.join('%s -> %s (%s)' % (o, n, c) for o, n, c, _, _ in done)
    sh(['git', 'commit', '-q', '-m', 'members: bundle %s (%s): %d renamed, %d rejected%s\n\n%s\n\nCo-Authored-By: Claude Sonnet 5.5 <noreply@anthropic.com>' % (
        bid, STRUCT, len(done), len(bad), (' (' + msg + ')') if msg else '', body)])
    print('bundle %s: %s, %d renamed, %d rejected (build/members/%s.result.txt)' % (bid, status, len(done), len(bad), bid))
    return 0 if status != 'failed' else 1

if __name__ == '__main__':
    a = sys.argv[1:]
    if not a: print(__doc__); sys.exit(2)
    if a[0] == 'build': build(int(a[a.index('--size') + 1]) if '--size' in a else 20)
    elif a[0] == 'peek': print(next((b['id'] for b in bundles_read() if b['status'] == 'todo'), 'none'))
    elif a[0] == 'status':
        c = collections.Counter(b['status'] for b in bundles_read()); print(', '.join('%d %s' % (v, k) for k, v in sorted(c.items())) or 'no bundles')
    elif a[0] == 'context' and len(a) == 2: context(a[1])
    elif a[0] == 'apply' and len(a) == 3: sys.exit(apply(a[1], a[2]))
    else: print(__doc__); sys.exit(2)
