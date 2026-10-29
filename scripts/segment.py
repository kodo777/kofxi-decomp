"""Two-state HMM (game=CodeWarrior-like, lib=GCC-like) over functions in address order.
Emissions: nop-in-delay-slot count among branches+jals (binomial), optionally branch-likely count among branches (binomial; off by default,
CW emits beql/bnel too, 16 matched CW units contain them), and function start alignment (CodeWarrior aligns every function to 16, the GCC-built libraries only to 8: a start at 8 mod 16 is never game code).
Parameters fitted by EM over the whole binary; transitions are sticky. Needs build/fp.tsv (scripts/fingerprint.py).
Output: build/segments.tsv (addr, P(game), state) and a summary on stdout."""
import math, os, sys
USE_LIKELY = os.environ.get('SEG_LIKELY') == '1'; USE_NOP = os.environ.get('SEG_NOP', '1') == '1'
rows = [l.split('\t') for l in open('build/fp.tsv').read().splitlines()[1:]]
A = [int(r[0], 16) for r in rows]
F = [list(map(int, r[1:])) for r in rows]          # words br brnop likely jal jalnop ...
n1 = [f[1] + f[4] for f in F]; k1 = [f[2] + f[5] for f in F]      # control transfers, with nop delay slot
n2 = [f[1] for f in F]; k2 = [f[3] for f in F]                    # branches, branch-likely
def lb(k, n, p): return k * math.log(p) + (n - k) * math.log(1 - p)
p = {'g': [0.40, 0.06, 1 - 1e-9], 'l': [0.08, 0.15, 0.5]}   # [P(nop slot), P(likely), P(start 16-aligned)]; initial guesses, refined below
al = [a % 16 == 0 for a in A]
stay = float(sys.argv[1]) if len(sys.argv) > 1 else 0.995
for it in range(30):
    N = len(A)
    em = [[(lb(k1[i], n1[i], p[s][0]) if USE_NOP else 0) + (lb(k2[i], n2[i], p[s][1]) if USE_LIKELY else 0) + math.log(p[s][2] if al[i] else 1 - p[s][2]) for s in 'gl'] for i in range(N)]
    # forward-backward in log space
    ls, lc = math.log(stay), math.log(1 - stay)
    def lse(a, b): m = max(a, b); return m + math.log(math.exp(a - m) + math.exp(b - m))
    fw = [[em[0][0] - math.log(2), em[0][1] - math.log(2)]]
    for i in range(1, N):
        fw.append([em[i][s] + lse(fw[-1][s] + ls, fw[-1][1 - s] + lc) for s in (0, 1)])
    bw = [None] * N; bw[-1] = [0.0, 0.0]
    for i in range(N - 2, -1, -1):
        bw[i] = [lse(ls + em[i + 1][s] + bw[i + 1][s], lc + em[i + 1][1 - s] + bw[i + 1][1 - s]) if False else
                 lse(ls + em[i + 1][s] + bw[i + 1][s], lc + em[i + 1][1 - s] + bw[i + 1][1 - s]) for s in (0, 1)]
    post = []
    for i in range(N):
        a, b = fw[i][0] + bw[i][0], fw[i][1] + bw[i][1]; m = max(a, b)
        post.append(math.exp(a - m) / (math.exp(a - m) + math.exp(b - m)))
    for si, s in enumerate('gl'):
        w = [q if si == 0 else 1 - q for q in post]
        p[s][0] = min(.95, max(.01, sum(w[i] * k1[i] for i in range(N)) / max(1e-9, sum(w[i] * n1[i] for i in range(N)))))
        p[s][1] = min(.95, max(.005, sum(w[i] * k2[i] for i in range(N)) / max(1e-9, sum(w[i] * n2[i] for i in range(N)))))
        if si == 1: p[s][2] = min(.99, max(.05, sum(w[i] * al[i] for i in range(N)) / max(1e-9, sum(w))))   # game stays at 1-1e-9: an 8-aligned start is never game code
print('fitted: game nop=%.3f likely=%.3f aligned=%.3f | lib nop=%.3f likely=%.3f aligned=%.3f' % (*p['g'], *p['l']))
with open('build/segments.tsv', 'w') as o:
    for i in range(N): o.write('%06x\t%.3f\t%s\n' % (A[i], post[i], 'game' if post[i] >= .5 else 'lib'))
# runs
runs = []; cur = None
for i in range(N):
    s = 'game' if post[i] >= .5 else 'lib'
    if cur and cur[0] == s: cur[2] = A[i]; cur[3] += 1; cur[4] += (A[i + 1] - A[i]) if i + 1 < N else 0
    else:
        cur = [s, A[i], A[i], 1, (A[i + 1] - A[i]) if i + 1 < N else 0]; runs.append(cur)
print('runs with >=15 functions:')
for s, lo, hi, n, sz in runs:
    if n >= 15: print('  %s %06x-%06x funcs=%d bytes=%d' % (s, lo, hi, n, sz))
print('game funcs: %d  lib funcs: %d  (of %d)' % (sum(q >= .5 for q in post), sum(q < .5 for q in post), N))
