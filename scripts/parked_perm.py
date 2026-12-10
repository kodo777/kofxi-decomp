"""Next parked row for the parked-permuter tier of scripts/permute_all.sh (run when build/permuter_queue.tsv is empty).
Candidates: parked rows that are register-only by scripts/diffkind.py, then rows at >= 95% with at most 4 non-register words at the same
length (batch.sh perm_ok; env PERM_MIN, PERM_NONREG_MAX), then the rows listed in config/parked_perm.tsv (group F, loop / register
allocation), each group by best % (config/queue_pct.tsv) descending: their first turn. Skipped: rows already run in this tier (build/permuter/parked_tried.tsv),
rows without a nonmatching/ attempt, rows whose build/permuter/FUN_x has a score-0 output not yet ported (permute_setup would delete it), rows another worker has claimed
(build/permuter/inflight/FUN_x holding a live PID; scripts/permute_all.sh).
Second turns: once no row is left for a first turn, a row whose only record is `turn 1` with a best score below its base and above 0 (the
permuter improved it but found no match), still parked, by best score ascending; none when PARKED_H2 is 0. Records without a turn column
(before 2026-12-06, 3 h runs) count as done. permute_all.sh gives a second turn PARKED_H2 hours.
Prints `FUN_x UNIT [SEED.c]` for the first candidate (SEED = the best earlier permuter output, copied to build/permuter_seeds/), or nothing.
Usage: python3 -I scripts/parked_perm.py [--list]   (--list prints every candidate with its kind and %, chooses nothing)"""
import glob, hashlib, os, re, shutil, subprocess, sys
PY = sys.executable
def fn(*a): return subprocess.run([PY, '-I', 'scripts/fn.py', *a], capture_output=True, text=True).stdout.strip()
rows = []
for l in open('docs/QUEUE.md'):
    c = [x.strip() for x in l.split('|')]
    if len(c) > 9 and c[1].isdigit() and c[8] == 'parked': rows.append((int(c[2], 16), int(c[4])))
pct = {}
for l in open('config/queue_pct.tsv'):
    a, p = l.split('\t'); pct[int(a, 16)] = float(p)
listed = {int(l.split()[0], 16) for l in open('config/parked_perm.tsv') if l.strip() and not l.startswith('#')}
tried, recs = set(), {}
if os.path.exists('build/permuter/parked_tried.tsv'):
    for l in open('build/permuter/parked_tried.tsv'):
        f = l.rstrip('\n').split('\t')
        if not f[0].strip(): continue
        a = int(f[0], 16); tried.add(a); recs.setdefault(a, []).append(f)
def second(a):   # due a second turn: its only record is a finished first turn with base > best > 0
    r = recs.get(a, [])
    if len(r) != 1 or len(r[0]) < 5 or r[0][4] != 'turn 1': return None
    b = re.match(r'best (\d+)', r[0][2]); s = re.match(r'base (\d+)', r[0][3])
    return int(b.group(1)) if b and s and 0 < int(b.group(1)) < int(s.group(1)) else None
H2 = float(os.environ.get('PARKED_H2', 2) or 0)
LIST = '--list' in sys.argv
def claimed(name):   # another permute_all.sh worker is on it (its PID in build/permuter/inflight/NAME is alive)
    try: os.kill(int(open('build/permuter/inflight/' + name).read().split()[0]), 0); return True
    except (OSError, ValueError, IndexError): return False
reg, near, loop, two = [], [], [], []
PMIN = float(os.environ.get('PERM_MIN', 95)); NRMAX = int(os.environ.get('PERM_NONREG_MAX', 4))
# diffkind results cached by (nonmatching source, size, diffkind.py) in build/permuter/diffkind_cache.tsv: a compile per untried row made every
# pick (and make permute-status) take ~30 s
CF = 'build/permuter/diffkind_cache.tsv'; DK = hashlib.sha1(open('scripts/diffkind.py', 'rb').read()).hexdigest()[:12]
cache = dict(l.rstrip('\n').split('\t', 1) for l in open(CF) if '\t' in l) if os.path.exists(CF) else {}
def kind(unit, a, size):
    key = '%s:%d:%s' % (hashlib.sha1(open('nonmatching/%s.c' % unit, 'rb').read()).hexdigest()[:16], size, DK)
    if key not in cache:
        cache[key] = subprocess.run([PY, '-I', 'scripts/diffkind.py', unit, hex(a), str(size)], capture_output=True, text=True).stdout.strip()
        if cache[key] and cache[key] != 'error':
            os.makedirs('build/permuter', exist_ok=True)
            with open(CF, 'a') as f: f.write('%s\t%s\n' % (key, cache[key]))
    return cache[key]
for a, size in rows:
    if a in tried and not (H2 > 0 and second(a) is not None): continue   # done in this tier: no unit lookup or compile needed
    name = 'FUN_%08x' % a; unit = fn('unitof', hex(a)); d = 'build/permuter/' + name
    if not os.path.exists('nonmatching/%s.c' % unit) or glob.glob(d + '/output-0-*/source.c') or claimed(name): continue
    if a in tried:
        if H2 > 0 and (b := second(a)) is not None: two.append((b, a, name, unit, 'turn 2 (turn 1: %s, %s)' % (recs[a][0][3], recs[a][0][2])))
        continue
    k = kind(unit, a, size)
    if k.startswith('register'): reg.append((pct.get(a, 0), a, name, unit, k))
    elif (m := re.match(r'structural (\d+) non-register', k)) and int(m.group(1)) <= NRMAX and pct.get(a, 0) >= PMIN: near.append((pct.get(a, 0), a, name, unit, k))
    elif a in listed and k != 'error': loop.append((pct.get(a, 0), a, name, unit, k))
first = sorted(reg, reverse=True) + sorted(near, reverse=True) + sorted(loop, reverse=True)
for p, a, name, unit, k in first + sorted(two):   # every first turn before any second turn
    if LIST: print('0x%x\t%s\t%s\t%s' % (a, unit, ('%.1f%%' % pct.get(a, 0)), k)); continue
    outs = sorted(glob.glob('build/permuter/%s/output-*/source.c' % name), key=lambda s: int(re.search(r'output-(\d+)-', s).group(1)))
    seed = ''
    if outs:   # keep the best earlier output (permute_setup deletes the work dir) and start from it
        os.makedirs('build/permuter_seeds', exist_ok=True); seed = 'build/permuter_seeds/%s.c' % name; shutil.copy(outs[0], seed)
        try: age = open('build/permuter/%s/since' % name).read().split()[0]   # the seed's names are as old as its run's text (permport.py, rename history)
        except (OSError, IndexError): age = '0'           # unknown (a dir from before 2026-12-10): the whole history
        open(seed + '.since', 'w').write(age + '\n')
    print(name, unit, seed); break
