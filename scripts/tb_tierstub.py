#!/usr/bin/env python3
"""test-batch.sh's stub agent edits for the readability tiers (struct, permclean); never used outside the test worktree.

  tb_tierstub.py struct-pick              an item of config/struct_items.tsv (todo) whose src unit has a `*(T *)(b + off)` access
                                          with T a scalar and b declared `char *` or `unsigned char *` in the unit; moved to the top
                                          of the file (the next peek); prints its id, or exits 1 (no fixture)
  tb_tierstub.py struct-convert CTX       in the unit named by the context file CTX: that access becomes a field of a local struct
                                          with the field at the same offset (`((struct tb_at_OFF *)b)->f`): the same code
  tb_tierstub.py struct-break CTX         the same, the field 4 bytes further on: different code (make verify fails)
  tb_tierstub.py permclean-ok CTX         a `/* permclean: ... */` comment above the function of CTX (nothing else)
  tb_tierstub.py permclean-outside CTX    the comment, and a line appended after the function (outside it: the gate rejects)
  tb_tierstub.py permclean-codesame CTX   the comment, and an empty statement at the top of the body: a code change that leaves the
                                          artifact score as it was (the gate rejects it before building)
  tb_tierstub.py queue-skip STATUS        every docs/QUEUE.md row with STATUS (todo, retry) becomes `skip` (config/nightly_tiers.tsv)
  tb_tierstub.py permclean-tryall         every open permclean function recorded as tried (`skip`) (config/nightly_tiers.tsv)
"""
import os, re, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
sys.path.insert(0, os.path.join(R, 'scripts'))
SCALAR = r'(?:unsigned\s+|signed\s+)?(?:char|short|int|float)'
ACC = re.compile(r'\*\s*\(\s*(' + SCALAR + r')\s*\*\s*\)\s*\(\s*(\w+)\s*\+\s*(0x[0-9a-fA-F]+|\d+)\s*\)')


def unit_of(ctx):
    m = re.search(r'src/(\w+)\.c', open(ctx).read())
    return m.group(1) if m else sys.exit('tb_tierstub: no src unit in %s' % ctx)


def fixture(src):
    for m in ACC.finditer(src):
        if re.search(r'\b(?:unsigned\s+)?char\s*\*\s*%s\b' % re.escape(m.group(2)), src): return m
    return None


def struct_pick():
    import structtier as S
    I = S.items_read()
    for k, it in enumerate(I):
        if it['status'] != 'todo': continue
        p = 'src/%s.c' % it['unit']
        if os.path.exists(p) and fixture(open(p).read()):
            I.insert(0, I.pop(k)); S.items_write(I); print(it['id']); return 0
    print('tb_tierstub: no struct item with a char * base and a scalar access', file=sys.stderr); return 1


def struct_edit(ctx, shift):
    p = 'src/%s.c' % unit_of(ctx); s = open(p).read(); m = fixture(s)
    if not m: sys.exit('tb_tierstub: no fixture access in %s' % p)
    t, b, off = m.group(1), m.group(2), int(m.group(3), 0) + shift
    decl = 'struct tb_at_%X { char pad[0x%X]; %s f; };   /* test: a local struct (scripts/tb_tierstub.py) */\n' % (off, off, t)
    s = s[:m.start()] + '((struct tb_at_%X *)%s)->f' % (off, b) + s[m.end():]
    k = s.find('\n', s.rfind('#include', 0, m.start())) + 1 if '#include' in s[:m.start()] else 0
    open(p, 'w').write(s[:k] + decl + s[k:])


def permclean(ctx, outside, codesame=False):
    import permclean as P
    t = open(ctx).read(); m = re.match(r'# Permuter cleanup (0x[0-9A-Fa-f]+) (\w+) \(src/(\w+)\.c\)', t)
    if not m: sys.exit('tb_tierstub: not a permclean context: %s' % ctx)
    name, unit = m.group(2), m.group(3); p = 'src/%s.c' % unit; s = open(p).read(); b0, b1 = P.body(s, name)
    body = s[b0:b1]
    if codesame: k = body.index('{') + 1; body = body[:k] + '\n    ; /* test: a code change that lowers no score */' + body[k:]
    s = s[:b0] + '/* permclean: test stub (scripts/tb_tierstub.py); kept: nothing */\n' + body + ('\n/* test: outside the function */' if outside else '') + s[b1:]
    open(p, 'w').write(s)


def queue_skip(st):
    L = open('docs/QUEUE.md').read().split('\n')
    for i, l in enumerate(L):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 9 and c[1].isdigit() and c[8] == st: c[8] = 'skip'; L[i] = ' | '.join(c).strip()
    open('docs/QUEUE.md', 'w').write('\n'.join(L))


def permclean_tryall():
    import permcleantier as T
    for r in T.rows(): T.record(r[2], r[3], 'skip', 'test: tier emptied')


if __name__ == '__main__':
    a = sys.argv[1:]
    if a == ['struct-pick']: sys.exit(struct_pick())
    elif len(a) == 2 and a[0] == 'struct-convert': struct_edit(a[1], 0)
    elif len(a) == 2 and a[0] == 'struct-break': struct_edit(a[1], 4)
    elif len(a) == 2 and a[0] == 'permclean-ok': permclean(a[1], False)
    elif len(a) == 2 and a[0] == 'permclean-outside': permclean(a[1], True)
    elif len(a) == 2 and a[0] == 'permclean-codesame': permclean(a[1], False, True)
    elif len(a) == 2 and a[0] == 'queue-skip': queue_skip(a[1])
    elif a == ['permclean-tryall']: permclean_tryall()
    else: print(__doc__, file=sys.stderr); sys.exit(2)
