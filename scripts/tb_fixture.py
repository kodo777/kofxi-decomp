#!/usr/bin/env python3
"""The test-batch fixture queue: fixed states for a fixed set of rows, so matching progress cannot fail a scenario.

usage: python3 -I scripts/tb_fixture.py [--dry-run]      (in the test-batch worktree only: build/test-batch/wt)

The scenarios of scripts/test-batch.sh run batch.sh and fn.py against docs/QUEUE.md and the files around it, and used to take
whatever rows the live queue held: a scenario failed when matching left no row of the kind it needed (a parked row at 50-90%,
a register-only row at >= 99%, a todo row, a row matched by a merged PR). This script rewrites those files in the worktree:

  role          rows  chosen among the open rows with an attempt (nonmatching/<unit>.c, no src/<unit>.c), by address
  todo          4     any                                           status todo
  structural    4     docs/PARKED.tsv kind structural, the first    status parked, best % 50, 70, 85, 92
                      one with a matched sibling (similar.py >= 0.45, a `match:` commit) when any has one
  register      4     docs/PARKED.tsv kind register                 status parked, best % 96, 98, 99.2, 99.6 (4: the permute group's parked-turn check needs 4 candidates)
  sibling       1     a matched sibling, any kind                   status deferred (the rule-1 reopen scenario)
  every other open row                                              status skip (no tier picks it; pre-flight revives no skip row)

Every fixture row's queue note becomes 'test fixture: ROLE' (a live note naming an untried change would reorder the parked
pick), its % is written to config/queue_pct.tsv and docs/PARKED.tsv (best_pct, status), config/parked_attempts.tsv keeps only
its header (no row attempted in any phase), config/parked_order.txt only its comments (no listed row, no `only` line).
The roles are filled by property, not taken from the live statuses or percentages, so they exist as long as the project has
that many open rows of each kind; a role that cannot be filled stops the run with exit 3 and says which (a setup error, not a
scenario failure). When the open rows with an attempt cannot fill the roles (the project matched most of its saved attempts: 2026-12-27, 2 left),
the fixture first tops up (a test commit): recently matched single-function units with no data ranges and no human-only table
entry (gap_pad, size_small/large, dstrip_units) are turned back into saved attempts in the worktree (src/ -> nonmatching/ with
a NON-MATCHING header, cfiles row dropped, queue status parked, split and make verify MATCH): docs/PARKED.tsv kind register
first (too few: structural ones relabelled register in the worktree's PARKED.tsv), then structural, then any. The chosen rows go to build/test-batch/fixture.txt. Exit 0 written, 2 usage / not the test worktree, 3 a
role cannot be filled."""
import datetime, os, re, subprocess, sys

PCT = {'structural': [50.0, 70.0, 85.0, 92.0], 'register': [96.0, 98.0, 99.2, 99.6]}
NTODO = 4


def sh(*c):
    r = subprocess.run(list(c), capture_output=True, text=True)
    if r.returncode: print('tb_fixture: %s failed:\n%s' % (' '.join(c), (r.stdout + r.stderr)[-1500:]), file=sys.stderr); sys.exit(3)
    return r.stdout


