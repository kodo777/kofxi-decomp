"""Create a decomp-permuter work dir for a nonmatching function: build/permuter/<name>/{base.c,target.o,compile.sh,settings.toml}.
Needs tools/dl/permuter/{src,venv} (see docs/TOOLS.md); build/target/<unit>.o from gen_target_objs.py (built with --extra if missing).
Usage: python3 -I scripts/permute_setup.py FUN_0019ffc0 [unit=fun_0019ffc0] [seed.c]
seed.c = an already preprocessed source (a permuter output-N/source.c kept in build/permuter_seeds/) to start from instead of nonmatching/<unit>.c
Run: tools/dl/permuter/venv/bin/python tools/dl/permuter/src/permuter.py build/permuter/FUN_0019ffc0 -j8 --best-only"""
import os, re, shutil, subprocess, sys
def csym(n):   # the C symbol of FUN_<addr>: a renamed function (fn.py rename, calib/symbols.tsv) keeps its address-based work-dir name
    if not n.startswith('FUN_'): return n
    a = int(n[4:], 16)
    for l in open('calib/symbols.tsv'):
        c = l.split('\t')
        if len(c) > 1 and c[0].strip().startswith('0x') and int(c[0], 16) == a: return c[1]
    return n
name = sys.argv[1]; unit = sys.argv[2] if len(sys.argv) > 2 else name.lower()
root = os.getcwd(); d = f'build/permuter/{name}'; shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
src = f'nonmatching/{unit}.c'
seed = sys.argv[3] if len(sys.argv) > 3 else None
# gcc -E as CodeWarrior's preprocessor: __MWERKS__ selects the CodeWarrior side of include/port.h, ee_hw.h and the units' own
# #ifdefs (without it 0x33BB40 and 0x32F6E0's base.c had port.h's host declarations, which mwcc refuses: 2026-12-24).
# PERM regions (include/perm.h): an attempt with PERM_RANDOMIZE marks is preprocessed with PERM_KEEP so the marks reach base.c, and
# a seed (an earlier run's whole-function output, which has no marks) is not used for it: the regions are the point of the run
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import permregions
if seed and os.path.exists(src) and permregions.has_marks(open(src).read()):   # no attempt (a matched unit, seed only): no marks to keep
    print('%s has PERM regions: seed %s not used' % (src, seed), file=sys.stderr); seed = None
pp = open(seed).read() if seed else subprocess.run(['gcc', '-E', '-P', '-D__MWERKS__', '-DPERM_KEEP', '-Isrc', '-Iinclude', '-x', 'c', src], capture_output=True, text=True, check=True).stdout
# a seed is an earlier run's output and may use names renamed since (0x141340, 2026-12-10: the seed still said FUN_00141340, settings.toml
# the new com_checkInputOpDone, so the permuter exited at once with "Function ... not found"): the renames made after it (calib/rename_log.tsv,
# its age in <seed>.since from parked_perm.py; 0 or none = unknown, the whole history) and the address-based names are brought up to date
import time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import renamelog
if seed:
    try: age = int((open(seed + '.since').read().split() or ['0'])[0])
    except (OSError, ValueError): age = 0
    pp = renamelog.apply(pp, age)
    if not re.search(r'\b%s\s*\(' % re.escape(csym(name)), pp): sys.exit('seed %s has no function %s (after the rename history)' % (seed, csym(name)))
open(f'{d}/base.c', 'w').write(pp)
open(f'{d}/since', 'w').write('%d\n' % int(time.time()))   # the age of base.c's names, for scripts/permport.py
if not os.path.exists(f'build/target/{unit}.o'):   # an open row is not a C unit, so gen_target_objs.py has no object for it (a fresh
    # tree: 2026-12-25; the main tree only had leftovers of earlier fn.py start/check runs): built as fn.py check would, the row cut as a
    # one-function unit from its address to the next 16-aligned start (fn.py unit_end), in a private work dir
    import json
    a = int(re.search(r'([0-9a-fA-F]{8})$', unit).group(1), 16)
    fs = {int(l.split('\t')[0], 0) for l in open('config/false_starts.tsv') if l.strip()} if os.path.exists('config/false_starts.tsv') else set()
    st = sorted(x for x in (int(k, 16) for k in json.load(open('build/labels.json'))) if x not in fs)
    e = next((x for x in st if x > a and x % 16 == 0), 0x358400)
    if e >= 0x358400:
        b = open(os.environ.get('ORIG', 'orig/SLPS_256.60'), 'rb').read(); e = 0x358400
        while e > a and b[e - 4 - 0xFFF00:e - 0xFFF00] == bytes(4): e -= 4
        e = (e + 15) & ~15
    r = subprocess.run([sys.executable, '-I', 'scripts/gen_target_objs.py', '--extra', unit, hex(a), hex(e)], capture_output=True, text=True)
    if not os.path.exists(f'build/target/{unit}.o'): sys.exit('no target object for %s: gen_target_objs.py --extra failed: %s' % (unit, (r.stdout + r.stderr)[-400:]))
shutil.copy(f'build/target/{unit}.o', f'{d}/target.o')
cc = 'tools/compilers/mwcps2-3.0.1b198-051011'
open(f'{d}/compile.sh', 'w').write(f'''#!/bin/bash
# permuter calls: compile.sh input.c -o output.o. Same pipeline as the build (scripts/gap.sh: fixed environment, fixed-length path), so a
# score of 0 means the real build matches; the permuter pre-creates the empty output file, which gap.sh would refuse.
rm -f "$3"
exec {root}/scripts/gap.sh {os.path.basename(cc)} "$1" "$3" -O4,p
''')
os.chmod(f'{d}/compile.sh', 0o755)
open(f'{d}/settings.toml', 'w').write(f'func_name = "{csym(name)}"\ncompiler_type = "base"\n')
print('created', d)
