"""Next parked row for the parked-permuter tier of scripts/permute_all.sh (run when build/permuter_queue.tsv is empty).
Candidates: parked rows that are register-only by scripts/diffkind.py, then rows at >= 95% with at most 4 non-register words at the same
length (batch.sh perm_ok; env PERM_MIN, PERM_NONREG_MAX), then the rows listed in config/parked_perm.tsv (group F, loop / register
allocation), each group by best % (config/queue_pct.tsv) descending. Skipped: rows already run in this tier (build/permuter/parked_tried.tsv),
rows without a nonmatching/ attempt, rows whose build/permuter/FUN_x has a score-0 output not yet ported (permute_setup would delete it), rows another worker has claimed
(build/permuter/inflight/FUN_x holding a live PID; scripts/permute_all.sh).
Prints `FUN_x UNIT [SEED.c]` for the first candidate (SEED = the best earlier permuter output, copied to build/permuter_seeds/), or nothing.
Usage: python3 -I scripts/parked_perm.py [--list]   (--list prints every candidate with its kind and %, chooses nothing)"""
import glob, os, re, shutil, subprocess, sys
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
tried = set()
if os.path.exists('build/permuter/parked_tried.tsv'):
    tried = {int(l.split('\t')[0], 16) for l in open('build/permuter/parked_tried.tsv') if l.strip()}
LIST = '--list' in sys.argv
def claimed(name):   # another permute_all.sh worker is on it (its PID in build/permuter/inflight/NAME is alive)
    try: os.kill(int(open('build/permuter/inflight/' + name).read().split()[0]), 0); return True
    except (OSError, ValueError, IndexError): return False
reg, near, loop = [], [], []
PMIN = float(os.environ.get('PERM_MIN', 95)); NRMAX = int(os.environ.get('PERM_NONREG_MAX', 4))
for a, size in rows:
    name = 'FUN_%08x' % a; unit = fn('unitof', hex(a)); d = 'build/permuter/' + name
    if a in tried or not os.path.exists('nonmatching/%s.c' % unit) or glob.glob(d + '/output-0-*/source.c') or claimed(name): continue
    k = subprocess.run([PY, '-I', 'scripts/diffkind.py', unit, hex(a), str(size)], capture_output=True, text=True).stdout.strip()
    if k.startswith('register'): reg.append((pct.get(a, 0), a, name, unit, k))
    elif (m := re.match(r'structural (\d+) non-register', k)) and int(m.group(1)) <= NRMAX and pct.get(a, 0) >= PMIN: near.append((pct.get(a, 0), a, name, unit, k))
    elif a in listed and k != 'error': loop.append((pct.get(a, 0), a, name, unit, k))
for p, a, name, unit, k in sorted(reg, reverse=True) + sorted(near, reverse=True) + sorted(loop, reverse=True):
    if LIST: print('0x%x\t%s\t%.1f%%\t%s' % (a, unit, p, k)); continue
    outs = sorted(glob.glob('build/permuter/%s/output-*/source.c' % name), key=lambda s: int(re.search(r'output-(\d+)-', s).group(1)))
    seed = ''
    if outs:   # keep the best earlier output (permute_setup deletes the work dir) and start from it
        os.makedirs('build/permuter_seeds', exist_ok=True); seed = 'build/permuter_seeds/%s.c' % name; shutil.copy(outs[0], seed)
    print(name, unit, seed); break