def topup(L, rows, kind, want):
    """turn matched units back into saved attempts (in the test worktree only): want = {'register': n, 'structural': n, 'any': n}"""
    cf = [l for l in open('config/cfiles.tsv')]
    crow = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in cf if not l.startswith('#')}
    human = set()
    for f in ('config/gap_pad.tsv', 'config/size_small.txt', 'config/size_large.txt', 'config/dstrip_units.txt'):
        if os.path.exists(f): human |= {l.split()[0] for l in open(f) if l.strip() and not l.startswith('#')}
    addrs = sorted(rows)
    def single(a, e): return sum(1 for x in addrs if a <= x < e) == 1
    cand = []
    for subj in sh('git', 'log', '--format=%s', '--grep=^match:', '-n', '1000').splitlines():
        m = re.search(r'\((0x[0-9A-Fa-f]+)\)', subj)
        if not m: continue
        a = int(m.group(1), 16); u = 'fun_%08x' % a; r = crow.get(u)
        if a in rows and r and len(r) == 3 and u not in human and os.path.exists('src/%s.c' % u) and single(a, int(r[2], 16)) \
                and rows[a][1][8] == 'matched' and a not in [c for c, _ in cand]:
            cand.append((a, kind.get(a, '-')))
    pick, relabel = [], []
    for k, n in (('register', want.get('register', 0)), ('structural', want.get('structural', 0)), ('any', want.get('any', 0))):
        got = [a for a, k_ in cand if a not in pick and (k == 'any' or k_ == k)][:n]
        pick += got
        if k == 'register' and len(got) < n:      # too few register-kind units: structural ones relabelled register (worktree only)
            more = [a for a, k_ in cand if a not in pick and k_ == 'structural'][:n - len(got)]
            pick += more; relabel += more
    if not pick: return 0
    drop = {'fun_%08x' % a for a in pick}
    for a in pick:
        u = 'fun_%08x' % a
        body = open('src/%s.c' % u).read()
        open('nonmatching/%s.c' % u, 'w').write('/* NON-MATCHING best attempt: test fixture (scripts/tb_fixture.py): a matched unit turned back into an attempt */\n' + body)
        os.unlink('src/%s.c' % u)
        i, c = rows[a]; c[8] = 'parked'; L[i] = '| ' + ' | '.join(c[1:10]) + ' |'
    if relabel:
        out = []
        for l in open('docs/PARKED.tsv'):
            f = l.rstrip('\n').split('\t')
            if f[0].startswith('0x') and int(f[0], 16) in relabel: f[4] = 'register'; l = '\t'.join(f) + '\n'
            out.append(l)
        open('docs/PARKED.tsv', 'w').write(''.join(out))
    open('config/cfiles.tsv', 'w').write(''.join(l for l in cf if l.split('\t')[0] not in drop))
    open('docs/QUEUE.md', 'w').write('\n'.join(L))
    sh(sys.executable, '-I', 'scripts/gen_splat_yaml.py'); sh('make', '-s', 'split')
    v = sh('make', '-s', 'verify')
    if 'MATCH: image is byte-identical' not in v: print('tb_fixture: top-up broke make verify', file=sys.stderr); sys.exit(3)
    # every generated file split rewrites goes into the commit (symbol_addrs.txt was left out: every later scenario's
    # tree-clean check then failed on it, test-batch --full 2026-12-28)
    sh('git', 'add', '-A', 'src', 'nonmatching', 'config/cfiles.tsv', 'config/splat.yaml', 'config/symbol_addrs.txt',
       'docs/QUEUE.md', 'docs/PARKED.tsv')
    sh('git', 'commit', '-qm', 'test: fixture top-up: %d matched units turned back into attempts (scripts/tb_fixture.py)' % len(pick))
    left = sh('git', 'status', '--porcelain', '--untracked-files=no').strip()
    if left: print('tb_fixture: tree not clean after the top-up commit:\n' + left, file=sys.stderr); sys.exit(3)
    print('fixture top-up: %d matched units turned back into saved attempts (%s)%s' % (len(pick), ' '.join('0x%x' % a for a in pick),
          '; relabelled register: %s' % ' '.join('0x%x' % a for a in relabel) if relabel else ''), flush=True)
    return len(pick)


