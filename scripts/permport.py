"""Port permuter score-0 results: scripts/permport.py   (run by batch.sh pre-flight; safe to run by hand with no batch running)
For every build/permuter/FUN_x/output-0-*/source.c whose unit is still a nonmatching/ attempt (no cfiles row):
  substitute the permuted function (the permuter re-prints the whole file, so no textual diff) for the one in nonmatching/<unit>.c  ->  fn.py start  ->  fn.py check (all functions 100%, make verify)  ->  fn.py done  ->  commit "match: ...".
Anything that fails is rolled back completely (tree and image as before) and left pending: build/permuter/<name>/port.txt holds the sha1 of the output
that was tried and the reason, so it is not retried until a different output appears. Prints one line per candidate; exit 0 unless the rollback itself failed (exit 3).
"""
import glob, hashlib, os, re, subprocess, sys
PY = sys.executable
def sh(cmd, **kw): return subprocess.run(cmd, capture_output=True, text=True, **kw)
def fn(*a): return sh([PY, '-I', 'scripts/fn.py', *a])
if os.path.exists('build/batch.lock') and 'BATCH_RUNNING' not in os.environ:
    try: os.kill(int(open('build/batch.lock').read().split()[0]), 0); sys.exit('a batch is running (build/batch.lock), refusing')
    except (OSError, ValueError, IndexError): pass
if sh(['git', 'status', '--porcelain']).stdout.strip(): sys.exit('working tree not clean, refusing')
units = {l.split('\t')[0] for l in open('config/cfiles.tsv')}
TRACKED = ['config/cfiles.tsv', 'config/splat.yaml', 'docs/QUEUE.md', 'config/queue_pct.tsv']
def span(t, fname):   # [start, end) of the definition of fname in C text t: its line (column 0, ends without ';') through the matching closing brace
    m = [m for m in re.finditer(r'(?m)^[A-Za-z_][^\n;]*\b%s\s*\([^;{]*\)\s*$' % re.escape(fname), t)]
    if len(m) != 1: raise ValueError('%d definitions of %s' % (len(m), fname))
    i = t.index('{', m[0].end()); depth = 0
    for k in range(i, len(t)):
        depth += (t[k] == '{') - (t[k] == '}')
        if depth == 0: return m[0].start(), k + 1
    raise ValueError('unbalanced braces')
def nm_text(t, fname):
    a, b = span(t, fname); return t[a:b]
def rollback(u):
    sh(['git', 'reset', '-q', 'HEAD', '--', *TRACKED, 'nonmatching/%s.c' % u])
    sh(['git', 'checkout', '-q', '--', *TRACKED, 'nonmatching/%s.c' % u])
    if os.path.exists('src/%s.c' % u): os.remove('src/%s.c' % u)
    r1 = sh(['make', '-s', 'split']); r2 = sh(['make', '-s', 'verify'])
    if r1.returncode or r2.returncode or sh(['git', 'status', '--porcelain']).stdout.strip():
        print('ROLLBACK FAILED for %s: tree/image not restored' % u); sys.exit(3)
def pending(d, h, why):
    open(d + '/port.txt', 'w').write('%s\t%s\n' % (h, why)); return 'pending (%s)' % why
def csym(n):   # the C symbol of FUN_<addr>: a renamed function (fn.py rename, calib/symbols.tsv) keeps its address-based work-dir name
    if not n.startswith('FUN_'): return n
    a = int(n[4:], 16)
    for l in open('calib/symbols.tsv'):
        c = l.split('\t')
        if len(c) > 1 and c[0].strip().startswith('0x') and int(c[0], 16) == a: return c[1]
    return n
for d in sorted(glob.glob('build/permuter/FUN_*')):
    if not os.path.isdir(d): continue
    name = os.path.basename(d); addr = int(name[4:], 16); u = name.lower()
    outs = sorted(glob.glob(d + '/output-0-*/source.c'))
    if not outs or u in units or not os.path.exists('nonmatching/%s.c' % u): continue
    h = hashlib.sha1(open(outs[0], 'rb').read()).hexdigest()
    if os.path.exists(d + '/port.txt') and open(d + '/port.txt').read().split('\t')[0] == h: continue   # this exact output already failed
    row = fn('status', hex(addr)).stdout.strip()
    if row == 'matched': continue
    nm = open('nonmatching/%s.c' % u).read(); fname = csym(name)
    try: new = nm[:span(nm, fname)[0]] + nm_text(open(outs[0]).read(), fname) + nm[span(nm, fname)[1]:]
    except ValueError as e: print('0x%X %s: %s' % (addr, u, pending(d, h, 'cannot substitute the function: %s; port by hand' % e))); continue
    open('nonmatching/%s.c' % u, 'w').write(new)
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
