"""Survey of the parked queue rows -> docs/PARKED.tsv (generated; do not edit by hand). Read-only apart from that file and build/diffkind_*.o.
One row per open row (status parked, deferred or failed), ordered by best % descending (the order the parked tier works in):
  addr name size best_pct kind diff group group_src opus_attempts parked_perm note status
  kind/diff   scripts/diffkind.py on nonmatching/<unit>.c (through gap.sh, like the build): register / structural / exact / error, and its detail
  group       cause group (docs/PASS-PLAN.md section 4e letters A..M); group_src says where it came from:
              `hand` config/parked_groups.tsv (addr<TAB>group, overrides), `explain` config/parked_diag.tsv (scripts/explain_all.py,
              the compiler's own decisions), `plan` the PASS-PLAN 4e table, `notes` keywords in the queue note, `-` none
  opus_attempts  Opus attempts on record (docs/MODELS.tsv rows with model opus), parked_perm  yes if run in the parked-permuter tier
Usage: python3 -I scripts/parked_survey.py [--check]    (--check: exit 1 if docs/PARKED.tsv differs from a fresh survey; writes nothing)
       python3 -I scripts/parked_survey.py --summary    (also print counts by size, best %, kind and group)"""
import collections, concurrent.futures as cf, os, re, subprocess, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
PY = sys.executable; OUT = 'docs/PARKED.tsv'
KW = [('C', r'data layout|rodata|jump table|16-aligned|\.data|section|reloc names|image differs|verify DIFFERENT'),
      ('H', r'float const|constant pool|li\.s'), ('I', r'unroll|vararg|va_'), ('L', r'delay[- ]slot|\bjal\b'),
      ('B', r'GS packet|packet'), ('A', r'operand order|commut|operands swapped'),
      ('J', r'sign[- ]extend|zero[- ]extend|slti|andi 0xff|\bseb\b|\bseh\b|dsll32|char cast'),
      ('K', r'kept in a register|not folded|folded|%hi|%lo|\blui\b'),
      ('D', r'branch|switch|dead|beql|bnel|likely|shared return|block order'),
      ('E', r'schedul|load order|store order|reload|volatile|adjacent'), ('M', r'inline|\bCSE\b|common sub'),
      ('F', r'regalloc|register alloc|s0/s1|swap|loop|register')]

def plan_groups():
    s = open('docs/PASS-PLAN.md').read(); g = {}
    if '## 4e.' not in s: return g
    sec = s[s.index('## 4e.'):]; sec = sec[:sec.index('\n## ', 5)] if '\n## ' in sec[5:] else sec
    for l in sec.split('\n'):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 4 and len(c[1]) == 1 and c[1].isalpha():
            for a in re.findall(r'0x[0-9A-Fa-f]+', c[3]): g[int(a, 16)] = c[1]
    return g

