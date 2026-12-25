#!/usr/bin/env python3
"""portguard.py PRE_SHA ADDR : the port-row guard of a batch item (batch.sh run_item, after make verify; 2026-12-25 rule).

When the item changed the saved attempt nonmatching/<unit>.c of a unit with a config/port_verified.tsv or config/port_pending.tsv row,
the row's mipsdiff recheck (stored recipe, config/port_recipes.tsv) runs before the change may stand:
  - 0 differences: the change stands; the rechecked rows are committed (`port: recheck after ADDR`).
  - differences, or the recheck did not run or finish: the previous attempt (PRE_SHA's nonmatching/<unit>.c), its queue_pct value and
    the port tables are restored; the rejected attempt goes to build/rejected/<stamp>-<unit>.c with the recheck summary in
    build/rejected/<stamp>-<unit>.txt; the row's note starts with "higher score rejected: behaviour differs (...)"; one commit
    `port: ADDR change rejected: behaviour differs from the original (mipsdiff)`.
A match (src/<unit>.c, byte-identical) or an unchanged attempt needs nothing. Exit 0 always unless the tree cannot be put back (exit 3:
batch.sh stops); every outcome is one line on stdout.
"""
import os, re, subprocess, sys, time

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
PORT = ['config/port_verified.tsv', 'config/port_pending.tsv', 'config/port_uninit.tsv', 'config/port_recipes.tsv']
TMO = int(os.environ.get('PORTGUARD_TIMEOUT', '3600'))


def sh(*a, **k): return subprocess.run(list(a), capture_output=True, text=True, **k)


def show(sha, path):
    r = sh('git', 'show', '%s:%s' % (sha, path)); return r.stdout if r.returncode == 0 else None


def has_row(unit):
    for f in PORT[:2]:
        if os.path.exists(f) and any(l.split('\t')[0] == unit for l in open(f)): return True
    return False


def main():
    if len(sys.argv) != 3: print(__doc__, file=sys.stderr); return 2
    pre, addr = sys.argv[1], int(sys.argv[2], 16)
    unit = 'fun_%08x' % addr; nm = 'nonmatching/%s.c' % unit
    if not has_row(unit) and not any((show(pre, f) or '').startswith(unit + '\t') or ('\n%s\t' % unit) in (show(pre, f) or '') for f in PORT[:2]):
        return 0
    if os.path.exists('src/%s.c' % unit): print('portguard: %s matched (byte-identical): no recheck' % unit); return 0
    old = show(pre, nm)
    new = open(nm).read() if os.path.exists(nm) else None
    if new is None or old == new: return 0
    print('portguard: %s attempt changed and has a port row: mipsdiff recheck (stored recipe, timeout %d s)' % (unit, TMO), flush=True)
    try:
        r = subprocess.run([sys.executable, '-I', '-u', 'scripts/mipsdiff/mipsdiff.py', 'recheck', unit], capture_output=True, text=True, timeout=TMO)
        out = r.stdout + r.stderr
    except subprocess.TimeoutExpired as e:
        out = ((e.stdout or b'').decode(errors='replace') if isinstance(e.stdout, bytes) else (e.stdout or '')) + '\nrecheck timed out after %d s' % TMO
    lines = [l for l in out.splitlines() if 'progress' not in l]
    m = [re.search(r'runs in .*?(\d+) differences', l) for l in lines]
    nd = [int(x.group(1)) for x in m if x]
    summary = next((l.strip() for l in lines if 'runs in' in l), lines[-1].strip() if lines else 'no output')
    if nd and nd[-1] == 0:
        ch = [f for f in PORT if sh('git', 'diff', '--quiet', '--', f).returncode]
        if ch:
            sh('git', 'add', *ch)
            sh('git', 'commit', '-q', '-m', 'port: recheck after 0x%X (attempt changed; behaviour unchanged)\n\n%s\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>' % (addr, summary))
        print('portguard: %s behaviour unchanged: %s' % (unit, summary)); return 0
    why = ('%d differences' % nd[-1]) if nd else 'recheck did not run or finish'
    stamp = time.strftime('%Y%m%d-%H%M%S'); os.makedirs('build/rejected', exist_ok=True)
    base = 'build/rejected/%s-%s' % (stamp, unit)
    open(base + '.c', 'w').write(new)
    d = subprocess.run(['diff', '-u', '--label', 'kept (%s)' % pre[:9], '--label', 'rejected', '-', base + '.c'], input=old or '', capture_output=True, text=True).stdout
    open(base + '.txt', 'w').write('%s 0x%X: change rejected, %s\nrecheck: %s\n\n%s\n\n--- attempt diff ---\n%s'
                                   % (unit, addr, why, summary, '\n'.join(l for l in lines if 'DIFFERENCE' in l or 'VERIF' in l or 'NOT RUN' in l)[:6000], d))
    # put back the previous attempt, its % and the port tables
    if old is None: os.remove(nm)
    else: open(nm, 'w').write(old)
    for f in PORT:
        t = show(pre, f)
        if t is not None: open(f, 'w').write(t)
    pp = show(pre, 'config/queue_pct.tsv')
    if pp is not None:
        pv = next((l for l in pp.splitlines() if l.lower().startswith('0x%x\t' % addr)), None)
        L, k = open('config/queue_pct.tsv').read().splitlines(), '0x%x\t' % addr
        i = next((j for j, l in enumerate(L) if l.lower().startswith(k)), None)
        if i is not None and pv: L[i] = pv                # in place (the file's order kept)
        elif i is not None: del L[i]
        elif pv: L.append(pv)
        open('config/queue_pct.tsv', 'w').write('\n'.join(L) + '\n')
    q = open('docs/QUEUE.md').read().split('\n')
    for i, l in enumerate(q):
        c = l.split('|')
        if len(c) > 10 and c[2].strip().lower() == '0x%x' % addr:
            c[9] = ' higher score rejected: behaviour differs (%s, %s) / %s ' % (why, base + '.txt', c[9].strip()); q[i] = '|'.join(c)
    open('docs/QUEUE.md', 'w').write('\n'.join(q))
    paths = [nm, 'config/queue_pct.tsv', 'docs/QUEUE.md'] + [f for f in PORT if os.path.exists(f)]
    sh('git', 'add', '--', *[p for p in paths if os.path.exists(p) or sh('git', 'ls-files', '--error-unmatch', p).returncode == 0])
    c = sh('git', 'commit', '-q', '-m', 'port: 0x%X change rejected: behaviour differs from the original (mipsdiff)\n\n%s; recheck: %s\nRejected attempt: %s.c\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>' % (addr, why, summary, base))
    if c.returncode or sh('git', 'status', '--porcelain', '--', *paths).stdout.strip():
        print('portguard: !!!!!! %s: could not commit the restored attempt (%s)' % (unit, (c.stderr or '').strip()[:200])); return 3
    print('portguard: %s change REJECTED (%s): previous attempt kept, rejected one in %s.c' % (unit, why, base)); return 0


if __name__ == '__main__':
    sys.exit(main())
