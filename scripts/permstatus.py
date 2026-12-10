"""Permuter status on one screen: python3 -I scripts/permstatus.py [--day YYYY-MM-DD]   (make permute-status; read-only, usable while a batch runs)
  units     kofxi-permute / kofxi-batch active, the permute-only deadline
  turns     parked-tier candidates: first turn done / left, second turn done / left (build/permuter/parked_tried.tsv and
            scripts/parked_perm.py --list, which skips rows being permuted now; those are counted under "running")
  running   each live claim in build/permuter/inflight/: function, tier/turn, elapsed of its hour cap, base and best score so far
            (lowest build/permuter/<name>/output-<score>-* dir), permuter iterations
  today     score-0 finds of runs that ended today (or on --day) (build/permuter/runs.tsv) and whether each is ported; every score-0 output still waiting
            for the next batch pre-flight (scripts/permport.py), and failed ports that need a hand port (port.txt holds the output's sha1)
  week      finds per hour by setting over the last 7 days (scripts/permstats.py --since)"""
import glob, hashlib, os, re, subprocess, sys, time
from datetime import date, datetime, timedelta
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
PY = sys.executable; P = 'build/permuter'
ARGS = sys.argv[1:]
if ARGS and not (ARGS[0] == '--day' and len(ARGS) == 2 and re.match(r'\d{4}-\d\d-\d\d$', ARGS[1])): print(__doc__); sys.exit(2)
DAY = ARGS[1] if ARGS else None; today = DAY or date.today().isoformat()
def sh(*a): return subprocess.run(a, capture_output=True, text=True).stdout
def active(u): return sh('systemctl', '--user', 'is-active', u).strip() == 'active'
def alive(pid):
    try: os.kill(pid, 0); return True
    except (OSError, ValueError): return False
