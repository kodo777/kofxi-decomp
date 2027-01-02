#!/usr/bin/env python3
"""Permuter cleanup tier (docs/TOOLS.md 'Permclean tier'): one function of docs/PERM-CLEANUP.md per item rewritten as plain C,
byte-identical. batch.sh --tier permclean runs one agent per item and then `gate`.

  python3 -I scripts/permcleantier.py peek          the next function (hex address): the worst-scoring row of scripts/permclean.py
                                                    with artifacts, not done, in a matched unit (no nonmatching/ attempt, no port
                                                    row), not tried before (config/permclean_attempts.tsv); or `none`
  python3 -I scripts/permcleantier.py context ADDR  build/permclean/ADDR.md (the agent's input), prints its path
  python3 -I scripts/permcleantier.py gate ADDR PRE (batch.sh only, KOFXI_TIER_APPLY=1) the agent's edits since commit PRE: only
                                                    src/UNIT.c, and in it only the function and the comment above it; the function
                                                    carries its `/* permclean: ... */` comment; then fn.py check MATCH, make verify
                                                    MATCH, passthrough census --check, the port build and native-fight
                                                    (TIER_NATIVE=0 skips it). Pass -> docs/PERM-CLEANUP.md regenerated, commit
                                                    `permclean: UNIT NAME (ADDR)`; otherwise the unit restored. Each try is a row of
                                                    config/permclean_attempts.tsv. Exit 0 committed / no change, 1 failed and
                                                    restored, 3 could not restore
  python3 -I scripts/permcleantier.py status        attempts per result
"""
import collections, datetime, os, re, subprocess, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
sys.path.insert(0, os.path.join(R, 'scripts'))
import permclean as P
ATT = 'config/permclean_attempts.tsv'


def sh(a, **k): return subprocess.run(a, capture_output=True, text=True, **k)


def attempts():
    if not os.path.exists(ATT): return []
    return [l.rstrip('\n').split('\t') for l in open(ATT) if l.strip() and not l.startswith('#')]


def record(a, name, result, note):
    new = not os.path.exists(ATT)
    with open(ATT, 'a') as o:
        if new: o.write('# permclean tier tries (scripts/permcleantier.py): addr, name, date, result, note\n')
        o.write('0x%X\t%s\t%s\t%s\t%s\n' % (a, name, datetime.date.today().isoformat(), result, ' '.join(note.split())[:150]))


def rows():
    import structtier
    last = {}
    for r in attempts(): last[int(r[0], 16)] = r[3]
    ok = set(structtier.matched_units()); tried = {a for a, st in last.items() if st != 'requeued'}   # `requeue ADDR`: tried again
    rs, _ = P.scan()
    return [r for r in rs if not r[0] and r[6] and r[4] in ok and r[2] not in tried]


def score_of(src, name, a):
    """permclean.py's artifact score of NAME's body in the text SRC (the same kinds and weights as permclean.scan()), or None"""
    bb = P.body(src, name)
    if bb is None: return None
    bl = P.blank(src[bb[0]:bb[1]])
    bl = re.sub(r'\bfor\s*\([^()]*(?:\([^()]*\)[^()]*)*\)', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), bl)
    sc = sum(sc * max(1, len(list(rx.finditer(bl)))) for _, sc, rx in P.KINDS if rx.search(bl))
    return sc + (3 if a in P.NOTES else 0)


def find(a):
    rs, _ = P.scan()
    return next((r for r in rs if r[2] == a), None)