def main():
    pct = {}
    for l in open('config/queue_pct.tsv'):
        p = l.split()
        if len(p) == 2 and p[0].startswith('0x'): pct[int(p[0], 16)] = float(p[1])
    hand = {}
    if os.path.exists('config/parked_groups.tsv'):
        for l in open('config/parked_groups.tsv'):
            p = l.split('\t')
            if len(p) >= 2 and p[0].startswith('0x'): hand[int(p[0], 16)] = p[1].strip()
    plan = plan_groups()
    diag = {}   # scripts/explain_all.py: the cause from the compiler's own decisions
    if os.path.exists('config/parked_diag.tsv'):
        for l in open('config/parked_diag.tsv'):
            p = l.rstrip('\n').split('\t')
            if len(p) >= 2 and p[0].startswith('0x') and p[1] not in ('-', 'error', 'match'): diag[int(p[0], 16)] = p[1]
    opus = collections.Counter()
    if os.path.exists('docs/MODELS.tsv'):
        for l in open('docs/MODELS.tsv'):
            c = l.rstrip('\n').split('\t')
            if len(c) >= 4 and c[3] == 'opus' and c[1].startswith('0x'): opus[int(c[1], 16)] += 1
    tried = set()
    if os.path.exists('build/permuter/parked_tried.tsv'):
        tried = {int(l.split('\t')[0], 16) for l in open('build/permuter/parked_tried.tsv') if l.strip()}
    rows = []
    for l in open('docs/QUEUE.md'):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 9 and c[1].isdigit() and c[8] in ('parked', 'deferred', 'failed'): rows.append(c)
    def kind(c):
        a = int(c[2], 16); u = 'fun_%08x' % a
        if not os.path.exists('nonmatching/%s.c' % u): return 'no-attempt', '-'
        r = subprocess.run([PY, '-I', 'scripts/diffkind.py', u, hex(a), c[4]], capture_output=True, text=True)
        k = r.stdout.strip() or 'error'
        if r.returncode: k = 'error'
        w = k.split(' ', 1); return w[0], (w[1] if len(w) > 1 else '-')
    with cf.ThreadPoolExecutor(4) as ex: kinds = list(ex.map(kind, rows))
    out = []
    for c, (k, d) in zip(rows, kinds):
        a = int(c[2], 16); note = re.sub(r'\s+', ' ', c[9]).replace('\t', ' ')
        if a in hand: g, gs = hand[a], 'hand'
        elif a in diag: g, gs = diag[a], 'explain'
        elif a in plan: g, gs = plan[a], 'plan'
        else:
            g, gs = next(((x, 'notes') for x, p in KW if re.search(p, note, re.I)), ('-', '-'))
        out.append([hex(a), c[3], c[4], '%.1f' % pct[a] if a in pct else '-', k, d, g, gs, str(opus[a]), 'yes' if a in tried else 'no', note[:240], c[8]])
    out.sort(key=lambda r: (-(float(r[3]) if r[3] != '-' else -1), int(r[2]), r[0]))
    text = '\t'.join(['addr', 'name', 'size', 'best_pct', 'kind', 'diff', 'group', 'group_src', 'opus_attempts', 'parked_perm', 'note', 'status']) + '\n'
    text += ''.join('\t'.join(r) + '\n' for r in out)
    if '--check' in sys.argv:
        same = os.path.exists(OUT) and open(OUT).read() == text
        print('docs/PARKED.tsv is %s' % ('up to date' if same else 'STALE (run scripts/parked_survey.py)')); sys.exit(0 if same else 1)
    open(OUT, 'w').write(text); print('%s: %d open rows (%s)' % (OUT, len(out), ', '.join('%s %d' % kv for kv in sorted(collections.Counter(r[11] for r in out).items()))))
    if '--summary' in sys.argv:
        sb = lambda s: '<=128' if s <= 128 else '<=256' if s <= 256 else '<=512' if s <= 512 else '<=1024' if s <= 1024 else '>1024'
        pb = lambda p: 'none' if p == '-' else '>=99' if float(p) >= 99 else '97-99' if float(p) >= 97 else '95-97' if float(p) >= 95 else '90-95' if float(p) >= 90 else '<90'
        for name, f in (('size', lambda r: sb(int(r[2]))), ('best %', lambda r: pb(r[3])), ('kind', lambda r: r[4]), ('group', lambda r: r[6]),
                        ('kind at >=95%', lambda r: r[4] if r[3] != '-' and float(r[3]) >= 95 else None)):
            cnt = collections.Counter(f(r) for r in out); cnt.pop(None, None)
            print('  %-14s %s' % (name, '  '.join('%s %d' % kv for kv in sorted(cnt.items()))))
        by = collections.defaultdict(lambda: [0, 0])
        for r in out: by[r[6]][0] += 1; by[r[6]][1] += int(r[2])
        print('  group rows/bytes: ' + '  '.join('%s %d/%d' % (g, n, b) for g, (n, b) in sorted(by.items())))
        bb = collections.defaultdict(lambda: [0, 0])
        for r in out: bb[pb(r[3])][0] += 1; bb[pb(r[3])][1] += int(r[2])
        print('  best % rows/bytes: ' + '  '.join('%s %d/%d' % (g, n, b) for g, (n, b) in sorted(bb.items())))
main()
