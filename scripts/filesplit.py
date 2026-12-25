"""Candidate source-file boundaries in the game code from layout evidence (CPU only, read-only).

A CodeWarrior object file puts its .text, .rodata and .data in the same link order, so where file A comes before file B,
everything A defines in a section comes before everything B defines there. That gives two "same file" (join) signals:
  shared   a constant or string referenced by two functions not far apart (<= SPAN functions) -> one literal pool, one file
           (strong for the rodata/string region; for .data it may be a global shared across files, so only `weak`)
  inverted function j after i references a data item that only j uses, placed before an item that only i uses (weak when an item
           between the two is referenced by a function far from i..j: then the 'only i' item is another file's)
           (both items single-function, so very likely defined in that file) -> no file boundary between i and j
and these "different file" (split) signals:
  divcheck one function has the divide-by-zero trap (`break 0,7`, include/divcheck.h), a neighbour divides by a non-constant
           without it -> a boundary somewhere between them (or a pragma toggle inside the file)
  segment  the GCC library block between game1 and game2 (functions at 8 mod 16 are GCC: docs/LOG.md)
  pragma   matched src/ units with different per-function pragmas (weak: push/pop works inside a file)
A run of functions linked by strong joins is a candidate file. Usage:
  python3 -I scripts/filesplit.py [--all] [--tsv OUT]   list candidates (default: only runs whose functions are all matched C units)
Needs build/fp.tsv (functions) and build/dataref.tsv (scripts/dataref.py)."""
import bisect, collections, re, struct, sys, os

SPAN = 12                       # max distance (in functions) between two users of one shared literal
DATA, CONST, HI = 0x358400, 0x3D4700, 0x405700   # .data below CONST, .rodata (constants + strings) above (config/cfiles.tsv header)
GAME = ((0x12E830, 0x1A8250), (0x2FDFF0, 0x358400))
elf = open(os.environ.get('ORIG', 'orig/SLPS_256.60'), 'rb').read()
W = lambda a: struct.unpack_from('<I', elf, a - 0xFFF00)[0]

F = sorted((int(f[0], 16), int(f[1]) * 4) for f in (l.split('\t') for l in open('build/fp.tsv')) if f[0] != 'addr')
S = [a for a, _ in F]
def fidx(x):
    i = bisect.bisect_right(S, x) - 1
    return i if i >= 0 and x < F[i][0] + F[i][1] else None
game = lambda a: any(lo <= a < hi for lo, hi in GAME)

Q = {}
for l in open('docs/QUEUE.md'):
    c = [x.strip() for x in l.split('|')]
    if len(c) > 9 and c[1].isdigit(): Q[int(c[2], 16)] = c[8]
units = {}                       # function start -> unit name (C units only)
for l in open('config/cfiles.tsv'):
    r = l.rstrip('\n').split('\t')
    if len(r) >= 3 and r[1].startswith('0x'):
        lo, hi = int(r[1], 16), int(r[2], 16)
        for a, _ in F:
            if lo <= a < hi: units[a] = r[0]

refs = collections.defaultdict(set)          # data address -> function indices referencing it
for l in open('build/dataref.tsv'):
    a, k, fr, op = l.rstrip('\n').split('\t'); i = fidx(int(fr, 16))
    if i is not None: refs[int(a, 16)].add(i)

def sec(a): return 'data' if DATA <= a < CONST else 'rodata' if CONST <= a < HI else None

# join edges: (i, j, kind, strength, detail)
E = []
for a, s in refs.items():
    if len(s) < 2 or sec(a) is None: continue
    lo, hi = min(s), max(s)
    if hi - lo <= SPAN and all(game(F[i][0]) for i in s):
        E.append((lo, hi, 'shared', 'strong' if sec(a) == 'rodata' else 'weak', '%s 0x%X used by %s' % (sec(a), a, ' '.join('0x%X' % F[i][0] for i in sorted(s)))))
single = collections.defaultdict(lambda: collections.defaultdict(list))   # section -> function index -> its single-use items
for a, s in refs.items():
    if len(s) == 1 and sec(a):
        i = next(iter(s))
        if game(F[i][0]): single[sec(a)][i].append(a)
