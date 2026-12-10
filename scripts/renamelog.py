"""Rename history (calib/rename_log.tsv): every name change, so text written against old names (permuter results) can be brought up to date.
  python3 -I scripts/renamelog.py show [SINCE_EPOCH]     entries (all, or newer than SINCE)
  python3 -I scripts/renamelog.py apply SINCE FILE       print FILE with the renames newer than SINCE applied
  python3 -I scripts/renamelog.py backfill               rebuild the log from git history (calib/symbols.tsv renames, include/actor.h
                                                         `was X` member renames) plus the hand entries in HAND below; keeps nothing else
Format: time (epoch s) <TAB> kind <TAB> old <TAB> new <TAB> source, applied in time order (so a chain A -> B -> C works):
  sym     whole-word replacement (functions, globals: fn.py rename appends one per rename)
  member  `.old` / `->old` -> `.new` / `->new` (struct members: membername.py apply appends them)
  text    literal replacement (a member renamed by hand whose name is shared with another struct, e.g. g_settings.opt0)
Used by scripts/permport.py: a permuter dir's result is brought up to date with the entries newer than its text (build/permuter/<name>/since,
else base.c's mtime; a failed port is retried with the whole history). A sym entry whose old name is a current symbol is never applied; then
an address-based name (FUN_x, D_X, g_x, s_x) that is no symbol now becomes the one current name at that address (by_address)."""
import os, re, subprocess, sys, time
LOG = 'calib/rename_log.tsv'
HEAD = '# rename history (scripts/renamelog.py): time\tkind\told\tnew\tsource\n'
# renames done by hand, not through fn.py rename / membername.py (time = the commit that made them)
HAND = [('bb5eb2b41', 'text', 'g_settings.opt0', 'g_settings.arcadeMode'), ('bb5eb2b41', 'text', 'g_gameOpts.o0', 'g_gameOpts.arcadeMode'),
        ('bb5eb2b41', 'text', 'GO(o0)', 'GO(arcadeMode)'), ('1e47b1cd3', 'sym', 'func_00141980', 'com_checkEndOpDone')]

def append(kind, old, new, source, t=None):
    if old == new: return
    new_file = not os.path.exists(LOG)
    with open(LOG, 'a') as f:
        if new_file: f.write(HEAD)
        f.write('%d\t%s\t%s\t%s\t%s\n' % (int(t if t is not None else time.time()), kind, old, new, source))

def entries(since=0):
    if not os.path.exists(LOG): return []
    out = []
    for l in open(LOG):
        if l.startswith('#') or not l.strip(): continue
        r = l.rstrip('\n').split('\t')
        if len(r) >= 4 and int(r[0]) >= since: out.append((int(r[0]), r[1], r[2], r[3]))
    return sorted(out, key=lambda e: e[0])   # stable: same-second entries keep file order

def current():   # names that are symbols now (config/symbol_addrs.txt): a rename whose old name is one of them is not applied
    try: return set(re.findall(r'^(\w+) = ', open('config/symbol_addrs.txt').read(), re.M))
    except OSError: return set()
AUTO = re.compile(r'\b(FUN_|func_|D_|g_|s_)([0-9A-Fa-f]{6,8})\b')
def by_address(text, cur=None):   # an address-based name that is no symbol now -> the one current name at that address (any time: no log needed;
    # data rows named for the first time have no earlier row in calib/symbols.tsv, e.g. splat's D_9B48C0 -> g_padSlots, 0x171810)
    cur = current() if cur is None else cur; at = {}
    try:
        for m in re.finditer(r'^(\w+) = (0x[0-9A-Fa-f]+);', open('config/symbol_addrs.txt').read(), re.M): at.setdefault(int(m.group(2), 16), set()).add(m.group(1))
    except OSError: return text
    def sub(m):
        if m.group(0) in cur: return m.group(0)
        n = at.get(int(m.group(2), 16), set())
        return next(iter(n)) if len(n) == 1 else m.group(0)
    return AUTO.sub(sub, text)
