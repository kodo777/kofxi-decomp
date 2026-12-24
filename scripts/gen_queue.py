"""docs/QUEUE.md: game functions in matching order. Tiers: scene (functions in analysis/notes/SCENES.md, then what they call,
breadth-first, game code only), leaf (no calls, small first), rest (by size). Excluded: library-labelled, 8-mod-16 starts,
functions with syscall, UNCERTAIN game runs (except functions pinned in config/label_overrides.tsv: reviewed), and units already in config/cfiles.tsv (listed as matched).
Regenerating keeps from the existing QUEUE.md: the status/note cells, the name cell (fn.py rename keeps it current; symbol_addrs can hold
stray labels such as s_3465e0), the header text above the table, and every row it no longer generates whose status was set by hand or by a
tool (anything but todo: gcc-unit, asm-only, skip, ...; e.g. 0x20ED00 after it was relabelled library), placed after the row it followed.
Usage: python3 -I scripts/gen_queue.py"""
import csv, json, os, re, struct
OFF = 0xFFF00; CODE_HI = 0x358400; DATA_LO = 0x3D4700
lab = json.load(open('build/labels.json')); A = sorted(a for a in (int(k, 16) for k in lab) if a < CODE_HI)   # labels.json also has data-region starts (0x358910)
elf = open(os.environ.get('ORIG', 'orig/SLPS_256.60'), 'rb').read()
names = {}
for l in open('config/symbol_addrs.txt'):
    m = re.match(r'(\w+) = (0x[0-9A-Fa-f]+);', l)
    if m: names[int(m.group(2), 16)] = m.group(1)
end = {A[i]: (A[i + 1] if i + 1 < len(A) else CODE_HI) for i in range(len(A))}
# game functions inside the UNCERTAIN run(s) of the classifier report
unc = set()
for l in open('build/classify_report.txt'):
    m = re.search(r'UNCERTAIN game run ([0-9a-f]+) n=(\d+)', l)
    if m:
        s = int(m.group(1), 16); i = A.index(s); unc.update(A[i:i + int(m.group(2))])
unc -= {int(l.split('\t')[0], 16) for l in open('config/label_overrides.tsv') if l.startswith('0x')}   # reviewed (pinned): queued
fp = {int(r['addr'], 16): r for r in csv.DictReader(open('build/fp.tsv'), delimiter='\t')}
rod = {}
for l in open('build/dataref.tsv'):
    t, k, f, _ = l.split('\t')[:4]
    if int(t, 16) >= DATA_LO: rod.setdefault(next((a for a in reversed(A) if a <= int(f, 16)), 0), []).append(k)
calls, syscall = {}, set()
for a in A:
    c = set()
    for p in range(a, end[a], 4):
        w = struct.unpack_from('<I', elf, p - OFF)[0]
        if w >> 26 in (2, 3):
            t = (w & 0x3FFFFFF) << 2 | 0x00000000
            if t in end and (w >> 26 == 3 or not a <= t < end[a]): c.add(t)
        if w == 0x0C: syscall.add(a)
    calls[a] = c
cu = [r for r in csv.reader(open('config/cfiles.tsv'), delimiter='\t') if r and not r[0].startswith('#') and r[0] != 'name']
done = {a for r in cu for a in A if int(r[1], 0) <= a < int(r[2], 0)}
ok = lambda a: lab[hex(a)] == 'game' and a % 16 == 0 and a not in syscall and a not in unc
# scene tier
scene = []
if not os.path.exists('analysis/notes/SCENES.md'):   # local notes, not in git: regenerating without them would reorder the whole queue
    print('gen_queue.py: analysis/notes/SCENES.md not found (local only), docs/QUEUE.md left as it is'); raise SystemExit(0)
for l in open('analysis/notes/SCENES.md'):
    m = re.match(r'\|\s*(0x[0-9a-f]+|\d+)\s*\|\s*FUN_([0-9a-f]+)', l)
    if m and int(m.group(2), 16) not in scene: scene.append(int(m.group(2), 16))
tier = {}; order = []
def add(a, t):
    if a in tier or a not in end or not ok(a): return False
    tier[a] = t; order.append(a); return True
for a in scene: add(a, 'scene')
frontier = [a for a in scene if a in end]; depth = 0
while frontier and depth < 3:
    depth += 1; nxt = []
    for a in frontier:
        for c in sorted(calls.get(a, ()), key=lambda x: end[x] - x):
            if add(c, 'scene-d%d' % depth): nxt.append(c)
    frontier = nxt
