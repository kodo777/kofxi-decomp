"""PERM regions (include/perm.h, docs/TOOLS.md 'PERM regions'): helpers shared by permute_setup.py and permport.py.
  has_marks(text)   any PERM_RANDOMIZE( mark in the text
  strip(text)       every PERM_RANDOMIZE(...) unwrapped to its contents, the perm.h include line removed
  python3 -I scripts/permregions.py --test   (the self-test; also run by scripts/test-batch.sh)"""
import re, sys
MARK = re.compile(r'\bPERM_RANDOMIZE\s*\(')
INC = re.compile(r'(?m)^[ \t]*#[ \t]*include[ \t]+"perm\.h"[^\n]*\n')
def has_marks(t): return bool(MARK.search(t))
def strip(t):
    t = INC.sub('', t)
    while True:
        m = MARK.search(t)
        if not m: return t
        depth, k = 0, m.end() - 1
        while k < len(t):
            c = t[k]
            if c in '"\'':   # a string or character literal: its parentheses do not count
                q, k = c, k + 1
                while k < len(t) and t[k] != q: k += 2 if t[k] == '\\' else 1
            elif c == '(': depth += 1
            elif c == ')':
                depth -= 1
                if depth == 0: break
            k += 1
        else: raise ValueError('unbalanced PERM_RANDOMIZE at offset %d' % m.start())
        t = t[:m.start()] + t[m.end():k] + t[k + 1:]
def _test():
    cases = [
        ('#include "symbols.h"\n#include "perm.h"\nint f(void)\n{\n    PERM_RANDOMIZE(\n    a = g(b, (c));\n    )\n    return a;\n}\n',
         '#include "symbols.h"\nint f(void)\n{\n    \n    a = g(b, (c));\n    \n    return a;\n}\n'),
        ('PERM_RANDOMIZE(x = 1;) y; PERM_RANDOMIZE( if (x) { z(")("); } )', 'x = 1; y;  if (x) { z(")("); } '),
        ('PERM_RANDOMIZE(c = \')\';)', "c = ')';"),
        ('int no_marks;\n', 'int no_marks;\n'),
    ]
    bad = 0
    for i, (a, want) in enumerate(cases):
        got = strip(a)
        if got != want: bad += 1; print('FAIL case %d:\n got  %r\n want %r' % (i, got, want))
    try: strip('PERM_RANDOMIZE(a = (b;'); bad += 1; print('FAIL: unbalanced mark not refused')
    except ValueError: pass
    if has_marks('PERM_RANDOMIZEX(a)') or not has_marks('PERM_RANDOMIZE (a)'): bad += 1; print('FAIL: has_marks')
    print('permregions self-test: %s' % ('ok' if not bad else '%d failed' % bad)); return bad
if __name__ == '__main__':
    if sys.argv[1:] == ['--test']: sys.exit(1 if _test() else 0)
    print(__doc__); sys.exit(2)
