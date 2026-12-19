"""Try a candidate source for a queue row and keep it only if the whole image verifies (shared by scripts/claimcheck.py and
scripts/colortier.py; the same steps as scripts/permport.py).

  attempt(addr, text) : write nonmatching/<unit>.c = text, fn.py start (seeds src/), fn.py check; returns (good, pcts, out)
                        where good = every function of the unit 100%, `MATCH` and make verify; the unit is LEFT IN PLACE when good
                        (the caller runs done() and commits), rolled back to HEAD otherwise
  done(addr, msg)     : fn.py done, git add the unit's paths, commit msg; exit 3 if the tree is left dirty
  rollback(unit)      : bookkeeping files and nonmatching/<unit>.c back to HEAD, src/<unit>.c removed, make split, make verify
The tree must be clean on entry (refuse() checks it)."""
import os, re, subprocess, sys

PY = sys.executable
TRACKED = ['config/cfiles.tsv', 'config/splat.yaml', 'docs/QUEUE.md', 'config/queue_pct.tsv', 'config/symbol_addrs.txt']

def sh(cmd, **kw): return subprocess.run(cmd, capture_output=True, text=True, **kw)
def fn(*a): return sh([PY, '-I', 'scripts/fn.py', *a])
def unit(addr): return 'fun_%08x' % addr
def clean(): return not sh(['git', 'status', '--porcelain', '--untracked-files=no']).stdout.strip()

def rollback(u):
    sh(['git', 'reset', '-q', 'HEAD', '--', *TRACKED, 'nonmatching/%s.c' % u])
    sh(['git', 'checkout', '-q', '--', *TRACKED, 'nonmatching/%s.c' % u])
    if os.path.exists('src/%s.c' % u): os.remove('src/%s.c' % u)
    r1 = sh(['make', '-s', 'split']); r2 = sh(['make', '-s', 'verify'])
    if r1.returncode or r2.returncode or not clean():
        print('ROLLBACK FAILED for %s: tree/image not restored' % u); sys.exit(3)

def attempt(addr, text):
    u = unit(addr)
    open('nonmatching/%s.c' % u, 'w').write(text)
    r = fn('start', hex(addr)); ok = os.path.exists('src/%s.c' % u)
    c = fn('check', u) if ok else r
    out = (c.stdout or '') + (c.stderr or '')
    pcts = re.findall(r'match ([\d.]+|MISSING in C)', c.stdout or '')
    good = ok and c.returncode == 0 and bool(pcts) and all(x == '100.0' for x in pcts) and 'MATCH: image is byte-identical' in out
    if good: good = sh(['make', '-s', 'verify']).returncode == 0
    if not good: rollback(u)
    return good, pcts, out

def done(addr, msg):
    u = unit(addr)
    d = fn('done', u)
    if d.returncode: rollback(u); return False
    sh(['git', 'add', 'src/%s.c' % u, *TRACKED])
    sh(['git', 'add', '-u', '--', 'nonmatching/%s.c' % u])
    cm = sh(['git', 'commit', '-q', '-m', msg])
    if cm.returncode or not clean(): print('commit failed for %s: %s' % (u, cm.stderr[-300:])); sys.exit(3)
    return True

def refuse():
    if not clean(): sys.exit('working tree not clean, refusing')