RK = sorted(refs)
for sc, own in single.items():
    idx = sorted(own)
    for p in range(1, len(idx)):
        for q in range(max(0, p - 6), p):          # a few owners back
            i, j = idx[q], idx[p]
            if j - i > SPAN * 2: continue
            if min(own[j]) < max(own[i]):
                # sound only if both items lie in one file's data: an item between them that a function far from i..j references
                # means the "only i" item is not i's file's own (an element of another file's table, or a global defined elsewhere)
                lo_, hi_ = min(own[j]), max(own[i])
                far = [x for x in RK[bisect.bisect_right(RK, lo_):bisect.bisect_left(RK, hi_)] if any(f < i - 2 * SPAN or f > j + 2 * SPAN for f in refs[x])]
                d = '%s: 0x%X (only 0x%X) placed before 0x%X (only 0x%X)' % (sc, lo_, F[j][0], hi_, F[i][0])
                if far: E.append((i, j, 'inverted', 'weak', d + '; foreign item 0x%X between (referenced far away)' % far[0]))
                else: E.append((i, j, 'inverted', 'strong', d))

# split evidence
def words(i): return [W(F[i][0] + 4 * k) for k in range(F[i][1] // 4)]
def divkind(i):
    w = words(i); trap = 0x000001CD in w
    div = any((x >> 26) == 0 and (x & 0x3F) in (0x1A, 0x1B) for x in w) or any((x >> 26) == 0x1C and (x & 0x3F) in (0x1A, 0x1B) for x in w)
    return 'trap' if trap else 'div' if div else None
DK = {i: divkind(i) for i in range(len(F)) if game(F[i][0])}
prag = {}
for i, (a, _) in enumerate(F):
    u = units.get(a)
    if u and os.path.exists('src/%s.c' % u):
        p = sorted(set(re.findall(r'#pragma (\w+ (?:on|off))', open('src/%s.c' % u).read())))
        if p: prag[i] = ', '.join(p)

# candidate files: union of strong join spans
strong = sorted((i, j) for i, j, k, st, d in E if st == 'strong')
runs = []
for i, j in strong:
    if runs and i <= runs[-1][1]: runs[-1][1] = max(runs[-1][1], j)
    else: runs.append([i, j])

def describe(r):
    i, j = r; fs = list(range(i, j + 1))
    ev = [e for e in E if i <= e[0] and e[1] <= j]
    st = collections.Counter(Q.get(F[k][0], 'lib' if not game(F[k][0]) else '?') for k in fs)
    us = [units.get(F[k][0]) for k in fs]
    allc = all(Q.get(F[k][0]) == 'matched' and us[n] for n, k in enumerate(fs))
    dks = {DK.get(k) for k in fs} - {None}
    return dict(start=F[i][0], end=F[j][0] + F[j][1], n=len(fs), status=dict(st), units=sorted(set(u for u in us if u)), allc=allc,
                evidence=ev, conflict='divcheck mixed (trap and plain div)' if dks == {'trap', 'div'} else '',
                pragmas={F[k][0]: prag[k] for k in fs if k in prag})

if __name__ == '__main__':
    out = [describe(r) for r in runs]
    show = out if '--all' in sys.argv else [d for d in out if d['allc']]
    print('%d candidate files from strong joins (%d with all functions matched C units); %d join edges (%d strong)' % (
        len(out), sum(d['allc'] for d in out), len(E), len(strong)))
    for d in show:
        print('0x%X-0x%X  %d functions  %s  units: %s%s' % (d['start'], d['end'], d['n'], d['status'], ' '.join(d['units']),
              '  CONFLICT: ' + d['conflict'] if d['conflict'] else ''))
        for e in d['evidence'][:6]: print('    %-8s %-6s %s' % (e[2], e[3], e[4]))
        if len(d['evidence']) > 6: print('    ... %d more' % (len(d['evidence']) - 6))
        for a, p in d['pragmas'].items(): print('    pragma 0x%X: %s' % (a, p))
    if '--tsv' in sys.argv:
        with open(sys.argv[sys.argv.index('--tsv') + 1], 'w') as f:
            f.write('start\tend\tfunctions\tall_matched_c\tunits\tconflict\tevidence\n')
            for d in out: f.write('0x%X\t0x%X\t%d\t%s\t%s\t%s\t%s\n' % (d['start'], d['end'], d['n'], d['allc'], ' '.join(d['units']), d['conflict'],
                                  '; '.join('%s/%s %s' % (e[2], e[3], e[4]) for e in d['evidence'])))