rest = [a for a in A if a not in tier and ok(a)]
for a in sorted((a for a in rest if not calls[a]), key=lambda a: (end[a] - a, a)): add(a, 'leaf')
for a in sorted((a for a in rest if a not in tier), key=lambda a: (end[a] - a, a)): add(a, 'rest')
old = {}; oldname = {}; oldrows = []; header = None
if os.path.exists('docs/QUEUE.md'):
    txt = open('docs/QUEUE.md').read()
    m = re.search(r'(?m)^\|---\|.*\n', txt)
    if m: header = txt[:m.end()]
    for l in txt.split('\n'):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 9 and c[2].startswith('0x'):
            a = int(c[2], 16); old[a] = (c[8], c[9]); oldname[a] = c[3]; oldrows.append((a, c))
# matching order since 2026-10-30: scene, then all leaves (smallest first), then the scene-callee tiers, then the rest
RANK = {'scene': 0, 'leaf': 1, 'rest': 9}
order.sort(key=lambda a: RANK[tier[a]] if tier[a] in RANK else 2 + int(tier[a].split('-d')[1]))   # stable: keeps the order inside a tier
# retry tier: failed rows given a last Opus pass (fn.py retry) go to the very end and skip Sonnet (batch.sh)
for a in [a for a in order if old.get(a, ('',))[0] == 'retry']: order.remove(a); order.append(a); tier[a] = 'retry'
def flags(a):
    f = []
    if calls[a]: f.append('calls%d' % len(calls[a]))
    if int(fp[a]['cop1']): f.append('fpu')
    if a in rod: f.append('rodata' + str(len(rod[a])))
    return ','.join(f) or '-'
# rows of the old queue that this run does not generate but whose status was set (not todo): keep them, after the row they followed
gen = set(order); kept = {}; prev = None
for a, c in oldrows:
    if a in gen: prev = a
    elif c[8] != 'todo': kept.setdefault(prev, []).append(c)
lines = []
for a in [None] + order:
    if a is not None:
        st, nt = old.get(a, ('matched', 'done before the queue existed') if a in done else ('todo', ''))
        if a in done and st == 'todo': st = 'matched'
        cs = ' '.join(names.get(c, 'FUN_%08x' % c)[4:] if names.get(c, 'FUN_').startswith('FUN_') else names[c] for c in sorted(calls[a]))
        lines.append(['0x%x' % a, oldname.get(a, names.get(a, 'FUN_%08x' % a)), str(end[a] - a), tier[a], flags(a), cs[:60].rstrip(), st, nt])
    for c in kept.get(a, ()): lines.append(c[2:10]); print('kept (not generated, status %s): %s %s' % (c[8], c[2], c[3]))
with open('docs/QUEUE.md', 'w') as o:
    if header: o.write(header)
    else: o.write('''# Matching queue (generated by scripts/gen_queue.py; status/note cells are edited by scripts/fn.py)

Order: `scene` (SCENES.md functions) -> `leaf` (no calls, smallest first) -> `scene-dN` (callees of scenes, depth N) -> `rest` (by size).
Excluded: library-labelled code, 8-mod-16 starts, functions with `syscall`, UNCERTAIN game runs not reviewed in config/label_overrides.tsv
(the old kept library pockets 0x15A150, 0x178CF0, 0x31B5E0, 0x324E30 were relabelled game on 2026-12-20/21: docs/CLASSIFICATION.md).
Flags: `callsN` distinct callees, `fpu` uses cop1, `rodataN` N references into the rodata area (jump table / string / float constant;
these need a rodata range in config/cfiles.tsv, see docs/MATCHING-TIPS.md).
Status: `todo`, `matched`, `failed` (best attempt in nonmatching/<name>.c), `skip` (a human decision: `fn.py skip ADDR "reason" --human`; agents block instead), `blocked` (tooling/data layout, reason in the note; never picked), `retry` (failed row given a last Opus pass; picked after all `todo`, tier `retry`, at the end), `parked` (stop-loss: failed every stage, revisit after the struct/naming passes; never picked), `asm-only` (permanent asm: nop sleds, halt stubs; never picked), `gcc-unit` (GCC-built code, not CW; see docs/GCC-UNITS.md; never picked by `next`).

| # | addr | name | size | tier | flags | callees | status | note |
|---|---|---|---|---|---|---|---|---|
''')
    for i, r in enumerate(lines, 1): o.write('| %d | %s |\n' % (i, ' | '.join(r)))
import collections
print(len(order), 'queued', dict(collections.Counter(tier.values())))