def apply(text, since=0):
    cur = current()
    for _, kind, old, new in entries(since):
        if kind == 'sym' and old in cur: continue   # the old name was given to another address later (g_9bdb1a, CameraState rebase)
        if kind == 'sym': text = re.sub(r'\b%s\b' % re.escape(old), new, text)
        elif kind == 'member': text = re.sub(r'(->|\.)(\s*)%s\b' % re.escape(old), lambda m: m.group(1) + m.group(2) + new, text)
        elif kind == 'text': text = text.replace(old, new)
    return by_address(text, cur)

def git(*a): return subprocess.run(['git', *a], capture_output=True, text=True).stdout
def backfill():
    E = []
    funcs = {int(l.split('\t')[0], 16) for l in open('build/fp.tsv') if not l.startswith('addr')} if os.path.exists('build/fp.tsv') else set()
    auto = re.compile(r'^(FUN|func|g|D|s|jtbl)_[0-9a-fA-F]{6,8}$')
    t = 0; rem = add = None; seen = set()
    def flush():
        if rem is None: return
        for a, new in add.items():
            old = rem.get(a)
            if old is None:   # a new row: fn.py rename of a function that had no row yet (its old name is FUN_<addr>)
                if a in funcs and not auto.match(new): old = 'FUN_%08x' % a
                else: continue
            if old in add.values(): continue   # the name moved to another address (struct rebase), not a rename
            if old != new and (old, new) not in seen: seen.add((old, new)); E.append((t, 'sym', old, new, 'git calib/symbols.tsv'))
    for l in git('log', '--reverse', '-p', '-U0', '--no-renames', '--format=@@C %ct', '--', 'calib/symbols.tsv').split('\n'):
        if l.startswith('@@C '): flush(); t = int(l.split()[1]); rem, add = {}, {}; continue
        m = re.match(r'^([+-])(0x[0-9A-Fa-f]+)\t(\w+)', l)
        if m and rem is not None: (rem if m.group(1) == '-' else add)[int(m.group(2), 16)] = m.group(3)
    flush()
    for l in git('log', '--reverse', '-p', '-U0', '--format=@@C %ct', '--', 'include/actor.h').split('\n'):
        if l.startswith('@@C '): t = int(l.split()[1]); continue
        m = re.match(r'^\+\s+[\w ]+?\s+\**(\w+)(?:\[[^\]]*\])*;\s*/\* 0x[0-9A-Fa-f]+ was (\w+) ', l)
        if m and m.group(1) != m.group(2) and (m.group(2), m.group(1)) not in seen:
            seen.add((m.group(2), m.group(1))); E.append((t, 'member', m.group(2), m.group(1), 'git include/actor.h'))
    for c, kind, old, new in HAND: E.append((int(git('log', '-1', '--format=%ct', c).strip() or time.time()), kind, old, new, 'hand ' + c))
    cur = set(re.findall(r'^(\w+) = ', open('config/symbol_addrs.txt').read(), re.M))
    E = [e for e in E if not (e[1] == 'sym' and e[2] in cur)]   # an old name that is a symbol again (g_9bdb1a after the CameraState rebase): leave it
    E.sort(key=lambda e: e[0])
    with open(LOG, 'w') as f:
        f.write(HEAD)
        for e in E: f.write('%d\t%s\t%s\t%s\t%s\n' % e)
    print('%s: %d entries (%s)' % (LOG, len(E), ', '.join('%s %d' % (k, sum(1 for e in E if e[1] == k)) for k in ('sym', 'member', 'text'))))

if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['show']:
        for e in entries(int(a[1]) if len(a) > 1 else 0): print('%d\t%s\t%s\t%s' % e)
    elif a[:1] == ['apply'] and len(a) == 3: sys.stdout.write(apply(open(a[2]).read(), int(a[1])))
    elif a == ['backfill']: backfill()
    else: print(__doc__); sys.exit(2)
