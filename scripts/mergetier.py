"""Merge tier (CPU only, no Claude): merge matched C units into one source file where the layout evidence says they were one file.
Run by batch.sh pre-flight (after permport; MERGE_TIER=0 skips it), or by hand with no batch running:
  python3 -I scripts/mergetier.py [--dry-run] [--retry] [--only START END]
--only START END: only that filesplit candidate (a recorded failure is tried again; refused, exit 2, if it is not eligible), for
hand-run consolidation waves in a chosen order (docs/CONSOLIDATION.md).
1. scripts/filesplit.py lists candidate files from layout evidence only (shared constants/strings, inverted data order; docs/FILE-SPLITS.md).
   A candidate is tried when every function in it is a matched C unit, it spans more than one unit, filesplit lists no conflict for it,
   and config/merge_attempts.tsv has no row for the same range and units (--retry tries recorded failures again). At most MERGE_MAX
   (default 2) per run: each filemerge is a make split + make verify per declaration combination it tries.
2. Each is merged by scripts/filemerge.py START END (make split + make verify; a DIFFERENT image is restored by filemerge itself).
   MATCH -> commit "merge: ..."; otherwise the reason is recorded in config/merge_attempts.tsv.
3. Name-prefix runs (3+ adjacent single units whose names share a prefix, e.g. actor_) are NOT merged: a shared name is no layout
   evidence. They are listed in docs/MERGE-REVIEW.md (regenerated) with any filesplit evidence that touches them, for a human to look at.
   Decisions made by hand are kept in config/merge_review.tsv (human-only); a run with the same range shows its decision and reason,
   so it is not asked again.
Bookkeeping changes (attempts, review list) are committed as "merge tier: ...". Exit 0 normally (failed merges included), 3 if the tree is
not clean afterwards or make verify does not MATCH, 2 on bad arguments or a dirty tree at the start.
MERGE_TOOL (test only) replaces scripts/filemerge.py; MERGE_CANDIDATES=<tsv> (test only) replaces the filesplit run."""
import csv, datetime, os, re, subprocess, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
PY = sys.executable
ATT, REV = 'config/merge_attempts.tsv', 'docs/MERGE-REVIEW.md'
args = sys.argv[1:]
ONLY = None
if '--only' in args:
    k = args.index('--only')
    try: ONLY = (int(args[k + 1], 16), int(args[k + 2], 16)); del args[k:k + 3]
    except (IndexError, ValueError): print(__doc__); sys.exit(2)
if any(a not in ('--dry-run', '--retry') for a in args): print(__doc__); sys.exit(2)
DRY, RETRY = '--dry-run' in args, '--retry' in args or ONLY is not None
def sh(cmd, **kw): return subprocess.run(cmd, capture_output=True, text=True, **kw)
def dirty(): return sh(['git', 'status', '--porcelain', '--untracked-files=no']).stdout.strip()
if os.path.exists('build/batch.lock') and 'BATCH_RUNNING' not in os.environ:
    try: os.kill(int(open('build/batch.lock').read().split()[0]), 0); sys.exit('a batch is running (build/batch.lock), refusing')
    except (OSError, ValueError, IndexError): pass
if dirty() and not DRY: print('mergetier: working tree not clean, refusing'); sys.exit(2)
env = dict(os.environ, BATCH_RUNNING='1')

# ---- candidates (filesplit) ----
cand = os.environ.get('MERGE_CANDIDATES')
if not cand:
    if not os.path.exists('build/dataref.tsv'):
        r = sh([PY, '-I', 'scripts/dataref.py'], env=env)
        if r.returncode: print('mergetier: dataref.py failed: ' + (r.stdout + r.stderr).strip()[-200:]); sys.exit(3)
    cand = 'build/merge/candidates.tsv'; os.makedirs('build/merge', exist_ok=True)
    r = sh([PY, '-I', 'scripts/filesplit.py', '--tsv', cand], env=env)
    if r.returncode or not os.path.exists(cand): print('mergetier: filesplit.py failed: ' + (r.stdout + r.stderr).strip()[-200:]); sys.exit(3)
C = list(csv.DictReader(open(cand), delimiter='\t'))

def att_read():
    if not os.path.exists(ATT): return []
    return [l.rstrip('\n').split('\t') for l in open(ATT) if l.strip() and not l.startswith('#')]
def att_write(rows):
    with open(ATT, 'w') as f:
        f.write('# merge tier attempts (scripts/mergetier.py): start end units date result detail; a row is not retried while range and units are unchanged\n')
        for x in rows: f.write('\t'.join(x) + '\n')
A = att_read(); done = {(x[0], x[1], x[2]) for x in A}

