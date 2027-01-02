#!/usr/bin/env python3
"""Struct tier (docs/TOOLS.md 'Struct tier'): raw-offset accesses in matched C (`*(int *)(o + 0x238)`) replaced with struct
fields, one source file per item, the code byte-identical. batch.sh --tier struct runs one agent per item and then `gate`.

  python3 -I scripts/structtier.py build            config/struct_items.tsv: one todo item per matched unit with raw-offset
                                                    accesses (every function of it matched, no nonmatching/ attempt, no
                                                    port_verified/port_pending row), fewest accesses first (3..80; bigger
                                                    units after); existing rows are kept
  python3 -I scripts/structtier.py peek             the next todo item id, or `none`
  python3 -I scripts/structtier.py context ID       build/structtier/ID.md (the agent's input), prints its path
  python3 -I scripts/structtier.py count UNIT       raw-offset accesses in src/UNIT.c
  python3 -I scripts/structtier.py gate ID PRE      (batch.sh only, KOFXI_TIER_APPLY=1) the agent's edits since commit PRE: only
                                                    src/UNIT.c, the item's candidate headers and appended config/struct_layout.tsv
                                                    rows; then layoutcheck model, make verify (MATCH; CodeWarrior layout check),
                                                    structguard, passthrough census --check (portstale too), the port build (gcc
                                                    layout check) and native-fight (TIER_NATIVE=0 skips it). Fewer raw accesses
                                                    than before -> commit `struct: UNIT N accesses -> fields`; otherwise every
                                                    touched file is restored to PRE. Exit 0 committed / no change, 1 failed and
                                                    restored, 3 could not restore (batch.sh stops)
  python3 -I scripts/structtier.py status           items per status
"""
import collections, glob, os, re, subprocess, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
sys.path.insert(0, os.path.join(R, 'scripts'))
ITEMS = 'config/struct_items.tsv'
LAYOUT = 'config/struct_layout.tsv'
COLS = ['id', 'unit', 'accesses', 'status', 'converted', 'note']
TYPE = r'(?:(?:unsigned|signed|const|volatile)\s+)*(?:struct\s+)?\w+(?:\s+\w+)?\s*\*+'
ACC = [re.compile(r'\*\s*\(\s*(' + TYPE + r')\s*\)\s*\(\s*(\w+)\s*\+\s*(0x[0-9a-fA-F]+|\d+)\s*\)'),                    # *(T *)(b + off)
       re.compile(r'\(\s*\(\s*(' + TYPE + r')\s*\)\s*\(\s*(\w+)\s*\+\s*(0x[0-9a-fA-F]+|\d+)\s*\)\s*\)\s*\[')]            # ((T *)(b + off))[i]


def sh(a, **k): return subprocess.run(a, capture_output=True, text=True, **k)


