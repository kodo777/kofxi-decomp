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
scenario failure). The chosen rows go to build/test-batch/fixture.txt. Exit 0 written, 2 usage / not the test worktree, 3 a
role cannot be filled."""
import os, re, subprocess, sys

PCT = {'structural': [50.0, 70.0, 85.0, 92.0], 'register': [96.0, 98.0, 99.2, 99.6]}
NTODO = 4


def main(a):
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

    for a in take('sibling', 1, lambda a: a in sib): roles.append((a, 'sibling', 'deferred', None))
    for a, p in zip(take('structural', 4, lambda a: kind.get(a) == 'structural', lambda a: a in sib), PCT['structural']):
        roles.append((a, 'structural', 'parked', p))
    # rows whose function has a named parameter first: the colortier scenario picks one of them (scripts/tb_pick.py colortier)
    def named_param(a):
        f = 'nonmatching/fun_%08x.c' % a
        d = re.search(r'^\w[^\n]*\bFUN_%08x\(([^()]*)\)\s*\n\{' % a, open(f).read(), re.M) if os.path.exists(f) else None
        return bool(d and d.group(1).strip() not in ('', 'void'))
    for a, p in zip(take('register', 4, lambda a: kind.get(a) == 'register', named_param), PCT['register']): roles.append((a, 'register', 'parked', p))
    for a in take('todo', NTODO, lambda a: True): roles.append((a, 'todo', 'todo', None))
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
    print('fixture: %d rows (%s), %d other open rows set to skip' % (len(roles), ', '.join('%s %d' % (r, sum(1 for t in roles if t[1] == r))
          for r in ('todo', 'structural', 'register', 'sibling')), len(opened) - len(roles)))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
