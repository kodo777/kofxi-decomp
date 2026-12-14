"""Run scripts/explain.py on every parked row (CPU only) and turn its findings into a cause group per row.

Usage: python3 -I scripts/explain_all.py [-j N] [--deferred] [--only ADDR,...] [--notes]
  Rows: the parked rows of docs/QUEUE.md with an attempt in nonmatching/ (--deferred: deferred rows too; --only: these).
  Each row's findings go to build/explain/all/<addr>.json (explain.py --json); the summary to config/parked_diag.tsv:
    addr  group  easy  cats  diagnosis
  group   the cause from the findings (docs/PARKED-GROUPS.md letters; N = label alignment), '-' when the findings do not
          decide it (unexplained opcode/immediate/missing/extra words outnumber the explained structural ones):
          parked_survey.py then keeps the plan/notes group
  easy    'easy' when the row has at most 3 findings, at least one structural, all explained (delay-slot choice,
          label alignment, operand order, signedness, a scheduler pick or a moved instruction; no unexplained
          missing/extra/opcode/immediate word); 'swap' when it is register-only with at most 3 findings; else '-'
  cats    finding categories with counts (explain.py: reg-taken, slot-move, nop-align, sched-tie, ...)
  diagnosis  the first findings' explanations, one line (fn.py brief prints it in the parked-tier prompt)
  solver  rows with reg-taken findings: scripts/colorsolve.py --summary (which node must be created first / whose spill cost
          must change so the colouring order flips), '-' otherwise
  --notes  also put a one-line `[explain YYYY-MM-DD: ...]` prefix in each row's queue note (replacing an older one).
Register findings that come with structural ones are counted but do not decide the group (they usually follow from the
structural difference). Read-only for the repo apart from config/parked_diag.tsv (and docs/QUEUE.md with --notes).
"""
import collections, concurrent.futures as cf, datetime, json, os, re, subprocess, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
OUT = 'build/explain/all'
GROUP = {'operand-order': 'A', 'slot-move': 'D', 'slot-copy': 'D', 'slot-own': 'D', 'missing-copied-slot': 'D', 'branch-likely': 'D',
         'nop-branch': 'D', 'nop-align': 'N', 'nop-hazard': 'E', 'sched-tie': 'E', 'sched-pressure': 'E', 'sched-dag': 'E',
         'sched-notready': 'E', 'order': 'E', 'moved': 'E', 'order-block': 'D', 'sign': 'J'}
PREC = 'DNAJE'   # tie order between structural groups
UNEXPLAINED = {'missing', 'extra', 'imm', 'opcode', 'extra-nop', 'order', 'order-block'}


def rows(deferred):
    want = ('parked', 'deferred') if deferred else ('parked',)
    for l in open('docs/QUEUE.md'):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 9 and c[1].isdigit() and c[8] in want:
            a = int(c[2], 16)
            if os.path.exists('nonmatching/fun_%08x.c' % a):
                yield a, int(c[4])


def run(a, size):
    j = '%s/0x%x.json' % (OUT, a)
    if os.path.exists(j):
        os.unlink(j)
    p = subprocess.run([sys.executable, '-I', 'scripts/explain.py', '0x%x' % a, '--size', str(size), '--json', j, '--quiet'],
                       capture_output=True, text=True, timeout=900)
    if not os.path.exists(j):
        m = re.search(r'not implemented: \S+', p.stderr)   # a pass the native compiler lacks (e.g. #pragma opt_unpromotetypes)
        return a, None, ('native ' + m.group(0)) if m else (p.stderr.strip().splitlines() or ['no output'])[-1]
    d = json.load(open(j))
    d['solver'] = '-'
    if any(f['cat'] == 'reg-taken' for f in d['findings']):   # scripts/colorsolve.py: the creation order / cost that flips the colouring
        p = subprocess.run([sys.executable, '-I', 'scripts/colorsolve.py', '0x%x' % a, '--summary'], capture_output=True, text=True,
                           timeout=900)
        d['solver'] = (p.stdout.strip().splitlines() or ['-'])[-1][:600] if p.returncode == 0 else '-'
    return a, d, ''