def pguard_topup(L, rows):
    """the port-guard role (scripts/tb_pick.py pguard): when no open row qualifies (the queue matched out, 2026-12-28), one matched
    single-function unit with a mipsdiff recipe in config/port_recipes.tsv, its base images here and a recorded recheck <= PGUARD_MAX_S
    is turned back into an attempt (worktree only) with a port_verified row for that source; the recheck runs the matched C, so it
    reproduces. Returns the address or None."""
    import hashlib
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__))))
    import tb_pick
    secs = tb_pick.recheck_secs()
    crow = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open('config/cfiles.tsv') if not l.startswith('#')}
    human = set()
    for f in ('config/gap_pad.tsv', 'config/size_small.txt', 'config/size_large.txt', 'config/dstrip_units.txt'):
        if os.path.exists(f): human |= {l.split()[0] for l in open(f) if l.strip() and not l.startswith('#')}
    addrs = sorted(rows); cand = []
    for l in open('config/port_recipes.tsv'):
        c = l.rstrip('\n').split('\t')
        m = re.fullmatch(r'fun_([0-9a-f]{8})', c[0])
        if not m or len(c) < 3: continue
        a = int(m.group(1), 16); u = c[0]; r = crow.get(u)
        bases = re.findall(r'--base (\S+)', c[2])
        if a not in rows or rows[a][1][8] != 'matched' or not r or len(r) != 3 or u in human or not os.path.exists('src/%s.c' % u): continue
        if sum(1 for x in addrs if a <= x < int(r[2], 16)) != 1 or not bases or not all(os.path.exists(b) for b in bases): continue
        if secs.get(a, 10 ** 9) > tb_pick.PGUARD_MAX_S: continue
        cand.append((secs[a], a, u))
    if not cand: return None
    _, a, u = sorted(cand)[0]
    body = '/* NON-MATCHING best attempt: test fixture (scripts/tb_fixture.py): a matched unit turned back into an attempt */\n' + open('src/%s.c' % u).read()
    open('nonmatching/%s.c' % u, 'w').write(body); os.unlink('src/%s.c' % u)
    i, c = rows[a]; c[8] = 'parked'; L[i] = '| ' + ' | '.join(c[1:10]) + ' |'
    open('docs/QUEUE.md', 'w').write('\n'.join(L))
    cf = [l for l in open('config/cfiles.tsv') if l.split('\t')[0] != u]   # read before the write truncates it
    open('config/cfiles.tsv', 'w').write(''.join(cf))
    sha = hashlib.sha1(body.encode()).hexdigest()[:12]
    pv = [l for l in open('config/port_verified.tsv') if l.split('\t')[0] != u]
    pv.append('%s\tmipsdiff\t%s\t-\tnonmatching/%s.c@%s\ttest fixture (scripts/tb_fixture.py): the matched C, rechecked by its recipe\n'
              % (u, datetime.date.today().isoformat(), u, sha))
    open('config/port_verified.tsv', 'w').write(''.join(pv))
    sh(sys.executable, '-I', 'scripts/gen_splat_yaml.py'); sh('make', '-s', 'split')
    v = sh('make', '-s', 'verify')
    if 'MATCH: image is byte-identical' not in v: print('tb_fixture: port-guard top-up broke make verify', file=sys.stderr); sys.exit(3)
    sh('git', 'add', '-A', 'src', 'nonmatching', 'config/cfiles.tsv', 'config/splat.yaml', 'config/symbol_addrs.txt',
       'config/port_verified.tsv', 'docs/QUEUE.md')
    sh('git', 'commit', '-qm', 'test: fixture top-up: 0x%x turned back into an attempt with a port_verified row (port-guard role)' % a)
    left = sh('git', 'status', '--porcelain', '--untracked-files=no').strip()
    if left: print('tb_fixture: tree not clean after the port-guard top-up:\n' + left, file=sys.stderr); sys.exit(3)
    print('fixture top-up: 0x%x turned back into an attempt with a port_verified row (port-guard role)' % a, flush=True)
    return a


