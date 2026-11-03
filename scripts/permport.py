"""Port permuter score-0 results: scripts/permport.py   (run by batch.sh pre-flight; safe to run by hand with no batch running)
For every build/permuter/FUN_x/output-0-*/source.c whose unit is still a nonmatching/ attempt (no cfiles row):
  patch (diff base.c -> source.c) onto nonmatching/<unit>.c  ->  fn.py start  ->  fn.py check (all functions 100%, make verify)  ->  fn.py done  ->  commit "match: ...".
Anything that fails is rolled back completely (tree and image as before) and left pending: build/permuter/<name>/port.txt holds the sha1 of the output
that was tried and the reason, so it is not retried until a different output appears. Prints one line per candidate; exit 0 unless the rollback itself failed (exit 3).
"""
import glob, hashlib, os, re, shutil, subprocess, sys, tempfile
PY = sys.executable
def sh(cmd, **kw): return subprocess.run(cmd, capture_output=True, text=True, **kw)
def fn(*a): return sh([PY, '-I', 'scripts/fn.py', *a])
if os.path.exists('build/batch.lock') and 'BATCH_RUNNING' not in os.environ:
    try: os.kill(int(open('build/batch.lock').read().split()[0]), 0); sys.exit('a batch is running (build/batch.lock), refusing')
    except (OSError, ValueError, IndexError): pass
if sh(['git', 'status', '--porcelain']).stdout.strip(): sys.exit('working tree not clean, refusing')
units = {l.split('\t')[0] for l in open('config/cfiles.tsv')}
TRACKED = ['config/cfiles.tsv', 'config/splat.yaml', 'docs/QUEUE.md', 'config/queue_pct.tsv']
def rollback(u):
    sh(['git', 'reset', '-q', 'HEAD', '--', *TRACKED, 'nonmatching/%s.c' % u])
    sh(['git', 'checkout', '-q', '--', *TRACKED, 'nonmatching/%s.c' % u])
    if os.path.exists('src/%s.c' % u): os.remove('src/%s.c' % u)
    r1 = sh(['make', '-s', 'split']); r2 = sh(['make', '-s', 'verify'])
    if r1.returncode or r2.returncode or sh(['git', 'status', '--porcelain']).stdout.strip():
        print('ROLLBACK FAILED for %s: tree/image not restored' % u); sys.exit(3)
def pending(d, h, why):
    open(d + '/port.txt', 'w').write('%s\t%s\n' % (h, why)); return 'pending (%s)' % why
for d in sorted(glob.glob('build/permuter/FUN_*')):
    if not os.path.isdir(d): continue
    name = os.path.basename(d); addr = int(name[4:], 16); u = name.lower()
    outs = sorted(glob.glob(d + '/output-0-*/source.c'))
    if not outs or u in units or not os.path.exists('nonmatching/%s.c' % u): continue
    h = hashlib.sha1(open(outs[0], 'rb').read()).hexdigest()
    if os.path.exists(d + '/port.txt') and open(d + '/port.txt').read().split('\t')[0] == h: continue   # this exact output already failed
    row = fn('status', hex(addr)).stdout.strip()
    if row == 'matched': continue
    with tempfile.TemporaryDirectory() as t:
        dif = sh(['diff', '-u', '--label', 'a/new.c', '--label', 'b/new.c', d + '/base.c', outs[0]]).stdout
        shutil.copy('nonmatching/%s.c' % u, t + '/new.c')
        p = sh(['git', 'apply', '--whitespace=nowarn', '-'], input=dif, cwd=t)   # strict context (no fuzz), no patch(1) needed
        if p.returncode: print('0x%X %s: %s' % (addr, u, pending(d, h, 'diff base.c->source.c does not apply to nonmatching/%s.c; port by hand' % u))); continue
        shutil.copy(t + '/new.c', 'nonmatching/%s.c' % u)
    r = fn('start', hex(addr)); ok = os.path.exists('src/%s.c' % u)
    c = fn('check', u) if ok else r
    pcts = re.findall(r'match ([\d.]+|MISSING in C)', c.stdout)
    good = ok and c.returncode == 0 and pcts and all(x == '100.0' for x in pcts) and 'MATCH' in c.stdout
    if good: good = sh(['make', '-s', 'verify']).returncode == 0
    if not good:
        rollback(u); print('0x%X %s: %s' % (addr, u, pending(d, h, 'ported source did not verify (%s)' % (','.join(pcts) or 'no match line')))); continue
    dn = fn('done', u)
    if dn.returncode: rollback(u); print('0x%X %s: %s' % (addr, u, pending(d, h, 'fn.py done failed'))); continue
    sh(['git', 'add', 'src/%s.c' % u, *TRACKED])
    sh(['git', 'add', '-u', '--', 'nonmatching/%s.c' % u])
    cm = sh(['git', 'commit', '-q', '-m', 'match: FUN_%08x (0x%X) via permuter\n\nCo-Authored-By: Claude Sonnet 5.5 <noreply@anthropic.com>' % (addr, addr)])
    if cm.returncode or sh(['git', 'status', '--porcelain']).stdout.strip(): print('commit failed for %s:' % u, cm.stderr[-300:]); sys.exit(3)
    units.add(u); print('0x%X %s: ported from permuter score 0, verified, committed' % (addr, u))