def classify(d):
    F = d['findings']
    cats = collections.Counter(f['cat'] for f in F)
    nonreg = {c: n for c, n in cats.items() if not c.startswith('reg-')}
    if any(c.startswith('reg-') for c in cats):
        nonreg.pop('operand-order', None)   # with colouring differences, the same registers in another order usually follow from them
    groups = collections.Counter()
    for c, n in nonreg.items():
        if c in GROUP:
            groups[GROUP[c]] += n
    unexplained = sum(n for c, n in nonreg.items() if c not in GROUP)
    if groups and sum(groups.values()) >= unexplained:
        top = max(groups.values())
        g = next(x for x in PREC if groups.get(x) == top)
    elif nonreg:
        g = '-'
    elif cats:
        g = 'F'
    else:
        g = 'match'
    easy = '-'
    if F and len(F) <= 3 and nonreg and not set(cats) & UNEXPLAINED:
        easy = 'easy'
    elif F and not nonreg and len(F) <= 3:
        easy = 'swap'
    seen, parts = set(), []
    for f in F:
        if f['cat'] in seen:
            continue
        seen.add(f['cat'])
        head = re.sub(r'\s+', ' ', f['head'].strip())
        text = re.sub(r'\s+', ' ', f['text'].strip())
        parts.append('%s [%s] %s' % (head, f['cat'], text))
    diag = ' || '.join(parts)
    if not d['native_is_exe']:
        diag = '(native != exe even with the residue replayed: approximate) ' + diag
    return g, easy, ','.join('%s:%d' % kv for kv in sorted(cats.items())), diag[:1500]


def main():
    args = sys.argv[1:]
    j = 8
    if '-j' in args:
        i = args.index('-j'); j = int(args[i + 1]); del args[i:i + 2]
    only = None
    if '--only' in args:
        i = args.index('--only'); only = {int(x, 16) for x in args[i + 1].split(',')}; del args[i:i + 2]
    deferred, notes = '--deferred' in args, '--notes' in args
    if set(args) - {'--deferred', '--notes'}:
        sys.exit(__doc__)
    R_ = [(a, s) for a, s in rows(deferred or bool(only)) if only is None or a in only]
    os.makedirs(OUT, exist_ok=True)
    res = {}
    with cf.ThreadPoolExecutor(j) as ex:
        for a, d, err in ex.map(lambda r: run(*r), R_):
            res[a] = (d, err)
            print('0x%x %s' % (a, err or 'ok'), file=sys.stderr, flush=True)
    old = {}
    if os.path.exists('config/parked_diag.tsv'):
        for l in open('config/parked_diag.tsv'):
            c = l.rstrip('\n').split('\t')
            if c[0].startswith('0x'):
                old[int(c[0], 16)] = c
    rowsout = dict(old) if only is not None else {}   # a full run drops rows that are no longer parked
    for a, (d, err) in res.items():
        if d is None:
            rowsout[a] = ['0x%x' % a, '-', '-', 'error', 'explain.py failed: ' + err[:300], '-']
        else:
            g, easy, cats, diag = classify(d)
            rowsout[a] = ['0x%x' % a, g, easy, cats or '-', diag or 'no differences', d.get('solver', '-').replace('\t', ' ')]
    with open('config/parked_diag.tsv', 'w') as f:
        f.write('# generated by scripts/explain_all.py (%s): addr, group, easy, finding categories, diagnosis, colouring solver\n' %
                datetime.date.today().isoformat())
        for a in sorted(rowsout):
            f.write('\t'.join(rowsout[a]) + '\n')
    if notes:
        today = datetime.date.today().isoformat()
        L = open('docs/QUEUE.md').read().split('\n')
        for i, l in enumerate(L):
            c = l.split('|')
            if len(c) > 10 and c[1].strip().isdigit():
                a = int(c[2], 16)
                if a in res and res[a][0] is not None:
                    r = rowsout[a]
                    first = r[4].split(' || ')[0]
                    first = re.sub(r'^[*+-]\s+\w+\s+', '', first)[:220]
                    tag = '[explain %s: group %s%s; %s; %s]' % (today, r[1], ', EASY' if r[2] == 'easy' else
                                                              ', one swap' if r[2] == 'swap' else '', r[3], first)
                    note = re.sub(r'^\[explain [^\]]*\]\s*', '', c[9].strip())
                    c[9] = ' %s %s ' % (tag.replace('|', '/'), note)
                    L[i] = '|'.join(c)
        open('docs/QUEUE.md', 'w').write('\n'.join(L))
    cnt = collections.Counter(rowsout[a][1] for a in res)
    print('%d rows: groups %s; easy %d, one swap %d, errors %d' % (
        len(res), dict(sorted(cnt.items())), sum(1 for a in res if rowsout[a][2] == 'easy'),
        sum(1 for a in res if rowsout[a][2] == 'swap'), sum(1 for a in res if res[a][0] is None)))


if __name__ == '__main__':
    main()