def dur(s):
    s = int(s); return '%dh%02dm' % (s // 3600, s % 3600 // 60) if s >= 3600 else '%dm' % (s // 60)
def env(pid):
    try: return dict(x.split('=', 1) for x in open('/proc/%d/environ' % pid).read().split('\0') if '=' in x)
    except OSError: return {}
def scores(name):   # (base, best so far, iterations) from the work dir and log
    outs = [int(m.group(1)) for d in glob.glob('%s/%s/output-*' % (P, name)) if (m := re.search(r'output-(\d+)-', d))]
    log = open('%s/%s.log' % (P, name), errors='replace').read() if os.path.exists('%s/%s.log' % (P, name)) else ''
    b = re.search(r'base score = (\d+)', log); it = re.findall(r'iteration (\d+)', log[-4000:])
    return (int(b.group(1)) if b else None), (min(outs) if outs else None), (int(it[-1]) if it else None)
queue = {}
for l in open('docs/QUEUE.md'):
    c = [x.strip() for x in l.split('|')]
    if len(c) > 9 and c[1].isdigit(): queue[int(c[2], 16)] = c[8]
recs = {}
if os.path.exists(P + '/parked_tried.tsv'):
    for l in open(P + '/parked_tried.tsv'):
        f = l.rstrip('\n').split('\t')
        if f[0].strip(): recs.setdefault(int(f[0], 16), []).append(f)
turn = lambda f: f[4] if len(f) >= 5 else 'turn 1'   # records without a turn column (before 2026-12-06) count as a done first turn

# units
print('== permuter status  %s' % datetime.now().strftime('%F %T'))
u = []
for unit in ('kofxi-permute', 'kofxi-batch'):
    u.append('%s %s' % (unit, 'ACTIVE' if active(unit) else 'inactive'))
claims = []
for f in sorted(glob.glob(P + '/inflight/FUN_*')):
    try: pid = int(open(f).read().split()[0])
    except (OSError, ValueError, IndexError): continue
    if alive(pid): claims.append((os.path.basename(f), pid, os.path.getmtime(f)))
ends = {int(e['PERMUTE_ONLY_END']) for _, pid, _ in claims if (e := env(pid)).get('PERMUTE_ONLY_END', '').isdigit()}
if ends: u.append('permute-only until %s' % datetime.fromtimestamp(max(ends)).strftime('%F %H:%M'))
print('   ' + '   '.join(u))

# (a) turns
lst = [l.split('\t') for l in sh(PY, '-I', 'scripts/parked_perm.py', '--list').splitlines() if l.count('\t') >= 3]
t1_left = [r for r in lst if not r[3].startswith('turn 2')]; t2_left = [r for r in lst if r[3].startswith('turn 2')]
t1_done = sum(1 for a, v in recs.items() if any(turn(f) != 'turn 2' for f in v))
t2_done = sum(1 for a, v in recs.items() if any(turn(f) == 'turn 2' for f in v))
print('\n(a) parked-tier candidates')
print('   first turn : %3d done, %3d left' % (t1_done, len(t1_left)))
print('   second turn: %3d done, %3d left' % (t2_done, len(t2_left)))
for r in (t1_left + t2_left)[:4]: print('     next: %s %s %s' % (r[0], r[2], r[3]))
if len(t1_left + t2_left) > 4: print('     ... %d more (python3 -I scripts/parked_perm.py --list)' % (len(t1_left + t2_left) - 4))

# (b) running
print('\n(b) running now: %d' % len(claims))
for name, pid, t0 in claims:
    a = int(name[4:], 16); e = env(pid); v = recs.get(a, [])
    if queue.get(a) != 'parked' and not v: tier, cap = 'queue', None
    elif len(v) == 1 and turn(v[0]) == 'turn 1': tier, cap = 'parked turn 2', e.get('PARKED_H2', '2')
    else: tier, cap = 'parked turn 1', e.get('PARKED_H', '0.5')
    if tier == 'queue':   # permute_all.sh HOURS argument
        try: cap = open('/proc/%d/cmdline' % pid).read().split('\0')[1] or '2'
        except (OSError, IndexError): cap = '2'
    base, best, it = scores(name)
    gain = ' (-%d)' % (base - best) if base is not None and best is not None else ''
    print('   %s  %-14s %7s of %sh   base %-5s best %-5s%s%s' % (name, tier, dur(time.time() - t0), cap, base if base is not None else '-',
          best if best is not None else '-', gain, '   %d iter' % it if it else ''))

# (c) today's finds, and ports waiting
units = {l.split('\t')[0] for l in open('config/cfiles.tsv')}
def port_state(name):
    u = name.lower(); a = int(name[4:], 16)
    if u in units or queue.get(a) == 'matched': return 'ported'
    if not os.path.exists('nonmatching/%s.c' % u): return 'no nonmatching attempt'
    outs = sorted(glob.glob('%s/%s/output-0-*/source.c' % (P, name)))
    if not outs: return 'no output'
    h = hashlib.sha1(open(outs[0], 'rb').read()).hexdigest()
    pt = '%s/%s/port.txt' % (P, name)
    if os.path.exists(pt) and (x := open(pt).read().rstrip('\n').split('\t'))[0] == h: return 'PORT FAILED: ' + (x[1] if len(x) > 1 else '?')
    return 'waiting for pre-flight'
finds = []
if os.path.exists(P + '/runs.tsv'):
    for l in list(open(P + '/runs.tsv'))[1:]:
        f = l.rstrip('\n').split('\t')
        if len(f) >= 10 and f[1].startswith(today) and f[9] == '0': finds.append(f)
print('\n(c) finds %s: %d' % ('today' if not DAY else 'on ' + today, len(finds)))
for f in finds:
    print('   %s  %s%s  %s after %s  -> %s' % (f[3], f[4], '' if f[5] == '-' else ' turn ' + f[5], f[1][11:16], dur(int(f[2])), port_state(f[3])))
waiting, failed = [], []
for d in sorted(glob.glob(P + '/FUN_*/output-0-*')):
    name = d.split('/')[2]
    if name in [w for w, _ in waiting + failed]: continue
    s = port_state(name)
    if s == 'waiting for pre-flight': waiting.append((name, s))
    elif s.startswith('PORT FAILED'): failed.append((name, s))
print('   waiting to be ported (next batch pre-flight): %d%s' % (len(waiting), ('  ' + ' '.join(n for n, _ in waiting)) if waiting else ''))
print('   failed ports, need a hand port (fn.py check): %d' % len(failed))
for n, s in failed: print('     %s  %s' % (n, s[13:]))

# (d) this week
since = (date.today() - timedelta(days=6)).isoformat()
out = sh(PY, '-I', 'scripts/permstats.py', '--since', since).split('\nbefore runs.tsv')[0].rstrip('\n').split('\n')
print('\n(d) finds per hour since %s (permstats)' % since)
for l in out[1:]: print(' ' + l)