PROMPT = '''# Permuter cleanup {addr} {name} (src/{unit}.c)

Rewrite {name} as plain C that compiles byte-identically. The permuter left the artifacts listed below.

**Files you may edit:** only src/{unit}.c, and only {name} and its comment. This is a matched file: never touch nonmatching/
attempts or port rows.

**Rules**
1. Remove each artifact one at a time, then run `python3 -I scripts/fn.py check {unit}`. It must print MATCH. Undo a removal
   that breaks the match. Artifacts: alias variables (`new_var`), no-op arithmetic, assignments inside expressions,
   `if (0)`/`if (1)`, `do {{}} while (0)`, gotos that are not real control flow, `register`, empty statements.
2. Plain means: one variable per meaning, named by use; loops as for/while; conditions written as the logic reads. Don't
   change what the function does, its signature, or anything outside it.
3. An artifact the compiler needs stays, with a comment saying what it forces (e.g. `/* the second copy keeps b in s1 */`).
4. Finish with the comment directly above the definition line (below any `#pragma` lines; leave the pragmas as they are):
   `/* permclean: <what was removed>; kept: <what stayed and why>, or "nothing" */`
   permclean.py lists a function with this comment as done.
5. Run `make verify` at the end (must be MATCH). Edit no other file; notes go in `build/scratch/permclean-{addr}.md`. Don't commit.

After you stop, batch.sh runs the gate (fn.py check, make verify, census, port build, native-fight). It regenerates
docs/PERM-CLEANUP.md and commits `permclean: {unit} {name} ({addr})`, or restores the file.
'''


def context(a):
    r = find(a)
    if r is None: sys.exit('permcleantier: 0x%X is not in the permclean worklist' % a)
    _, s, _, name, unit, how, found, _ = r
    src = open('src/%s.c' % unit).read(); b0, b1 = P.body(src, name); lines = src.split('\n')
    out = [PROMPT.format(addr='0x%X' % a, name=name, unit=unit), '## Artifacts (scripts/permclean.py)', '']
    for kind, _, hits in found:
        out.append('- %s:' % kind)
        out += ['    line %d: `%s`' % (h, lines[h - 1].strip()[:140]) for h in hits[:12]]
    out += ['', '## The function now (src/%s.c, matched by %s)' % (unit, how), '', '```c', src[b0:b1], '```', '']
    done = [x for x in P.scan()[0] if x[0]][:3]
    if done:
        out += ['## Examples: functions already cleaned (their permclean comments)', '']
        for x in done: out.append('- 0x%X %s (src/%s.c): %s' % (x[2], x[3], x[4], ' '.join(x[7].split())[:300]))
    os.makedirs('build/permclean', exist_ok=True)
    p = 'build/permclean/0x%X.md' % a; open(p, 'w').write('\n'.join(out) + '\n'); print(p)


HEADER = re.compile(r'(?:/\*(?:[^*]|\*(?!/))*\*/|#pragma[^\n]*|\s)+$')
def outside(src, name):
    """the source with the function and its header cut out (what the agent may not change). The header is the run of comments,
    blank lines and #pragma lines directly above the definition: its comments are the agent's, its pragma lines must stay as they
    are (kept in the result). Before 2026-12-31 only comments directly above the definition counted, so a `/* permclean: */`
    comment put above a `#pragma push` block was "changed outside" (0x20E990, 0x161680)"""
    bb = P.body(src, name)
    if bb is None: return None
    s0 = src[:bb[0]]
    m = HEADER.search(s0)
    if not m: return s0 + '@@FUNCTION@@' + src[bb[1]:]
    prag = re.findall(r'#pragma[^\n]*', re.sub(r'/\*(?:[^*]|\*(?!/))*\*/', '', m.group(0)))
    return s0[:m.start()] + '@@HEADER@@' + '\n'.join(x.rstrip() for x in prag) + '@@FUNCTION@@' + src[bb[1]:]


def code_only(src):
    """the source without comments (string and char literals kept), whitespace collapsed: equal texts differ in comments only"""
    s = re.sub(r'("(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\')|/\*.*?\*/|//[^\n]*', lambda m: m.group(1) or ' ', src, flags=re.S)
    return ' '.join(s.split())


