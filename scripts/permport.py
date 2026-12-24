"""Port permuter score-0 results: scripts/permport.py [--retry] [ADDR...]   (run by batch.sh pre-flight; safe to run by hand with no batch running)
For every build/permuter/FUN_x/output-0-*/source.c whose unit is still a nonmatching/ attempt (no cfiles row):
  substitute the permuted function (the permuter re-prints the whole file, so no textual diff) for the one in nonmatching/<unit>.c  ->  fn.py start  ->  fn.py check (all functions 100%, make verify)  ->  fn.py done  ->  commit "match: ...".
Anything that fails is rolled back completely (tree and image as before) and left pending: build/permuter/<name>/port.txt holds the sha1 of the output
that was tried and the reason, so it is not retried until a different output appears. --retry tries those again.
Names changed after the permuter dir was created (calib/rename_log.tsv entries newer than its base.c: fn.py rename, membername.py, hand entries)
are applied to the result first, so a match found against old names still ports.
Helper functions the permuter added (e.g. `inline T inline_fn(...)`) and the function uses are carried along as `static inline <fn>_inline`. Prints one line per candidate; exit 0 unless the rollback itself failed (exit 3).
"""
import glob, hashlib, os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import renamelog   # rename history (calib/rename_log.tsv)
import permregions   # PERM regions: marks stripped from a ported result
PY = sys.executable
def sh(cmd, **kw): return subprocess.run(cmd, capture_output=True, text=True, **kw)
def fn(*a): return sh([PY, '-I', 'scripts/fn.py', *a])
if os.path.exists('build/batch.lock') and 'BATCH_RUNNING' not in os.environ:
    try: os.kill(int(open('build/batch.lock').read().split()[0]), 0); sys.exit('a batch is running (build/batch.lock), refusing')
    except (OSError, ValueError, IndexError): pass
if sh(['git', 'status', '--porcelain']).stdout.strip(): sys.exit('working tree not clean, refusing')
units = {l.split('\t')[0] for l in open('config/cfiles.tsv')}
TRACKED = ['config/cfiles.tsv', 'config/splat.yaml', 'docs/QUEUE.md', 'config/queue_pct.tsv', 'config/symbol_addrs.txt']   # symbol_addrs: fn.py start regenerates it (a new calib row)
# a definition head: column 0, no ';', name(...), then end of line or the opening brace on the same line (`int f(char *a) {`)
DEF = r'(?m)^[A-Za-z_][^\n;{=]*?\b(%s)\s*\([^;{]*\)\s*(?:$|(?=\{))'
def defs(t): return {m.group(1) for m in re.finditer(DEF % r'\w+', t)}   # names of the top-level function definitions in t
def span(t, fname):   # [start, end) of the definition of fname in C text t: its head through the matching closing brace
    m = [m for m in re.finditer(DEF % re.escape(fname), t)]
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
def with_helpers(out, base, nm, fname):
    """The permuted function from the permuter output `out`, preceded by the helpers the permuter added that it uses (directly or through
    another helper): top-level definitions in `out` that the permuter's input `base` (same preprocessed file) does not have. Each becomes `static inline` (no out-of-line
    copy in the unit) and is renamed <fname>_inline, <fname>_inline2, ... (the permuter's name, e.g. inline_fn, would clash between units)."""
    fn_text = nm_text(out, fname); new = sorted(defs(out) - defs(base) - {fname}, key=lambda n: span(out, n)[0])   # in output order
    used, todo = [], [fn_text]
    while todo:
        t = todo.pop()
        for n in new:
            if n not in used and re.search(r'\b%s\s*\(' % re.escape(n), t): used.append(n); todo.append(nm_text(out, n))
    if not used: return fn_text
    used.sort(key=lambda n: span(out, n)[0]); taken = set(re.findall(r'\w+', nm)) | set(re.findall(r'\w+', base)); ren = {}
    for n in used:
        k, base = 1, fname + '_inline'
        while (base if k == 1 else '%s%d' % (base, k)) in taken | set(ren.values()): k += 1
        ren[n] = base if k == 1 else '%s%d' % (base, k)
    def rename(t):
        for a, b in ren.items(): t = re.sub(r'\b%s\b' % re.escape(a), b, t)
        return t
    hs = []
    for n in used:
        t = rename(nm_text(out, n)); head = t[:t.index('(')]
        if not re.search(r'\bstatic\b', head): t = ('static ' + t) if re.search(r'\binline\b', head) else ('static inline ' + t)
        elif not re.search(r'\binline\b', head): t = t.replace('static', 'static inline', 1)
        hs.append(t + '\n\n')
    return ''.join(hs) + rename(fn_text)
