"""INCLUDE_ASM support for the library stubs a unit swallows (the unit range ends at the next 16-aligned function, so 8-aligned functions after the
queued one are inside it, and splat gives them no asm piece of their own).
  python3 -I scripts/inc_asm.py ADDR [--all]   write build/asm_inc/FUN_<addr>.s for every label inside the unit range of ADDR after ADDR itself
                                               (--all: ADDR too) and print the INCLUDE_ASM lines for them; nothing is printed when the unit swallows nothing
  python3 -I scripts/inc_asm.py --src FILE.c   (re)generate the build/asm_inc/*.s that FILE.c names in INCLUDE_ASM("build/asm_inc", NAME) lines
build/asm_inc is a generated, gitignored directory (build/): the Makefile calls --src before compiling a C unit, so a clean checkout rebuilds it."""
import json, os, re, subprocess, sys
D = 'build/asm_inc'
def false_starts(): return {int(l.split('\t')[0], 0) for l in open('config/false_starts.tsv') if l.strip()} if os.path.exists('config/false_starts.tsv') else set()
def labels():   # function starts (build/labels.json) minus config/false_starts.tsv
    f = false_starts(); return sorted(a for a in (int(k, 16) for k in json.load(open('build/labels.json'))) if a not in f)
def unit_end(a, L): return min(0x358400, next((s for s in L if s > a and s % 16 == 0), 0x358400))   # code ends at 0x358400 (labels.json also has data-region starts)
_refs = None
def code_refs():   # splat's asm names a code address nothing else defines func_<ADDR> (jump-table/callback words in .data); the INCLUDE_ASM'd range must define the ones inside it
    global _refs
    if _refs is None:
        _refs = set()
        for root, _, fs in os.walk('asm'):
            if 'nonmatchings' in root: continue
            for f in fs:
                if f.endswith('.s'): _refs.update(int(m, 16) for m in re.findall(r'\bfunc_([0-9A-F]{8})\b', open(os.path.join(root, f)).read()))
    return _refs
def gen(addr, L):
    nxt = next(s for s in L if s > addr); name = 'FUN_%08x' % addr
    r = subprocess.run([sys.executable, '-I', 'scripts/asmgen.py', hex(addr), str(nxt - addr), name, '--auto'], capture_output=True, text=True)
    if r.returncode: sys.exit('asmgen failed for %s: %s' % (name, r.stderr[-400:]))
    # --auto names a data address D_<hex>; it may be a lui/ori constant, not a symbol, so every one is defined here as an absolute (local) symbol
    defs = ''.join('.set %s, 0x%s\n' % (n, n[2:]) for n in sorted(set(re.findall(r'\bD_[0-9A-F]+\b', r.stdout))))
    out, pc = [], addr   # alternative entries (alabel, ignored by mwccgap's size count) at the referenced addresses inside the range
    for l in r.stdout.split('\n'):
        t = l.strip()
        if t and not t.startswith('.') and not t.startswith('glabel') and not t.endswith(':'):
            if pc in code_refs() and pc != addr: out.append('alabel func_%08X' % pc)
            pc += 4
        out.append(l)
    r.stdout = '\n'.join(out)
    os.makedirs(D, exist_ok=True); open('%s/%s.s' % (D, name), 'w').write(r.stdout + defs); return name
if len(sys.argv) < 2 or (sys.argv[1] == '--src' and len(sys.argv) < 3): sys.exit(__doc__)
L = labels()
if sys.argv[1] == '--src':
    for n in re.findall(r'INCLUDE_ASM\(\s*"%s"\s*,\s*(FUN_[0-9a-f]{8})\s*\)' % D, open(sys.argv[2]).read()):
        f = '%s/%s.s' % (D, n)   # regenerated when older than the last split (symbol names in asm/ change with renames)
        if not os.path.exists(f) or (os.path.exists('build/split.stamp') and os.path.getmtime(f) < os.path.getmtime('build/split.stamp')): gen(int(n[4:], 16), L)
else:
    a = int(sys.argv[1], 0); e = unit_end(a, L)
    for s in ([a] if '--all' in sys.argv else []) + [s for s in L if a < s < e]:
        print('INCLUDE_ASM("%s", %s);' % (D, gen(s, L)))
