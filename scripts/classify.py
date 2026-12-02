"""Final game/library label per function = HMM (scripts/segment.py -> build/segments.tsv) + call-graph propagation + hard rules.
Hard rules: a function whose start is 8 mod 16 is library (CodeWarrior aligns to 16, GCC-built libraries to 8).
Call graph: jal edges, lui+addiu/ori code-pointer constants, pointer words in the data region.
Propagation: game with p<0.8 whose callers are all library -> library; library with p>0.2 whose callers are all game -> game.
Pocket review (after propagation): a function containing `syscall` is library (libkernl stubs, 16-byte aligned like CodeWarrior code).
Then every run of <=100 functions is re-examined against its neighbours: edges (calls, address constants) that leave the run go mostly
to the other class -> the run flips (library->game only if every function is 16-aligned). Decisions are logged in the report.
Outputs build/labels.json {hexaddr: 'game'|'lib'} and build/classify_report.txt (pockets, only-game-callee list, counts)."""
import bisect, collections, json, os, struct
e = open(os.environ.get('ORIG', 'orig/SLPS_256.60'), 'rb').read()
W = lambda a: struct.unpack_from('<I', e, a - 0xFFF00)[0]
CODE_HI = 0x358400
seg = [(int(l.split('\t')[0], 16), float(l.split('\t')[1])) for l in open('build/segments.tsv')]
A = [a for a, _ in seg]; P = dict(seg); Aset = set(A)
lab = {a: ('game' if p >= .5 and a % 16 == 0 else 'lib') for a, p in seg}
def owner(x): i = bisect.bisect_right(A, x) - 1; return A[i] if i >= 0 else None
sz = {A[i]: (A[i + 1] if i + 1 < len(A) else CODE_HI) - A[i] for i in range(len(A))}
callers = collections.defaultdict(set); dataref = collections.Counter(); last_lui = {}
for a in range(0x100000, CODE_HI, 4):
    w = W(a); op = w >> 26
    if op == 3:
        t = (w & 0x3FFFFFF) << 2
        if t in Aset: callers[t].add(owner(a))
    elif op == 0xF: last_lui[(w >> 16) & 31] = ((w & 0xFFFF) << 16, a)
    elif op in (9, 0xD):
        rs = (w >> 21) & 31
        if rs in last_lui and a - last_lui[rs][1] <= 24:
            v = last_lui[rs][0] + (struct.unpack('<h', struct.pack('<H', w & 0xFFFF))[0] if op == 9 else w & 0xFFFF)
            if v in Aset and v != owner(a): callers[v].add(owner(a))
for a in range(CODE_HI, 0x4056FF - 3, 4):
    if W(a) in Aset: dataref[W(a)] += 1
# callees
callees = collections.defaultdict(set)
for f, cs in callers.items():
    for c in cs: callees[c].add(f)
sysc = {a for a in A if any((W(x) & 0xFC00003F) == 0x0c for x in range(a, (A[A.index(a) + 1] if A.index(a) + 1 < len(A) else CODE_HI), 4))} if False else set()
for i, a in enumerate(A):
    end = A[i + 1] if i + 1 < len(A) else CODE_HI
    if any((W(x) & 0xFC00003F) == 0x0c for x in range(a, end, 4)): sysc.add(a); lab[a] = 'lib'
lab0 = dict(lab); flips = 0; ch = True
while ch:
    ch = False
    for a in A:
        c = callers[a] - {a}
        if not c: continue
        if lab[a] == 'game' and P[a] < .8 and all(lab[x] == 'lib' for x in c): lab[a] = 'lib'; ch = True; flips += 1
        elif lab[a] == 'lib' and a % 16 == 0 and P[a] > .2 and all(lab[x] == 'game' for x in c): lab[a] = 'game'; ch = True; flips += 1
decisions = []
def build_runs():
    rs = []
    for a in A:
        if rs and rs[-1][0] == lab[a]: rs[-1][2].append(a)
        else: rs.append([lab[a], a, [a]])
    return rs