def blank(s):
    """comments and string literals blanked (same length), so a commented-out access is not counted"""
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:[^"\\\n]|\\.)*"', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), s, flags=re.S)


def accesses(path):
    """[(line, text, type, base, offset)] of the raw-offset accesses in a source file"""
    if not os.path.exists(path): return []
    s = blank(open(path).read()); raw = open(path).read().split('\n'); out = []
    for p in ACC:
        for m in p.finditer(s):
            ln = s.count('\n', 0, m.start()) + 1
            out.append((ln, raw[ln - 1].strip(), re.sub(r'\s+', ' ', m.group(1)), m.group(2), int(m.group(3), 0)))
    return sorted(out)


def items_read():
    if not os.path.exists(ITEMS): return []
    return [dict(zip(COLS, l.rstrip('\n').split('\t') + [''] * 6)) for l in open(ITEMS) if l.strip() and not l.startswith('#')]


def items_write(I):
    with open(ITEMS, 'w') as o:
        o.write('# struct tier items (scripts/structtier.py; docs/TOOLS.md \'Struct tier\'): ' + '\t'.join(COLS) + '\n')
        for i in I: o.write('\t'.join(i.get(c, '') for c in COLS) + '\n')


def port_units():
    u = set()
    for f in ('config/port_verified.tsv', 'config/port_pending.tsv'):
        if os.path.exists(f):
            for l in open(f):
                if l.strip() and not l.startswith('#'): u.add(l.split('\t')[0])
    return u


def matched_units():
    """units whose every function is matched C: no nonmatching/ attempt, no INCLUDE_ASM, no port row, all queue rows matched"""
    import naming
    Q = naming.queue(); ranges = []
    for l in open('config/cfiles.tsv'):
        r = l.rstrip('\n').split('\t')
        if len(r) >= 3 and r[1].startswith('0x'): ranges.append((r[0], int(r[1], 16), int(r[2], 16)))
    bad = port_units() | {os.path.basename(p)[:-2] for p in glob.glob('nonmatching/*.c')}
    out = []
    for u, lo, hi in ranges:
        p = 'src/%s.c' % u
        if u in bad or not os.path.exists(p) or 'INCLUDE_ASM' in open(p).read(): continue
        rows = [v for a, v in Q.items() if lo <= a < hi]
        if rows and all(v[2] == 'matched' for v in rows): out.append(u)
    return out


def build():
    I = items_read(); have = {i['unit'] for i in I}; k = max([int(i['id'][1:]) for i in I] + [0]); new = []
    for u in matched_units():
        n = len(accesses('src/%s.c' % u))
        if n >= 3 and u not in have: new.append((0 if n <= 80 else 1, n, u))
    for _, n, u in sorted(new):
        k += 1; I.append(dict(id='s%03d' % k, unit=u, accesses=str(n), status='todo', converted='', note=''))
    items_write(I)
    print('structtier: %d new items (%d kept)' % (len(new), len(I) - len(new)))


def members():
    import layoutcheck
    M = collections.defaultdict(list)
    for (t, n), (off, sz) in layoutcheck.model().items(): M[t].append((off, sz, n))
    return M


def sizes():
    """struct type -> size, from build/struct_members.tsv's last member (the end of the furthest member)"""
    return {t: max(o + s for o, s, _ in ms) for t, ms in members().items()}


def candidates(acc):
    """include/*.h structs whose size covers the unit's largest offset, with their headers"""
    import layoutcheck
    top = max(a[4] for a in acc); out = []
    for t, sz in sorted(sizes().items(), key=lambda x: x[1]):
        if sz > top: out.append((t, sz, layoutcheck.header_of(t)))
    return out


def others(unit, acc):
    """every raw access elsewhere in src/ with the same offset and access type (the other users of a field)"""
    want = {(a[2], a[4]) for a in acc}; out = collections.defaultdict(list)
    for p in sorted(glob.glob('src/*.c')):
        u = os.path.basename(p)[:-2]
        if u == unit: continue
        for ln, txt, ty, base, off in accesses(p):
            if (ty, off) in want: out[(ty, off)].append('%s:%d %s' % (u, ln, txt[:90]))
    return out


PROMPT = '''# Struct item {id}: src/{unit}.c ({n} raw-offset accesses)

Replace the raw-offset accesses in src/{unit}.c with struct fields, keeping the compiled code byte-identical.

**Files you may edit**
- src/{unit}.c
- the headers listed under "Candidate structs": {headers}
- config/struct_layout.tsv (append only)

Any other tracked edit voids the item. This is a matched file: never touch nonmatching/ attempts or port rows.

**Rules**
1. For each access listed below, find the base pointer's type from its source: a task's work (`task->work`), an Actor
   (include/actor.h), a global, or a parameter whose callers pass a known type. If the type is not certain, leave the access
   alone and list it under "unresolved" in your notes. Never guess a type from one access.
2. Use an existing field if its offset and access type (width, signedness, float/int) agree. Add a field only if every
   access to that offset in the whole tree agrees with it. The "Other users" list below shows them; check any it misses with
   `grep`. Name new fields by use (`hitStopFrames`, not `field_208`). Use an `unk_<off>` name only when nothing shows the use,
   with a comment saying what is known. No union unless the accesses to one offset genuinely disagree in type.
3. Never move or resize an existing field, never change a struct's size, and never reorder members. If a needed change
   would, stop and describe it in your notes instead.
4. A new struct needs at least 2 users (functions in different units). Otherwise keep the raw access.
5. For every field you add or first use, append its layout row to config/struct_layout.tsv:
   `struct<TAB>field<TAB>offset<TAB>size` (hex), or run `python3 -I scripts/layoutcheck.py add TYPE FIELD`, which takes
   them from the header. These rows are checked by both compilers (CodeWarrior before the link, gcc in the port build) and
   against structguard's model of include/*.h (`python3 -I scripts/layoutcheck.py model`): a misplaced field fails at build
   time in every configuration, not only on a fight path.
6. After each change run `python3 -I scripts/fn.py check {unit}` (must print MATCH). If a field breaks the match, try the
   access through the same type the original used (e.g. an int read of a short field means the field is wrong, not the
   cast). If it still differs, keep the cast with `/* raw: <why the field does not match> */`.
7. A header change affects every unit that includes it. Run `make verify` once at the end (must be MATCH). If it isn't,
   undo the header change that caused it.
8. Notes: write `build/scratch/struct-{id}.md` with the accesses converted, those kept raw (with why), unresolved base
   types, and any layout change you would propose but did not make.
9. Don't commit and don't edit any other file.

After you stop, batch.sh runs the full gate: make verify, layout check (both compilers), structguard, census, port build,
native-fight. It commits `struct: {unit} <n> accesses -> fields`, or restores everything.
'''


def context(iid):
    I = {i['id']: i for i in items_read()}
    if iid not in I: sys.exit('structtier: no item %s' % iid)
    u = I[iid]['unit']; acc = accesses('src/%s.c' % u)
    if not acc: sys.exit('structtier: src/%s.c has no raw-offset access left' % u)
    cand = candidates(acc); M = members(); oth = others(u, acc)
    hs = sorted({h for _, _, h in cand if h})
    out = [PROMPT.format(id=iid, unit=u, n=len(acc), headers=', '.join('include/' + h for h in hs) or '(none)'), '## Accesses', '']
    for ln, txt, ty, base, off in acc: out.append('- line %d: `%s`  (%s at %s + 0x%X)' % (ln, txt[:120], ty, base, off))
    out += ['', '## Candidate structs (include/*.h, size above the largest offset 0x%X; members at the offsets used)' % max(a[4] for a in acc), '']
    offs = {a[4] for a in acc}
    for t, sz, h in cand:
        hit = sorted((o, s, n) for o, s, n in M[t] if any(o <= x < o + s for x in offs))
        out.append('- %s (include/%s, 0x%X bytes): %s' % (t, h, sz, ', '.join('%s @0x%X/%d' % (n, o, s) for o, s, n in hit[:12]) or 'no member at these offsets'))
    rows = open(LAYOUT).read().split('\n') if os.path.exists(LAYOUT) else []
    out += ['', '## Current layout rows (config/struct_layout.tsv)', ''] + ['    ' + r for r in rows if r and not r.startswith('#')][:60]
    out += ['', '## Other users (same access type and offset elsewhere in src/)', '']
    for (ty, off), us in sorted(oth.items(), key=lambda x: x[0][1]):
        out.append('- %s at +0x%X: %d other accesses' % (ty, off, len(us)))
        out += ['    ' + x for x in us[:10]] + (['    ...'] if len(us) > 10 else [])
    out += ['', '## The source (src/%s.c)' % u, '', '```c', open('src/%s.c' % u).read(), '```']
    os.makedirs('build/structtier', exist_ok=True)
    p = 'build/structtier/%s.md' % iid; open(p, 'w').write('\n'.join(out) + '\n'); print(p)


def changed(pre):
    d = sh(['git', 'diff', '--name-only', pre, '--']).stdout.split()
    u = sh(['git', 'ls-files', '--others', '--exclude-standard', 'src', 'include', 'config']).stdout.split()
    return sorted(set(d) | set(u)), u


def restore(pre, files, untracked):
    for f in files:
        if f in untracked: os.remove(f)
        else: sh(['git', 'checkout', pre, '--', f])
    sh(['git', 'reset', '-q'])
    return not sh(['git', 'status', '--porcelain', '--untracked-files=no']).stdout.strip()


def step(name, cmd, env=None, ok=None):
    r = sh(cmd, env=env)
    good = r.returncode == 0 and (ok is None or ok in r.stdout)
    if name == 'native-fight' and r.returncode == 4:   # the probe build failed: a tooling error, not the item's (user, 2027-01-02)
        return None, 'native-fight: probe build failed (tooling error, not the item; build/nativediff-build.log)\n' + (r.stdout + r.stderr)[-1500:]
    return good, '%s: %s' % (name, 'ok' if good else 'FAILED\n' + (r.stdout + r.stderr)[-1500:])


def gate(iid, pre):
    if os.environ.get('KOFXI_TIER_APPLY') != '1': sys.exit('gate is run by batch.sh only (KOFXI_TIER_APPLY=1)')
    I = items_read(); it = next((i for i in I if i['id'] == iid), None)
    if not it: sys.exit('structtier: no item %s' % iid)
    u = it['unit']; acc_pre = accesses_at(pre, u); before = len(acc_pre)
    files, untracked = changed(pre)
    allowed_h = {'include/' + h for _, _, h in candidates(acc_pre)} if acc_pre else set()
    log = []; status = None
    if os.environ.get('TIER_FORCE_FAIL') == '1':                   # interrupted (timeout, usage limit): restore, the item stays todo
        ok = restore(pre, files, untracked) if files else True; sh(['make', '-s', 'split'])
        print('structtier %s: interrupted, %s; the item stays todo' % (iid, 'edits restored' if files else 'no edit')); return 0 if ok else 3
    bad = [f for f in files if f not in ('src/%s.c' % u, LAYOUT) and f not in allowed_h]
    if bad: status = 'failed'; log.append('edits outside the item: %s' % ' '.join(bad))
    if status is None and LAYOUT in files:
        old = sh(['git', 'show', '%s:%s' % (pre, LAYOUT)]).stdout if sh(['git', 'cat-file', '-e', '%s:%s' % (pre, LAYOUT)]).returncode == 0 else ''
        if not open(LAYOUT).read().startswith(old): status = 'failed'; log.append('config/struct_layout.tsv: rows edited, not only appended')
    after = len(accesses('src/%s.c' % u))
    if status is None and not files: status = 'nochange'; log.append('no edit')
    if status is None and after >= before: status = 'nochange'; log.append('raw accesses %d -> %d: nothing converted' % (before, after))
    if status is None:
        env = dict(os.environ, BATCH_RUNNING='1')
        steps = [('layout rows', [sys.executable, '-I', 'scripts/layoutcheck.py', 'model'], None),
                 ('make verify', ['make', '-s', 'verify'], 'MATCH'),
                 ('structguard', [sys.executable, '-I', 'scripts/structguard.py', '--quiet'], None),
                 ('census', [sys.executable, '-I', 'scripts/passthrough_census.py', '--check'], None),
                 ('port build', ['make', '-s', '-C', 'port', '-j%d' % os.cpu_count()], None)]
        if os.environ.get('TIER_PORT', '1') == '0': steps = [x for x in steps if x[0] != 'port build']   # test-batch.sh only
        if os.environ.get('TIER_NATIVE', '1') != '0': steps.append(('native-fight', [os.environ.get('NATIVE_FIGHT', 'scripts/native_fight.sh')], None))   # NATIVE_FIGHT: test-batch.sh only
        for name, cmd, ok in steps:
            g, msg = step(name, cmd, env, ok); log.append(msg)
            if g is None: status = 'tooling'; break
            if not g: status = 'failed'; break
        else: status = 'done'
    if status == 'tooling':   # nothing recorded or committed: the item stays todo (its edit kept as .tooling.diff); batch.sh stops on exit 4
        os.makedirs('build/structtier', exist_ok=True)
        open('build/structtier/%s.tooling.diff' % iid, 'w').write(sh(['git', 'diff', pre, '--'] + [f for f in files if f not in untracked]).stdout)
        if files and not restore(pre, files, untracked):
            print('structtier %s: could not restore %s' % (iid, ' '.join(files))); return 3
        sh(['make', '-s', 'split'])
        open('build/structtier/%s.result.txt' % iid, 'w').write('item %s src/%s.c: tooling\n%s\n' % (iid, u, '\n'.join(log)))
        print('structtier %s src/%s.c: tooling (native-fight probe build failed; the item stays todo)' % (iid, u)); return 4
    it['converted'] = str(before - after) if status == 'done' else '0'
    it['status'] = status; it['note'] = log[-1].split('\n')[0][:120] if log else ''
    if status != 'done' and files and not restore(pre, files, untracked):
        print('structtier %s: could not restore %s' % (iid, ' '.join(files))); return 3
    if status != 'done': sh(['make', '-s', 'split'])
    items_write(I)
    os.makedirs('build/structtier', exist_ok=True)
    open('build/structtier/%s.result.txt' % iid, 'w').write('item %s src/%s.c: %s, raw accesses %d -> %d\n%s\n' % (iid, u, status, before, after if status == 'done' else before, '\n'.join(log)))
    add = [ITEMS] + (files if status == 'done' else [])
    sh(['git', 'add', '--'] + add)
    msg = ('struct: %s %d accesses -> fields' % (u, before - after) if status == 'done' else
           'struct: %s item %s %s (%s)' % (u, iid, status, it['note']))
    sh(['git', 'commit', '-q', '-m', msg + '\n\nItem %s (scripts/structtier.py): raw accesses %d -> %d; gate: layout rows, make verify, structguard,'
        ' census, port build%s.\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>'
        % (iid, before, after if status == 'done' else before, ', native-fight' if os.environ.get('TIER_NATIVE', '1') != '0' else '')])
    print('structtier %s src/%s.c: %s, raw accesses %d -> %d (build/structtier/%s.result.txt)' % (iid, u, status, before, after if status == 'done' else before, iid))
    return 0 if status in ('done', 'nochange') else 1


def accesses_at(rev, unit):
    """the raw accesses of src/UNIT.c at commit REV"""
    s = sh(['git', 'show', '%s:src/%s.c' % (rev, unit)]).stdout
    os.makedirs('build/structtier', exist_ok=True)
    p = 'build/structtier/.at.c'; open(p, 'w').write(s)
    return accesses(p)


if __name__ == '__main__':
    a = sys.argv[1:]
    if a == ['build']: build()
    elif a == ['peek']: print(next((i['id'] for i in items_read() if i['status'] == 'todo'), 'none'))
    elif len(a) == 2 and a[0] == 'context': context(a[1])
    elif len(a) == 2 and a[0] == 'count': print(len(accesses('src/%s.c' % a[1])))
    elif len(a) == 3 and a[0] == 'gate': sys.exit(gate(a[1], a[2]))
    elif a == ['status']: print(dict(collections.Counter(i['status'] for i in items_read())))
    else: print(__doc__, file=sys.stderr); sys.exit(2)
