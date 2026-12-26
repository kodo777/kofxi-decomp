"""Next parked row for the parked-permuter tier of scripts/permute_all.sh (run when build/permuter_queue.tsv is empty).
Candidates: parked rows that are register-only by scripts/diffkind.py, then rows at >= 95% with at most 4 non-register words at the same
length (batch.sh perm_ok; env PERM_MIN, PERM_NONREG_MAX), then the rows listed in config/parked_perm.tsv (group F, loop / register
allocation), each group by best % (config/queue_pct.tsv) descending: their first turn. Skipped: rows already run in this tier (build/permuter/parked_tried.tsv),
rows still waiting in build/permuter_queue.tsv (the queue runs them; with PARK_EVERY a parked pick happens while it is not empty), rows without a nonmatching/ attempt, rows whose build/permuter/FUN_x has a score-0 output not yet ported (permute_setup would delete it), rows another worker has claimed
(build/permuter/inflight/FUN_x holding a live PID; scripts/permute_all.sh).
Regions turns (2026-12-26): a row already done in this tier whose attempt's PERM regions (PERM_ macros) changed in git after its
latest permuter run (build/permuter/runs.tsv; else the date of its last record here) gets one more first-length turn, after the
first turns of new rows (the PERM regions added on 2026-12-24 were never permuted: every row with them had used its turns).
Second turns: once no row is left for a first turn, a row whose only record is `turn 1` with a best score below its base and above 0 (the
permuter improved it but found no match), still parked, by best score ascending; none when PARKED_H2 is 0. Records without a turn column
(before 2026-12-06, 3 h runs) count as done. permute_all.sh gives a second turn PARKED_H2 hours.
A finished queue run (build/permuter/runs.tsv, tier queue: batch.sh routed the row, PERM_H hours) of a row with no record here is its first
turn (2026-12-23: 0x18E400 and 0x330970 had 2 h queue runs on 12-15, 225 -> 30 and 245 -> 10, were parked, and then waited as untried first
turns behind every newer row): best below base and above 0 makes it due a second turn, anything else counts as done.
Prints `FUN_x UNIT SEED TURN` for the first candidate (SEED = the best earlier permuter output, copied to build/permuter_seeds/, or `-`;
TURN 1 or 2), or nothing.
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
if os.path.exists('build/permuter/runs.tsv'):   # queue runs as first turns (the latest finished one per row, rows without a record above)
    qrun = {}
    for l in open('build/permuter/runs.tsv'):
        f = l.rstrip('\n').split('\t')
        if len(f) >= 10 and f[4] == 'queue' and f[3].startswith('FUN_'): qrun[int(f[3][4:], 16)] = f
    for a, f in qrun.items():
        if a in recs: continue
        tried.add(a)
        recs[a] = [['0x%08x' % a, f[0][:10], 'best %s (%sh, queue)' % (f[9], f[6]), 'base %s' % f[8], 'turn 1' if f[8].isdigit() and f[9].isdigit() else 'done']]
def second(a):   # due a second turn: its only record is a finished first turn with base > best > 0
    r = recs.get(a, [])
    if len(r) != 1 or len(r[0]) < 5 or r[0][4] != 'turn 1': return None
    b = re.match(r'best (\d+)', r[0][2]); s = re.match(r'base (\d+)', r[0][3])
    return int(b.group(1)) if b and s and 0 < int(b.group(1)) < int(s.group(1)) else None
queued = set()
if os.path.exists('build/permuter_queue.tsv'):
    for l in open('build/permuter_queue.tsv'):
        if l.startswith('FUN_'): queued.add(int(l.split()[0][4:], 16))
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
last_run = {}                                 # the latest permuter run of each row (runs.tsv start, any tier), local time
if os.path.exists('build/permuter/runs.tsv'):
    for l in open('build/permuter/runs.tsv'):
        f = l.rstrip('\n').split('\t')
        if len(f) >= 4 and f[3].startswith('FUN_'): last_run[int(f[3][4:], 16)] = max(last_run.get(int(f[3][4:], 16), ''), f[0])
def regions_changed(a, unit):   # PERM regions (PERM_ macros) changed in git after the row's latest permuter run: one more turn
    p_ = 'nonmatching/%s.c' % unit
    if not os.path.exists(p_) or 'PERM_' not in open(p_).read(): return None
    t = subprocess.run(['git', 'log', '-1', '--date=format-local:%Y-%m-%d %H:%M:%S', '--format=%cd', '-G', 'PERM_', '--', p_],
                       capture_output=True, text=True).stdout.strip()
    prev = max([last_run.get(a, '')] + [r[1] + ' 23:59:59' for r in recs.get(a, []) if len(r) > 1 and not last_run.get(a)])
    return t if t and t > prev else None
regions = []
for a, size in rows:
    if a in queued: continue
    if a in tried and not (H2 > 0 and second(a) is not None):           # done in this tier, unless its PERM regions are newer
        name = 'FUN_%08x' % a; unit = fn('unitof', hex(a))
        if (t := regions_changed(a, unit)) and not glob.glob('build/permuter/%s/output-0-*/source.c' % name) and not claimed(name):
            regions.append((pct.get(a, 0), a, name, unit, 'PERM regions changed %s, after its last run %s' % (t, last_run.get(a, '-')), 1))
        continue
    name = 'FUN_%08x' % a; unit = fn('unitof', hex(a)); d = 'build/permuter/' + name
    if not os.path.exists('nonmatching/%s.c' % unit) or glob.glob(d + '/output-0-*/source.c') or claimed(name): continue
    if a in tried:
        if H2 > 0 and (b := second(a)) is not None: two.append((b, a, name, unit, 'turn 2 (turn 1: %s, %s)' % (recs[a][0][3], recs[a][0][2]), 2))
        continue
    k = kind(unit, a, size)
    if k.startswith('register'): reg.append((pct.get(a, 0), a, name, unit, k, 1))
    elif (m := re.match(r'structural (\d+) non-register', k)) and int(m.group(1)) <= NRMAX and pct.get(a, 0) >= PMIN: near.append((pct.get(a, 0), a, name, unit, k, 1))
    elif a in listed and k != 'error': loop.append((pct.get(a, 0), a, name, unit, k, 1))
first = sorted(reg, reverse=True) + sorted(near, reverse=True) + sorted(loop, reverse=True) + sorted(regions, reverse=True)
for p, a, name, unit, k, turn in first + sorted(two):   # every first turn before any second turn
    if LIST: print('0x%x\t%s\t%s\t%s' % (a, unit, ('%.1f%%' % pct.get(a, 0)), k)); continue
    outs = sorted(glob.glob('build/permuter/%s/output-*/source.c' % name), key=lambda s: int(re.search(r'output-(\d+)-', s).group(1)))
    seed = '-'
    if outs:   # keep the best earlier output (permute_setup deletes the work dir) and start from it
        os.makedirs('build/permuter_seeds', exist_ok=True); seed = 'build/permuter_seeds/%s.c' % name; shutil.copy(outs[0], seed)
        try: age = open('build/permuter/%s/since' % name).read().split()[0]   # the seed's names are as old as its run's text (permport.py, rename history)
        except (OSError, IndexError): age = '0'           # unknown (a dir from before 2026-12-10): the whole history
        open(seed + '.since', 'w').write(age + '\n')
    print(name, unit, seed, turn); break