for sweep in range(5):
    changed = False
    for r in build_runs():
        kind, start, fs = r
        if len(fs) > 100: continue
        fset = set(fs); other = 'lib' if kind == 'game' else 'game'
        out = [x for f in fs for x in (callers[f] - fset)] + [x for f in fs for x in (callees[f] - fset)]
        if not out: continue
        frac_other = sum(1 for x in out if lab.get(x) == other) / len(out)
        if kind == 'lib' and not all(f % 16 == 0 for f in fs): continue
        if any(f in sysc for f in fs) and kind == 'game': continue
        if frac_other >= 0.8:
            for f in fs:
                if f not in sysc: lab[f] = other
            decisions.append('%s run %06x n=%d bytes=%d: %.0f%% of %d external edges go to %s -> %s' % (kind, start, len(fs), sum(sz[f] for f in fs), 100 * frac_other, len(out), other, other)); changed = True
        elif frac_other >= 0.5: decisions.append('UNCERTAIN %s run %06x n=%d: %.0f%% of %d external edges go to %s (kept)' % (kind, start, len(fs), 100 * frac_other, len(out), other))
    if not changed: break
# tiny pockets: repeatedly take the smallest run under 500 bytes and give it the class of its larger neighbour, unless a hard rule
# forbids it (a start at 8 mod 16 or a syscall cannot become game). Logged.
while True:
    rs = build_runs()
    cand = []
    for i, (kind, start, fs) in enumerate(rs):
        size = sum(sz[f] for f in fs)
        if size >= 500 or len(rs) < 2: continue
        nbs = [rs[k] for k in (i - 1, i + 1) if 0 <= k < len(rs)]
        big = max(nbs, key=lambda r: sum(sz[f] for f in r[2]))
        if big[0] == kind: continue
        if big[0] == 'game' and (not all(f % 16 == 0 for f in fs) or any(f in sysc for f in fs)): continue
        cand.append((size, start, kind, fs, big[0]))
    if not cand: break
    size, start, kind, fs, new = min(cand)
    for f in fs: lab[f] = new
    decisions.append('tiny %s run %06x n=%d bytes=%d -> %s (larger neighbour)' % (kind, start, len(fs), size, new))
import os
if os.path.exists('config/label_overrides.tsv'):   # pinned labels (borderline functions that a re-fit must not flip)
    for l in open('config/label_overrides.tsv'):
        if l.strip() and not l.startswith('#'): a_, v_ = l.split('\t')[:2]; lab[int(a_, 0)] = v_
json.dump({hex(a): lab[a] for a in A}, open('build/labels.json', 'w'))
runs = build_runs()
rep = open('build/classify_report.txt', 'w')
only_game_callee = [a for a in A if lab[a] == 'lib' and a % 16 == 0 and callers[a] - {a} and all(lab[x] == 'game' for x in callers[a] - {a})]
rep.write('functions %d, game %d (%d bytes), lib %d (%d bytes), flips by call graph %d\n' % (len(A), sum(v == 'game' for v in lab.values()), sum(sz[a] for a in A if lab[a] == 'game'), sum(v == 'lib' for v in lab.values()), sum(sz[a] for a in A if lab[a] == 'lib'), flips))
rep.write('runs %d; game runs %d; lib runs %d\n' % (len(runs), sum(r[0] == 'game' for r in runs), sum(r[0] == 'lib' for r in runs)))
rep.write('functions with a syscall (forced library): %d\n' % len(sysc))
rep.write('pocket decisions:\n  ' + '\n  '.join(sorted(set(decisions))) + '\n')
rep.write('lib-labelled, 16-aligned, all callers game (still lib): %d\n' % len(only_game_callee))
rep.write('game-labelled with no caller and no pointer: %d\n' % sum(1 for a in A if lab[a] == 'game' and not (callers[a] - {a}) and not dataref[a]))
print(open('build/classify_report.txt').read())