ONLY = {int(x, 16) for x in sys.argv[1:] if x != '--retry'}   # optional addresses: port only these
RETRY = '--retry' in sys.argv[1:]   # also retry outputs whose port already failed (port.txt has their sha1), e.g. after a permport fix
for d in sorted(glob.glob('build/permuter/FUN_*')):
    if not os.path.isdir(d): continue
    name = os.path.basename(d); addr = int(name[4:], 16); u = name.lower()
    if ONLY and addr not in ONLY: continue
    outs = sorted(glob.glob(d + '/output-0-*/source.c'))
    if not outs or u in units or not os.path.exists('nonmatching/%s.c' % u): continue
    h = hashlib.sha1(open(outs[0], 'rb').read()).hexdigest()
    if not RETRY and os.path.exists(d + '/port.txt') and open(d + '/port.txt').read().split('\t')[0] == h: continue   # this exact output already failed
    row = fn('status', hex(addr)).stdout.strip()
    if row == 'matched': continue
    nm = open('nonmatching/%s.c' % u).read(); fname = csym(name)
    # names changed since the permuter text was written (calib/rename_log.tsv): its age is build/permuter/<name>/since (permute_setup.py; a
    # seeded run inherits its seed's age, which may be an earlier run's), else base.c's mtime. A seeded base.c is newer than its text
    # (0x32C490: a 2026-11 output seeded both turns, so the 2026-12-03 rename of FUN_0018a040 was not applied), so a failed port is tried
    # once more with the whole history; renames whose old name is a current symbol are never applied (renamelog.apply). Safe: every port
    # is verified, so an unneeded rename can only make it fail, not match.
    try: since0 = int(open(d + '/since').read().split()[0])
    except (OSError, ValueError, IndexError): since0 = int(os.path.getmtime(d + '/base.c'))
    # helpers are judged against the unit itself, preprocessed as permute_setup.py does without a seed: a seeded base.c already holds
    # the permuter's helpers (inline_fn), which then were not carried along (0x32C490)
    ref = sh(['gcc', '-E', '-P', '-D__MWERKS__', '-Isrc', '-Iinclude', '-x', 'c', 'nonmatching/%s.c' % u]).stdout
    for since in ([since0, 0] if since0 > 0 else [0]):
        out_t = renamelog.apply(open(outs[0]).read(), since); base_t = renamelog.apply(open(d + '/base.c').read(), since)
        try: new = permregions.strip(nm[:span(nm, fname)[0]] + with_helpers(out_t, ref or base_t, nm, fname) + nm[span(nm, fname)[1]:])
        except ValueError as e: why = 'cannot substitute the function: %s; port by hand' % e; good = None; break
        open('nonmatching/%s.c' % u, 'w').write(new)
        r = fn('start', hex(addr)); ok = os.path.exists('src/%s.c' % u)
        c = fn('check', u) if ok else r
        pcts = re.findall(r'match ([\d.]+|MISSING in C)', c.stdout)
        good = ok and c.returncode == 0 and pcts and all(x == '100.0' for x in pcts) and 'MATCH' in c.stdout
        if good: good = sh(['make', '-s', 'verify']).returncode == 0
        if good: break
        # the check output goes to port.log; its first error line into the reason
        out = (c.stdout or '') + (c.stderr or ''); open(d + '/port.log', 'w').write(out)
        errs = [l.strip() for l in out.splitlines() if re.search(r'error|Error|undefined|MISSING', l) and not re.fullmatch(r'#?\s*Error:\s*\^*\s*', l.strip())]
        err = next((l for l in errs if re.search(r'undefined|identifier|not found|MISSING', l)), errs[0] if errs else '')
        if pcts and all(x == '100.0' for x in pcts) and not err:   # instructions equal, image not: e.g. the frame size, which the permuter's score ignores
            err = 'PERMUTER FALSE POSITIVE: every function 100%% but the image differs (%s)' % next((l.strip()[:100] for l in out.splitlines() if 'DIFF_ARG_MISMATCH' in l), 'see port.log')
        why = 'ported source did not verify (%s)%s; output in port.log%s' % (','.join(pcts) or 'no match line', ': ' + err[:160] if err else '',
              ', also with the whole rename history' if since == 0 and since0 > 0 else '')
        rollback(u)
    if not good:
        print('0x%X %s: %s' % (addr, u, pending(d, h, why))); continue
    dn = fn('done', u)
    if dn.returncode: rollback(u); print('0x%X %s: %s' % (addr, u, pending(d, h, 'fn.py done failed'))); continue
    sh(['git', 'add', 'src/%s.c' % u, *TRACKED])
    sh(['git', 'add', '-u', '--', 'nonmatching/%s.c' % u])
    cm = sh(['git', 'commit', '-q', '-m', 'match: FUN_%08x (0x%X) via permuter\n\nCo-Authored-By: Claude Sonnet 5.5 <noreply@anthropic.com>' % (addr, addr)])
    if cm.returncode or sh(['git', 'status', '--porcelain']).stdout.strip(): print('commit failed for %s:' % u, cm.stderr[-300:]); sys.exit(3)
    units.add(u); print('0x%X %s: ported from permuter score 0, verified, committed' % (addr, u))
