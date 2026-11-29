"""Retest functions kept out of include/funcs.h, one at a time (scratch worktree; replaces the batched attribution of funcs_conflicts.sh).

  python3 -I scripts/funcs_try.py BASEDIR [NAME ...]    (default: every name in config/funcs_exclude.txt)

For each name: put the definition's prototype into include/funcs.h and remove the units' private declarations of it
(funcs.py apply --also), then compile every unit that mentions the name (scripts/gap.sh, same flags as the build) and compare its
object (disassembly, relocations and data) with the baseline object in BASEDIR (a copy of build/src/ from a verified build).
Kept if every affected unit compiles to the same object: the name leaves config/funcs_exclude.txt. Otherwise the change is undone
and the exclusion reason is replaced by what happened (first compile error, or the units whose code changes).
Prints one line per name and writes build/funcs_try.tsv. Run `make verify` afterwards (a unit that does not mention a name cannot
see its prototype, but see docs/TOOLS.md on header-size sensitivity)."""
import os, re, subprocess, sys
sys.path.append(os.path.dirname(os.path.abspath(__file__)))
import funcs as FN

BASE = sys.argv[1]
R = os.getcwd()
EXF = 'config/funcs_exclude.txt'
def excl():
    out = {}
    for l in open(EXF):
        if l.strip() and not l.startswith('#'): out[l.split()[0]] = l.rstrip('\n')
    return out
names = sys.argv[2:] or list(excl())
def dis(p):
    r = subprocess.run(['mips64-linux-gnu-objdump', '-dr', '-s', '-m', 'mips:5900', p], capture_output=True, text=True).stdout
    return re.sub(r'^.*file format.*$', '', r, flags=re.M)
def compile_unit(src, obj):
    if os.path.exists(obj): os.remove(obj)
    r = subprocess.run([R + '/scripts/gap.sh', 'mwcps2-3.0.1b198-051011', src, obj, '-O4,p', '-i', R + '/src', '-i', R + '/include'],
                       capture_output=True, text=True)
    err = [l for l in (r.stdout + r.stderr).splitlines() if re.match(r'#\s+(\d+:|Error:)|#\s{3}\S', l)]
    return r.returncode == 0 and os.path.exists(obj), err
def set_reason(name, reason):
    lines = open(EXF).read().split('\n')
    lines = [l for l in lines if not (l.split() and l.split()[0] == name)]
    if reason: lines.insert(len(lines) - 1 if lines and lines[-1] == '' else len(lines), '%s  %s' % (name, reason))
    open(EXF, 'w').write('\n'.join(lines).rstrip('\n') + '\n')
os.makedirs('build/funcs_try', exist_ok=True)
log = open('build/funcs_try.tsv', 'a')
kept = 0
for n in names:
    old = excl().get(n)        # None: a name that was never excluded (e.g. its types only now became shared)
    if old is not None: set_reason(n, None)
    users = sorted(p for p in __import__('glob').glob('src/*.c') if re.search(r'\b%s\b' % re.escape(n), open(p).read()))
    snap = {p: open(p).read() for p in users + ['include/funcs.h']}
    r = subprocess.run([sys.executable, '-I', 'scripts/funcs.py', 'apply', '0', '0x40000000000', '--only', n, '--also', n], capture_output=True, text=True)
    added = re.search(r'added (\d+)', r.stdout)
    if not added or added.group(1) == '0':
        for p, t in snap.items(): open(p, 'w').write(t)
        if old is not None: set_reason(n, old.split(None, 1)[1] if ' ' in old else 'not applicable')
        print('%s SKIP (funcs.py would not add it: %s)' % (n, r.stdout.strip()[:80])); log.write('%s\tskip\t\n' % n); continue
    bad = []
    for p in users:
        u = os.path.basename(p)
        ok, err = compile_unit(p, 'build/funcs_try/%s.o' % u)
        if not ok:
            first = next((e.strip('# ') for i, e in enumerate(err) if 'Error' in e and i), '') or ' '.join(e.strip('# ') for e in err[:3])
            ctx = next((e.strip('# ') for e in err if re.match(r'#\s+\d+:', e)), '')
            bad.append('%s: compile error at `%s` (%s)' % (u, ctx[:70], ' '.join(e.strip('# ') for e in err[err.index(next(e for e in err if 'Error' in e)) + 1:][:2])[:90] if any('Error' in e for e in err) else first)); break
        b = os.path.join(BASE, u + '.o')
        if not os.path.exists(b) or dis('build/funcs_try/%s.o' % u) != dis(b): bad.append('%s: code changes' % u)
    if bad:
        for p, t in snap.items(): open(p, 'w').write(t)
        set_reason(n, 'one-at-a-time retest: ' + '; '.join(bad[:3]))
        print('%s REJECT %s' % (n, '; '.join(bad[:2])[:160])); log.write('%s\treject\t%s\n' % (n, '; '.join(bad))); continue
    kept += 1
    print('%s KEEP (%d units unchanged)' % (n, len(users))); log.write('%s\tkeep\t%d\n' % (n, len(users)))
    log.flush()
print('kept %d of %d' % (kept, len(names)))