todo, skipped = [], 0
if ONLY:
    sel = [c for c in C if (int(c['start'], 16), int(c['end'], 16)) == ONLY]
    why = ('not a filesplit candidate' if not sel else 'not all matched C' if sel[0]['all_matched_c'] != 'True' else
           'a single unit' if len(sel[0]['units'].split()) < 2 else 'filesplit conflict: ' + sel[0]['conflict'] if sel[0]['conflict'] else '')
    if why: print('mergetier: --only 0x%X-0x%X: %s' % (ONLY[0], ONLY[1], why)); sys.exit(2)
    C_all, C = C, sel
for c in C:
    units = c['units'].split()
    if c['all_matched_c'] != 'True' or len(units) < 2 or c['conflict']: continue
    key = (c['start'], c['end'], ' '.join(units))
    if key in done and not RETRY: skipped += 1; continue
    todo.append((c, units, key))
MAX = int(os.environ.get('MERGE_MAX', '2'))   # filemerge is a split + verify per declaration combination (up to 16): a few minutes each
print('%d candidates from filesplit, %d eligible to try (%d already tried)%s' % (len(C), len(todo), skipped, '; trying %d this run (MERGE_MAX)' % MAX if len(todo) > MAX else ''))
todo = todo[:MAX] if not ONLY else todo

# ---- merges ----
merged = 0
for c, units, key in todo:
    kinds = sorted(set(re.findall(r'\b(shared|inverted)/(strong|weak)', c['evidence'])))
    ev = ', '.join('%s %s' % k for k in kinds) or 'evidence'
    if DRY: print('would try %s-%s (%d units: %s; %s)' % (c['start'], c['end'], len(units), ' '.join(units), ev)); continue
    tool = os.environ.get('MERGE_TOOL', 'scripts/filemerge.py')
    r = sh([PY, '-I', tool, c['start'], c['end']] if tool.endswith('.py') else [tool, c['start'], c['end']], env=env)
    out = (r.stdout + r.stderr).strip().split('\n'); line = next((l for l in out if l.startswith(('MATCH', 'DIFFERENT', 'refused'))), out[-1] if out else '')
    res = 'match' if r.returncode == 0 else 'different' if r.returncode == 1 else 'refused'
    bl = next((l for l in out if l.startswith('BOUNDARY:')), None)   # string pool shared with code outside: a boundary question for review
    if bl and r.returncode == 2: res, line = 'boundary', bl
    if res == 'match':
        v = sh(['make', '-s', 'verify'], env=env)
        if 'MATCH' not in v.stdout:
            print('mergetier: %s-%s reported MATCH but make verify does not; restoring' % (c['start'], c['end']))
            sh(['git', 'restore', '--source=HEAD', '--staged', '--worktree', '--', 'src', 'config/cfiles.tsv', 'config/splat.yaml', 'docs/QUEUE.md', 'config/dstrip_units.txt', 'port/include/port_protos.h', 'config/passthrough_known.tsv']); sh(['git', 'clean', '-fq', '--', 'src'])
            sh(['make', '-s', 'split'], env=env); res = 'different'; line = 'MATCH from filemerge, make verify DIFFERENT afterwards (restored)'
        elif os.environ.get('MERGE_PORT', '1') != '0' and os.path.exists('port/Makefile'):   # the port must still build (a guard or
            pb = sh(['make', '-s', '-C', 'port', '-j%d' % (os.cpu_count() or 4)], env=env)   # a declaration the merged file loses)
            if pb.returncode != 0:
                err = next((l for l in (pb.stdout + pb.stderr).split('\n') if 'error' in l), 'port build failed')
                print('mergetier: %s-%s matches but the port does not build; restoring' % (c['start'], c['end']))
                sh(['git', 'restore', '--source=HEAD', '--staged', '--worktree', '--', 'src', 'config/cfiles.tsv', 'config/splat.yaml', 'docs/QUEUE.md', 'config/dstrip_units.txt', 'port/include/port_protos.h', 'config/passthrough_known.tsv']); sh(['git', 'clean', '-fdq', '--', 'src'])
                sh(['make', '-s', 'split'], env=env); res = 'different'; line = 'MATCH, port build fails (restored): ' + err.split('/src/')[-1]
    detail = re.sub(r'\s+', ' ', line)[:300]
    A = [x for x in A if (x[0], x[1], x[2]) != key] + [[key[0], key[1], key[2], datetime.date.today().isoformat(), res, detail]]
    att_write(A)
    print('%s-%s (%d units): %s: %s' % (c['start'], c['end'], len(units), res, detail[:160]))
    if res == 'match':
        sh(['git', 'add', '--', 'src', 'config/cfiles.tsv', 'config/splat.yaml', 'docs/QUEUE.md', 'config/dstrip_units.txt', 'port/include/port_protos.h', 'config/passthrough_known.tsv', ATT])
        sh(['git', 'commit', '-q', '-m', 'merge: %s-%s, %d units -> one file (filesplit %s)\n\n%s\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>' % (
            c['start'], c['end'], len(units), ev, detail)])
        merged += 1
    elif dirty() and [l for l in dirty().split('\n') if not l.endswith(ATT)]:
        print('mergetier: tree not clean after a failed merge of %s-%s (filemerge did not restore):' % (c['start'], c['end'])); print(dirty()); sys.exit(3)