def gate(a, pre):
    if os.environ.get('KOFXI_TIER_APPLY') != '1': sys.exit('gate is run by batch.sh only (KOFXI_TIER_APPLY=1)')
    old = sh(['git', 'show', '%s:docs/PERM-CLEANUP.md' % pre]).stdout
    r = find(a)
    if r is None: sys.exit('permcleantier: 0x%X is not in the permclean worklist' % a)
    _, s0, _, name, unit, *_ = r
    p = 'src/%s.c' % unit
    files = sorted(set(sh(['git', 'diff', '--name-only', pre, '--']).stdout.split()) |
                   set(sh(['git', 'ls-files', '--others', '--exclude-standard', 'src', 'include', 'config', 'nonmatching']).stdout.split()))
    before = sh(['git', 'show', '%s:%s' % (pre, p)]).stdout; now = open(p).read()
    # the score before the agent's edits, from the unit at PRE (find() reads the edited file: before 2026-12-30 both sides of
    # "artifact score A -> B" were the edited text's, so every commit said 0 -> 0)
    sb = score_of(before, name, a)
    if sb is not None: s0 = -sb
    log = []; status = None
    if os.environ.get('TIER_FORCE_FAIL') == '1':                   # interrupted (timeout, usage limit): restore, not recorded as a try
        for f in files:
            if sh(['git', 'cat-file', '-e', '%s:%s' % (pre, f)]).returncode == 0: sh(['git', 'checkout', pre, '--', f])
            elif os.path.exists(f): os.remove(f)
        sh(['git', 'reset', '-q']); sh(['make', '-s', 'split'])
        ok = not sh(['git', 'status', '--porcelain', '--untracked-files=no']).stdout.strip()
        print('permcleantier 0x%X: interrupted, %s; not recorded as a try' % (a, 'edits restored' if files else 'no edit')); return 0 if ok else 3
    if [f for f in files if f != p]: status = 'failed'; log.append('edits outside src/%s.c: %s' % (unit, ' '.join(f for f in files if f != p)))
    elif not files: status = 'nochange'; log.append('no edit')
    elif outside(before, name) != outside(now, name): status = 'failed'; log.append('src/%s.c changed outside %s and its comment' % (unit, name))
    else:
        bb = P.body(now, name)
        if bb is None or not re.search(r'/\*\s*permclean:', now[max(0, bb[0] - 2000):bb[1]]):
            status = 'failed'; log.append('no /* permclean: ... */ comment at %s' % name)
    if status is None and sb is not None:
        # an unchanged score (user, 2027-01-01): accepted only if the edit is comments only (the permclean note saying why each remaining
        # artifact is needed; the function is then done); a code change that does not lower the score is refused (0x14E3F0 went
        # 10 -> 10 with real code changes on 12-31)
        sn = score_of(now, name, a)
        if sn is not None and sn >= sb and code_only(before) != code_only(now):
            status = 'failed'; log.append('code changed without lowering the artifact score (%d -> %d): with the score unchanged only a comments-only edit (the permclean note) is accepted' % (sb, sn))
    if status is None:
        env = dict(os.environ, BATCH_RUNNING='1')
        steps = [('fn.py check', [sys.executable, '-I', 'scripts/fn.py', 'check', unit], 'MATCH'),
                 ('make verify', ['make', '-s', 'verify'], 'MATCH'),
                 ('census', [sys.executable, '-I', 'scripts/passthrough_census.py', '--check'], None),
                 ('port build', ['make', '-s', '-C', 'port', '-j%d' % os.cpu_count()], None)]
        if os.environ.get('TIER_PORT', '1') == '0': steps = [x for x in steps if x[0] != 'port build']   # test-batch.sh only
        if os.environ.get('TIER_NATIVE', '1') != '0': steps.append(('native-fight', [os.environ.get('NATIVE_FIGHT', 'scripts/native_fight.sh')], None))   # NATIVE_FIGHT: test-batch.sh only
        for nm, cmd, ok in steps:
            x = sh(cmd, env=env); good = x.returncode == 0 and (ok is None or ok in x.stdout)
            if nm == 'native-fight' and x.returncode == 4:   # the probe build failed: a tooling error, not the item's (user, 2027-01-02)
                status = 'tooling'; log.append('native-fight: probe build failed (tooling error, not the item; build/nativediff-build.log)\n' + (x.stdout + x.stderr)[-1500:]); break
            log.append('%s: %s' % (nm, 'ok' if good else 'FAILED\n' + (x.stdout + x.stderr)[-1500:]))
            if not good: status = 'failed'; break
        else: status = 'done'
    if status in ('failed', 'tooling') and files:
        # the refused edit, kept for the morning review (build/, never committed): what the agent changed, before it is restored
        # (a tooling stop keeps it as .tooling.diff: not refused, the item is tried again)
        os.makedirs('build/permclean', exist_ok=True)
        open('build/permclean/0x%X.%s.diff' % (a, 'rejected' if status == 'failed' else 'tooling'), 'w').write(sh(['git', 'diff', pre, '--'] + [f for f in files if os.path.exists(f) or
             sh(['git', 'cat-file', '-e', '%s:%s' % (pre, f)]).returncode == 0]).stdout)
        for f in files:
            if sh(['git', 'cat-file', '-e', '%s:%s' % (pre, f)]).returncode == 0: sh(['git', 'checkout', pre, '--', f])
            elif os.path.exists(f): os.remove(f)
        sh(['git', 'reset', '-q']); sh(['make', '-s', 'split'])
        if sh(['git', 'status', '--porcelain', '--untracked-files=no']).stdout.strip():
            print('permcleantier 0x%X: could not restore %s' % (a, ' '.join(files))); return 3
    if status == 'tooling':   # nothing recorded or committed: the item stays todo; batch.sh stops on exit 4
        os.makedirs('build/permclean', exist_ok=True)
        open('build/permclean/0x%X.result.txt' % a, 'w').write('0x%X %s (src/%s.c): tooling\n%s\n' % (a, name, unit, '\n'.join(log)))
        print('permcleantier 0x%X %s: tooling (native-fight probe build failed; the item stays todo)' % (a, name)); return 4
    after = find(a); s1 = after[1] if after else s0
    note = log[-1].split('\n')[0] if log else ''
    record(a, name, status, note + ('; score %d -> %d' % (-s0, -s1) if status == 'done' else ''))
    os.makedirs('build/permclean', exist_ok=True)
    open('build/permclean/0x%X.result.txt' % a, 'w').write('0x%X %s (src/%s.c): %s\n%s\n' % (a, name, unit, status, '\n'.join(log)))
    add = [ATT]
    if status == 'done':
        sh([sys.executable, '-I', 'scripts/permclean.py']); add += [p, 'docs/PERM-CLEANUP.md']
    sh(['git', 'add', '--'] + add)
    msg = ('permclean: %s %s (0x%X)' % (unit, name, a) if status == 'done' else 'permclean: %s %s (0x%X) %s (%s)' % (unit, name, a, status, note[:80]))
    sh(['git', 'commit', '-q', '-m', msg + '\n\nscripts/permcleantier.py gate: %s; artifact score %d -> %d.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>'
        % (', '.join(l.split(':')[0] for l in log), -s0, -s1 if status == 'done' else -s0)])
    print('permcleantier 0x%X %s: %s (build/permclean/0x%X.result.txt)' % (a, name, status, a))
    return 0 if status in ('done', 'nochange') else 1


if __name__ == '__main__':
    a = sys.argv[1:]
    if a == ['peek']:
        rs = rows(); print('0x%X' % rs[0][2] if rs else 'none')
    elif len(a) == 2 and a[0] == 'context': context(int(a[1], 16))
    elif len(a) == 3 and a[0] == 'gate': sys.exit(gate(int(a[1], 16), a[2]))
    elif len(a) >= 2 and a[0] == 'requeue':   # requeue ADDR... [-- REASON]: a `requeued` row (the history stays); peek offers it again
        rs = a[1:a.index('--')] if '--' in a else a[1:]; why = ' '.join(a[a.index('--') + 1:]) if '--' in a else 'requeued by hand'
        names = {int(r[0], 16): r[1] for r in attempts()}
        for x in rs:
            v = int(x, 16)
            if v not in names: sys.exit('permcleantier: 0x%X has no try to requeue' % v)
            record(v, names[v], 'requeued', why); print('0x%X %s: requeued' % (v, names[v]))
    elif a == ['status']: print(dict(collections.Counter(r[3] for r in attempts())))
    else: print(__doc__, file=sys.stderr); sys.exit(2)