def seed_kinds(roles, rows):
    """register-role rows whose attempt is a fixture top-up (matched code: diffkind says exact) are listed as register in
    parked_perm.py's diffkind cache (build/permuter/diffkind_cache.tsv, this worktree only), so the permute group's candidate
    checks have rows (the queue matched out, 2026-12-28)"""
    import hashlib
    dk = hashlib.sha1(open('scripts/diffkind.py', 'rb').read()).hexdigest()[:12]
    lines = []
    for a, r, s, p in roles:
        f = 'nonmatching/fun_%08x.c' % a
        if r != 'register' or not os.path.exists(f) or 'test fixture (scripts/tb_fixture.py)' not in open(f).read(200): continue
        size = int(rows[a][1][4])
        key = '%s:%d:%s' % (hashlib.sha1(open(f, 'rb').read()).hexdigest()[:16], size, dk)
        lines.append('%s\tregister 1/%d\n' % (key, size // 4))
    if lines:
        os.makedirs('build/permuter', exist_ok=True)
        with open('build/permuter/diffkind_cache.tsv', 'a') as f: f.writelines(lines)
    return len(lines)


def main(a):
    argv = list(a)   # the role loops below rebind `a` (for a in take(...)): re-exec with argv
    if a not in ([], ['--dry-run']): print(__doc__, file=sys.stderr); return 2
    dry = a == ['--dry-run']
    top = subprocess.run(['git', 'rev-parse', '--show-toplevel'], capture_output=True, text=True).stdout.strip()
    if not top.endswith('/build/test-batch/wt'):
        print('tb_fixture: refusing outside the test-batch worktree (toplevel %s)' % top, file=sys.stderr); return 2
    os.chdir(top)
    L = open('docs/QUEUE.md').read().split('\n'); rows = {}
    for i, l in enumerate(L):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 9 and c[2].startswith('0x'): rows[int(c[2], 16)] = (i, c)
    unit = lambda a: 'fun_%08x' % a
    opened = sorted(a for a, (i, c) in rows.items() if c[8] in ('todo', 'retry', 'failed', 'parked', 'deferred')
                    and os.path.exists('nonmatching/%s.c' % unit(a)) and not os.path.exists('src/%s.c' % unit(a)))
    kind = {}
    if os.path.exists('docs/PARKED.tsv'):
        for l in open('docs/PARKED.tsv'):
            if l.startswith('0x'): kind[int(l.split('\t')[0], 16)] = l.split('\t')[4]
    md = set()
    for l in subprocess.run(['git', 'log', '--format=%s', '--grep=^match:'], capture_output=True, text=True).stdout.splitlines():
        m = re.search(r'\((0x[0-9A-Fa-f]+)\)', l)
        if m: md.add(int(m.group(1), 16))
    subprocess.run([sys.executable, '-I', 'scripts/similar.py', '--open'], capture_output=True, text=True)
    sib = set()
    if os.path.exists('build/similar_open.tsv'):
        for l in open('build/similar_open.tsv'):
            p = l.rstrip('\n').split('\t')
            if len(p) > 3 and p[0].startswith('0x') and float(p[2]) >= 0.45 and int(p[3], 16) in md: sib.add(int(p[0], 16))
    used, roles, missing = set(), [], []

    def take(role, n, ok, pref=lambda a: False):
        c = [a for a in opened if a not in used and ok(a)]
        c.sort(key=lambda a: (not pref(a), a))
        got = c[:n]
        if len(got) < n: missing.append('%s: %d of %d rows (open rows with an attempt matching it: %d)' % (role, len(got), n, len(c)))
        used.update(got)
        return got

    # the port-guard row of a pguard top-up (its port_verified row is the fixture's): kept open as its own role
    pgu = {l.split('\t')[0] for l in open('config/port_verified.tsv') if '\ttest fixture (scripts/tb_fixture.py)' in l} \
        if os.path.exists('config/port_verified.tsv') else set()
    for x_ in [x for x in opened if unit(x) in pgu]: used.add(x_); roles.append((x_, 'pguard', 'parked', None))
    # the sibling row: any kind, a non-register one when there is one (the register role needs every register row it can get)
    nonreg = any(a in sib and kind.get(a) != 'register' for a in opened)
    for a in take('sibling', 1, lambda a: a in sib and (not nonreg or kind.get(a) != 'register')): roles.append((a, 'sibling', 'deferred', None))
    for a, p in zip(take('structural', 4, lambda a: kind.get(a) == 'structural', lambda a: a in sib), PCT['structural']):
        roles.append((a, 'structural', 'parked', p))
    # rows whose function has a named parameter first: the colortier scenario picks one of them (scripts/tb_pick.py colortier)
    def named_param(a):
        f = 'nonmatching/fun_%08x.c' % a
        d = re.search(r'^\w[^\n]*\bFUN_%08x\(([^()]*)\)\s*\n\{' % a, open(f).read(), re.M) if os.path.exists(f) else None
        return bool(d and d.group(1).strip() not in ('', 'void'))
    for a, p in zip(take('register', 4, lambda a: kind.get(a) == 'register', named_param), PCT['register']): roles.append((a, 'register', 'parked', p))
    for a in take('todo', NTODO, lambda a: True): roles.append((a, 'todo', 'todo', None))
    # the port-guard row first: the general top-up below turns the same recipe units into plain attempts (no port_verified row)
    if not dry and not os.environ.get('TB_FIXTURE_PG') and \
            subprocess.run([sys.executable, '-I', 'scripts/tb_pick.py', 'pguard'], capture_output=True, text=True).returncode:
        os.environ['TB_FIXTURE_PG'] = '1'
        if pguard_topup(L, rows) is not None: os.execv(sys.executable, [sys.executable, '-I', os.path.abspath(__file__)] + argv)
    if missing and not dry and not os.environ.get('TB_FIXTURE_TOPPED'):
        have = {r: sum(1 for x in opened if kind.get(x) == r and unit(x) not in pgu) for r in ('register', 'structural')}   # the port-guard row has its own role
        nr, ns = max(0, 4 - have['register']), max(0, 6 - have['structural'])
        n = topup(L, rows, kind, {'register': nr, 'structural': ns, 'any': max(0, 14 - (len(opened) - len(pgu)) - nr - ns)})
        if n:
            os.environ['TB_FIXTURE_TOPPED'] = '1'
            os.execv(sys.executable, [sys.executable, '-I', os.path.abspath(__file__)] + argv)
    if missing:
        print('tb_fixture: cannot fill the fixture (%d open rows with an attempt):' % len(opened), file=sys.stderr)
        for m in missing: print('  ' + m, file=sys.stderr)
        return 3
    role = {a: (r, s, p) for a, r, s, p in roles}
    for a in opened:
        i, c = rows[a]
        r, s, p = role.get(a, ('other', 'skip', None))
        c[8], c[9] = s, 'test fixture: %s' % r
        L[i] = '| ' + ' | '.join(c[1:10]) + ' |'
    pct = {a: p for a, (r, s, p) in role.items() if p is not None}
    if dry:
        for a_, r, s, p in sorted(roles, key=lambda t: t[0]): print('0x%x\t%s\t%s\t%s' % (a_, r, s, '' if p is None else p))
        return 0
    open('docs/QUEUE.md', 'w').write('\n'.join(L))
    q = []
    for l in open('config/queue_pct.tsv'):
        f = l.rstrip('\n').split('\t')
        if f[0].startswith('0x') and int(f[0], 16) in pct: f[1] = '%.1f' % pct[int(f[0], 16)]; l = '\t'.join(f) + '\n'
        q.append(l)
    have = {int(l.split('\t')[0], 16) for l in q if l.startswith('0x')}
    q += ['0x%x\t%.1f\n' % (a_, p) for a_, p in sorted(pct.items()) if a_ not in have]
    open('config/queue_pct.tsv', 'w').write(''.join(q))
    if os.path.exists('docs/PARKED.tsv'):
        out = []
        for l in open('docs/PARKED.tsv'):
            f = l.rstrip('\n').split('\t')
            if f[0].startswith('0x') and int(f[0], 16) in role:
                r, s, p = role[int(f[0], 16)]
                if p is not None: f[3] = '%.1f' % p
                if len(f) > 11: f[11] = s
                l = '\t'.join(f) + '\n'
            out.append(l)
        open('docs/PARKED.tsv', 'w').write(''.join(out))
    pa = [l for l in open('config/parked_attempts.tsv') if l.startswith('#')] if os.path.exists('config/parked_attempts.tsv') else []
    open('config/parked_attempts.tsv', 'w').write(''.join(pa))
    if os.path.exists('config/parked_order.txt'):
        po = [l for l in open('config/parked_order.txt') if l.startswith('#')]
        open('config/parked_order.txt', 'w').write(''.join(po))
    os.makedirs('build/test-batch', exist_ok=True)
    with open(os.path.join(os.path.dirname(top), 'fixture.txt'), 'w') as f:
        f.write('# scripts/tb_fixture.py: addr, role, status, best %% (%d open rows with an attempt; the other %d set to skip)\n'
                % (len(opened), len(opened) - len(roles)))
        for a_, r, s, p in sorted(roles, key=lambda t: t[0]): f.write('0x%x\t%s\t%s\t%s\n' % (a_, r, s, '' if p is None else p))
    nk = seed_kinds(roles, rows)
    if nk: print('fixture: %d register rows listed as register in the diffkind cache (top-up attempts are matched code)' % nk)
    print('fixture: %d rows (%s), %d other open rows set to skip' % (len(roles), ', '.join('%s %d' % (r, sum(1 for t in roles if t[1] == r))
          for r in ('todo', 'structural', 'register', 'sibling', 'pguard')), len(opened) - len(roles)))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