# ---- review list: name-prefix runs (not merged) ----
N = {}
for l in open('config/symbol_addrs.txt'):
    m = re.match(r'(\w+) = 0x([0-9A-Fa-f]+); // type:func', l)
    if m: N[int(m.group(2), 16)] = m.group(1)
U = sorted((int(f[1], 16), int(f[2], 16), f[0]) for f in (l.rstrip('\n').split('\t') for l in open('config/cfiles.tsv'))
           if len(f) >= 3 and f[1].startswith('0x'))
def pre(a): n = N.get(a, 'FUN_'); return None if n.startswith('FUN_') or '_' not in n else n.split('_')[0]
runs, cur = [], []
for u in U:
    p = pre(u[0])
    if cur and u[0] == cur[-1][1] and p and p == pre(cur[-1][0]): cur.append(u)
    else:
        if len(cur) >= 3: runs.append(cur)
        cur = [u] if p else []
if len(cur) >= 3: runs.append(cur)
CR = [(int(c['start'], 16), int(c['end'], 16), c) for c in (C_all if ONLY else C)]
RV = {}
if os.path.exists('config/merge_review.tsv'):
    for l in open('config/merge_review.tsv'):
        f = l.rstrip('\n').split('\t')
        if len(f) >= 5 and not l.startswith('#'): RV[(int(f[0], 16), int(f[1], 16))] = '%s (%s): %s' % (f[2], f[3], f[4])
lines = ['# Merge review list (generated by scripts/mergetier.py; do not edit)', '',
         'Runs of 3 or more adjacent C units whose function names share a prefix. A shared name is not layout evidence, so the merge tier',
         'does not merge these. Columns: range, units, prefix, filesplit candidates overlapping the run (their own range and status; `-` none).',
         'Look for string/constant sharing or data order the tool missed before merging one by hand (scripts/filemerge.py START END).',
         'Reviewed: the decision recorded in config/merge_review.tsv for this exact range (`-` not reviewed yet).', '',
         '| Range | Units | Prefix | First .. last | filesplit overlap | Reviewed |', '|---|---|---|---|---|---|']
for r in runs:
    lo, hi = r[0][0], r[-1][1]
    ov = ['%s-%s %s' % (c['start'], c['end'], 'conflict' if c['conflict'] else 'all matched' if c['all_matched_c'] == 'True' else 'not all matched')
          for s, e, c in CR if s < hi and e > lo]
    lines.append('| 0x%X-0x%X | %d | %s | %s .. %s | %s | %s |' % (lo, hi, len(r), pre(lo), N.get(r[0][0], r[0][2]), N.get(r[-1][0], r[-1][2]),
                                                       '; '.join(ov) or '-', RV.get((lo, hi), '-').replace('|', '/')))
nrv = sum(1 for r in runs if (r[0][0], r[-1][1]) in RV)
lines.append(''); lines.append('%d runs, %d units; %d reviewed (config/merge_review.tsv).' % (len(runs), sum(len(r) for r in runs), nrv))
# boundary questions (2026-12-30): layout candidates whose string pool is interleaved with data used by code outside the range
BQ = [x for x in att_read() if len(x) >= 6 and x[4] == 'boundary']
lines += ['', '## Boundary questions', '',
          'Layout candidates not merged because their string pool is interleaved with data that code outside the range uses',
          '(scripts/filemerge.py `BOUNDARY:`): the file may extend into that code, or the candidate boundary is wrong. Look before merging.', '',
          '| Range | Units | Finding | Reviewed |', '|---|---|---|---|']
for x in BQ:
    lines.append('| %s-%s | %d | %s | %s |' % (x[0], x[1], len(x[2].split()), x[5].replace('BOUNDARY: ', '').replace('|', '/'),
                                             RV.get((int(x[0], 16), int(x[1], 16)), '-').replace('|', '/')))
if not BQ: lines.append('(none)')
if not DRY:
    old = open(REV).read() if os.path.exists(REV) else ''
    if old != '\n'.join(lines) + '\n': open(REV, 'w').write('\n'.join(lines) + '\n')
    sh(['git', 'add', '--'] + [p for p in (ATT, REV) if os.path.exists(p)])   # REV may be new (untracked): stage it explicitly
    if sh(['git', 'diff', '--cached', '--quiet']).returncode:
        sh(['git', 'commit', '-q', '-m', 'merge tier: attempts and review list\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>'])
    if dirty(): print('mergetier: tree not clean at the end:'); print(dirty()); sys.exit(3)
    v = sh(['make', '-s', 'verify'], env=env)
    if 'MATCH' not in v.stdout: print('mergetier: make verify does not MATCH at the end'); sys.exit(3)
print('merge tier: %d merged, %d %s, review list %d runs (%s)' % (merged, len(todo), 'listed' if DRY else 'tried', len(runs), REV))
