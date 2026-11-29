"""Pad scan of saved attempts (CPU only; writes build/padscan/ and build/padscan.tsv): compile each nonmatching/ attempt of a parked or
deferred queue row (or the given units) with GAP_ENV_PAD = 0, 100, ..., 2400 and the default 930, and count the differing words against
the original (relocated fields masked, as scripts/optsweep.py). A row that differs at 930 and is word-identical at some pad is a
candidate for config/gap_pad.tsv (docs/TOOLS.md): a human starts the unit from the attempt, adds the pad (mid-window) with the scan
as the reason, and runs fn.py check / make verify.
  python3 -I scripts/padscan.py [--jobs N] [--step S] [UNIT ...]"""
import concurrent.futures as cf, os, re, struct, subprocess, sys
sys.path.append(os.path.dirname(os.path.abspath(__file__)))
argv = sys.argv; sys.argv = ['x']
import calibrate as C
sys.argv = argv
R = os.getcwd(); OUT = 'build/padscan'; os.makedirs(OUT, exist_ok=True)
JOBS = int(argv[argv.index('--jobs') + 1]) if '--jobs' in argv else 4
STEP = int(argv[argv.index('--step') + 1]) if '--step' in argv else 100
PADS = sorted(set(range(0, 2401, STEP)) | {930})
args = [a for i, a in enumerate(argv[1:], 1) if not a.startswith('--') and argv[i - 1] not in ('--jobs', '--step')]
Q = {}
for l in open('docs/QUEUE.md'):
    c = [x.strip() for x in l.split('|')]
    if len(c) > 9 and c[1].isdigit(): Q[int(c[2], 16)] = (c[3], int(c[4]) if c[4].isdigit() else None, c[8])
SYM = {}
for l in open('config/symbol_addrs.txt'):
    m = re.match(r'(\w+) = (0x[0-9A-Fa-f]+);', l)
    if m and not m.group(1).startswith(('g_', 'D_')): SYM.setdefault(int(m.group(2), 16), m.group(1))
def addr(u):
    m = re.match(r'fun_([0-9a-f]{8})$', u); return int(m.group(1), 16) if m else None
units = args or sorted(os.path.basename(p)[:-2] for p in __import__('glob').glob('nonmatching/*.c')
                       if addr(os.path.basename(p)[:-2]) in Q and Q[addr(os.path.basename(p)[:-2])][2] in ('parked', 'deferred'))
def words(o, a, size):
    try: new, rel = C.extract(o, SYM.get(a, 'FUN_%08x' % a), size)
    except Exception: return None
    orig = C.original(a, size)
    while len(orig) > len(new) and orig[-4:] == b'\0\0\0\0': orig = orig[:-4]
    if len(new) != len(orig): return 9999 + abs(len(new) - len(orig)) // 4
    bad = 0
    for i in range(len(orig) // 4):
        x, = struct.unpack_from('<I', orig, i * 4); y, = struct.unpack_from('<I', new, i * 4)
        if i in rel: m = 0xFC000000 if (x >> 26) in (2, 3) else 0xFFFF0000; x &= m; y &= m
        bad += x != y
    return bad
def scan(u):
    a = addr(u); size = Q.get(a, (None, None, None))[1]; res = {}
    for p in PADS:
        o = '%s/%s.%d.o' % (OUT, u, p)
        if os.path.exists(o): os.remove(o)
        env = dict(os.environ, GAP_ENV_PAD=str(p))
        r = subprocess.run([R + '/scripts/gap.sh', 'mwcps2-3.0.1b198-051011', 'nonmatching/%s.c' % u, o, '-O4,p', '-i', R + '/src', '-i', R + '/include'],
                           env=env, capture_output=True, text=True)
        res[p] = words(o, a, size) if r.returncode == 0 and os.path.exists(o) else None
        if os.path.exists(o): os.remove(o)
    return u, res
rows = []
with cf.ThreadPoolExecutor(JOBS) as ex:
    for u, res in ex.map(scan, units):
        base = res.get(930); vals = {p: w for p, w in res.items() if w is not None}
        best = min(vals.values()) if vals else None
        win = [p for p, w in sorted(vals.items()) if w == 0]
        kind = 'MATCH-AT-PAD' if base and win else 'pad-sensitive' if len(set(vals.values())) > 1 else 'stable'
        rows.append((u, kind, base, best, win, res))
        if kind != 'stable': print('%-14s %-13s at 930: %s, best %s at %s%s' % (u, kind, base, best, ','.join(str(p) for p, w in sorted(vals.items()) if w == best)[:60], ('; word-identical at ' + ','.join(map(str, win))) if win else ''))
with open('build/padscan.tsv', 'w') as f:
    f.write('unit\tkind\twords_at_930\tbest_words\tmatching_pads\t' + '\t'.join('pad%d' % p for p in PADS) + '\n')
    for u, kind, base, best, win, res in rows:
        f.write('%s\t%s\t%s\t%s\t%s\t%s\n' % (u, kind, base, best, ','.join(map(str, win)), '\t'.join('' if res[p] is None else str(res[p]) for p in PADS)))
print('%d attempts scanned at %d pads: %d match at another pad, %d pad-sensitive, %d stable; build/padscan.tsv' % (
    len(rows), len(PADS), sum(r[1] == 'MATCH-AT-PAD' for r in rows), sum(r[1] == 'pad-sensitive' for r in rows), sum(r[1] == 'stable' for r in rows)))
