"""Permuter finds per hour, by setting: python3 -I scripts/permstats.py [--since YYYY-MM-DD]
From build/permuter/runs.tsv (one row per finished run, written by scripts/permute_all.sh since 2026-12-06): per (tier, turn, hour cap, jobs)
the runs, permuter hours used, score-0 finds, finds per hour, runs improved without a match (best < base), and the median minutes to a find.
Then the same for the runs logged before runs.tsv existed (summary.txt lines with a best score, queue 2 h / parked 3 h caps): their run time
is estimated as the gap to the previous summary line, capped at the hour cap (one worker at a time then), so it is a rough baseline only.
Paused time (test-batch.sh SIGSTOPs the workers, build/permuter/pauses.tsv) is subtracted from the runs it overlaps.
Read-only."""
import os, re, statistics, sys
from datetime import datetime
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
args = sys.argv[1:]; since = ''
if args[:1] == ['--since'] and len(args) == 2: since = args[1]
elif args: sys.exit(__doc__)
T = lambda s: datetime.strptime(s, '%Y-%m-%d %H:%M:%S')

def table(title, runs):   # runs: (key, secs, base, best)
    g = {}
    for k, secs, base, best in runs: g.setdefault(k, []).append((secs, base, best))
    print(title)
    if not g: print('  (none)'); return
    print('  %-26s %5s %8s %6s %8s %9s %11s' % ('tier turn cap jobs', 'runs', 'hours', 'zeros', 'zeros/h', 'improved', 'median min'))
    for k in sorted(g):
        v = g[k]; h = sum(s for s, _, _ in v) / 3600; z = [s for s, _, b in v if b == 0]
        imp = sum(1 for _, ba, b in v if b is not None and ba is not None and 0 < b < ba)
        print('  %-26s %5d %8.1f %6d %8.2f %9d %11s' % (k, len(v), h, len(z), len(z) / h if h else 0, imp,
                                                     '%.0f' % (statistics.median(z) / 60) if z else '-'))
    a = [x for v in g.values() for x in v]; h = sum(s for s, _, _ in a) / 3600; z = sum(1 for _, _, b in a if b == 0)
    print('  %-26s %5d %8.1f %6d %8.2f' % ('all', len(a), h, z, z / h if h else 0))

num = lambda x: int(x) if x.isdigit() else None
PAUSES = [tuple(T(x) for x in l.rstrip('\n').split('\t')[:2]) for l in open('build/permuter/pauses.tsv') if l.count('\t') >= 1] if os.path.exists('build/permuter/pauses.tsv') else []
def paused(a, b):   # seconds of [a, b] spent paused
    return sum(max(0, (min(b, e) - max(a, s)).total_seconds()) for s, e in PAUSES)
runs, first = [], None
if os.path.exists('build/permuter/runs.tsv'):
    for l in list(open('build/permuter/runs.tsv'))[1:]:
        f = l.rstrip('\n').split('\t')
        if len(f) < 10: continue
        first = first or f[0]
        if f[0] < since: continue
        runs.append(('%s %s %sh -j%s' % (f[4], f[5], f[6], f[7]), max(0, int(f[2]) - paused(T(f[0]), T(f[1]))), num(f[8]), num(f[9])))
table('build/permuter/runs.tsv%s:' % (' since ' + since if since else ''), runs)

old, prev = [], None
if os.path.exists('build/permuter/summary.txt'):
    for l in open('build/permuter/summary.txt'):
        m = re.match(r'(\S+ \S+) (\S+) done( \(parked tier\))?: .*base score = (\d+) best (\S+)', l)
        ts = l[:19]
        if first and ts >= first: break
        if m and prev and ts >= since:
            cap = 3 * 3600 if m.group(3) else 2 * 3600
            secs = min((T(ts) - T(prev)).total_seconds(), cap)
            old.append(('%s (est.) %dh' % ('parked' if m.group(3) else 'queue', cap // 3600), secs, int(m.group(4)), num(m.group(5))))
        if re.match(r'\d{4}-\d\d-\d\d \d\d:\d\d:\d\d ', l): prev = ts
table('\nbefore runs.tsv (summary.txt, run time estimated from the gap to the previous line):', old)
