"""mwccgap duplicate-symbol test in the real link. The unit (scripts/tb_pick.py dupunit: a matched unit defining three address-ordered
functions A, B, C, one calling another) has each function either as its C or as INCLUDE_ASM; every mix is built and linked into the full
image (make) and checked with make verify. Leaves src/<unit>.c as committed. Exit 1 with the reason if no unit qualifies."""
import itertools, os, re, subprocess, sys
p = subprocess.run([sys.executable, '-I', 'scripts/tb_pick.py', 'dupunit'], capture_output=True, text=True)
if p.returncode: sys.exit('duptest: ' + p.stderr.strip())
f = p.stdout.split('\t'); UNIT = f[0]; SPEC = [(f[i], int(f[i + 1], 16), int(f[i + 2], 16)) for i in (1, 4, 7)]   # (name, addr, size to the next)
SRC = 'src/%s.c' % UNIT; OBJ = 'build/src/%s.c.o' % UNIT
ASMDIR = 'build/duptest/asm'          # generated here (scripts/asmgen.py from the original ELF), independent of the splat state
ASM = 'INCLUDE_ASM("%s", %%s);' % ASMDIR
def gen_asm():
    os.makedirs(ASMDIR, exist_ok=True)
    for n, a, sz in SPEC:
        r = subprocess.run([sys.executable, '-I', 'scripts/asmgen.py', hex(a), hex(sz), n], capture_output=True, text=True)
        if r.returncode: sys.exit('asmgen %s failed: %s' % (n, r.stderr))
        open('%s/%s.s' % (ASMDIR, n), 'w').write(r.stdout)
TOK = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[{}]', re.S)
def span(s, name):   # the definition of name: from the start of its line to its closing brace (braces in comments/strings skipped)
    m = re.search(r'^\w[\w \*]*?\b%s\([^;{]*\)\s*\n\{' % name, s, re.M); i, depth = m.end(), 1
    while depth:
        c = TOK.search(s, i); i = c.end(); depth += {'{': 1, '}': -1}.get(c.group(0), 0)
    return m.start(), i
def build(orig, mix):   # mix e.g. 'cca' = A in C, B in C, C in asm
    s = orig
    for (n, a, sz), m in reversed(list(zip(SPEC, mix))):
        if m == 'a': b, e = span(s, n); s = s[:b] + ASM % n + s[e:]
    return s if '#include "include_asm.h"' in s else '#include "include_asm.h"\n' + s
def run(orig, mix):
    open(SRC, 'w').write(build(orig, mix))
    subprocess.run(['rm', '-f', OBJ])
    m = subprocess.run(['make'], capture_output=True, text=True)
    if m.returncode: return 'BUILD FAILED: ' + (m.stderr or m.stdout)[-300:].replace('\n', ' ')
    names = [l.split()[-1] for l in subprocess.run(['mips64-linux-gnu-nm', OBJ], capture_output=True, text=True).stdout.splitlines()]
    dups = sorted({n for n in names if names.count(n) > 1})
    v = subprocess.run(['make', 'verify'], capture_output=True, text=True)
    return ('IDENTICAL' if v.returncode == 0 else 'DIFFERENT') + ('   (symbol listed twice in object: %s)' % dups if dups else '')
if __name__ == '__main__':
    print('duptest: %s (%s)' % (UNIT, ', '.join('%s @0x%X' % (n, a) for n, a, sz in SPEC)), flush=True)
    gen_asm(); orig = open(SRC).read(); res = {}
    try:
        for mix in sys.argv[1:] or ['ccc', 'cca', 'aca', 'cac', 'aaa', 'aac', 'caa', 'acc']:
            res[mix] = run(orig, mix); print('A,B,C = %s   %s' % (','.join('C' if c == 'c' else 'asm' for c in mix), res[mix]), flush=True)
    finally:
        open(SRC, 'w').write(orig)   # always leave the committed source in place
    subprocess.run(['make', '-s'], capture_output=True)
    sys.exit(0 if all(v.startswith('IDENTICAL') for v in res.values()) else 1)
