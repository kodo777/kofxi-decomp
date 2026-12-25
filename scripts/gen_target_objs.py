"""Build the objdiff 'target' objects: for each C unit in config/cfiles.tsv, the ORIGINAL code of that unit as an object file
(build/target/<unit>.o), assembled from splat's own disassembly with the same symbol names as the C build (config/symbol_addrs.txt).
splat only writes per-function asm (asm/nonmatchings/<unit>/*.s) for c segments whose .c file is missing, so it is run once more
in build/target_work/ with an empty src/ and a copy of the config. Needs the original ELF (orig/SLPS_256.60).
--extra NAME LO HI: also (only) the object of a function that is not a C unit (an open row: permute_setup.py, when build/target/
<unit>.o is missing): its unit is cut in a private work dir (a temporary cfiles.tsv + gen_splat_yaml.py there), so no tracked file
changes and a running batch is not disturbed; only that object is written.
Usage: python3 -I scripts/gen_target_objs.py [--extra NAME LO HI]"""
import csv, glob, os, re, shutil, subprocess, sys
EXTRA = sys.argv[sys.argv.index('--extra') + 1:sys.argv.index('--extra') + 4] if '--extra' in sys.argv else None
W = 'build/target_work' if not EXTRA else 'build/target_work_x%d' % os.getpid()
shutil.rmtree(W, ignore_errors=True); os.makedirs(W + '/src'); os.makedirs(W + '/config')
if EXTRA:   # the unit's yaml: gen_splat_yaml.py run in W on cfiles.tsv + this row (it reads config/cfiles.tsv, config/splat.base.yaml, build/labels.json)
    os.makedirs(W + '/build')
    open(W + '/config/cfiles.tsv', 'w').write(open('config/cfiles.tsv').read().rstrip('\n') + '\n' + '\t'.join(EXTRA) + '\n')
    shutil.copy('config/splat.base.yaml', W + '/config/'); shutil.copy('build/labels.json', W + '/build/')
    g = subprocess.run([sys.executable, '-I', os.path.abspath('scripts/gen_splat_yaml.py')], cwd=W, capture_output=True, text=True,
                       env=dict(os.environ, ORIG=os.path.abspath(os.environ.get('ORIG', 'orig/SLPS_256.60'))))
    if g.returncode: print(g.stdout[-800:], g.stderr[-800:]); shutil.rmtree(W, ignore_errors=True); sys.exit(1)
    os.remove(W + '/config/cfiles.tsv')
y = open(W + '/config/splat.yaml' if EXTRA else 'config/splat.yaml').read()
y = re.sub(r'base_path: \S+', 'base_path: ..', y)
for k, v in (('asm_path', 'asm'), ('src_path', 'src'), ('build_path', 'build'), ('ld_script_path', 'build/slps.ld'), ('symbol_addrs_path', 'config/symbol_addrs.txt'),
             ('undefined_funcs_auto_path', 'build/undefined_funcs_auto.txt'), ('undefined_syms_auto_path', 'build/undefined_syms_auto.txt'), ('reloc_addrs_path', 'config/reloc_addrs.txt')):
    y = re.sub(r'(?m)^(\s*%s:).*$' % k, r'\1 %s' % v, y)
y = re.sub(r'target_path: \S+', 'target_path: ' + os.path.abspath(os.environ.get('ORIG', 'orig/SLPS_256.60')), y)
open(W + '/config/splat.yaml', 'w').write(y); shutil.copy('config/symbol_addrs.txt', W + '/config/symbol_addrs.txt')
r = subprocess.run([os.path.abspath('.venv/bin/python'), '-m', 'splat', 'split', 'config/splat.yaml'], cwd=W, capture_output=True, text=True)
if r.returncode: print(r.stdout[-800:], r.stderr[-800:]); sys.exit(1)
os.makedirs('build/target', exist_ok=True)
units = [row[0] for row in csv.reader(open('config/cfiles.tsv'), delimiter='\t') if row and not row[0].startswith('#') and row[0] != 'name']
if EXTRA: units = [EXTRA[0]]
for u in units:
    files = sorted(glob.glob('%s/asm/nonmatchings/%s/*.s' % (W, u)))
    if not files: print('no nonmatching asm for', u); continue
    def vram(f):
        m = re.search(r'/\* [0-9A-F]+ ([0-9A-F]{8}) ', open(f).read()); return int(m.group(1), 16) if m else 0
    files.sort(key=vram)
    text = [f for f in files if '.rodata' not in os.path.basename(f) and '.data' not in os.path.basename(f)]
    ro = [f for f in files if '.rodata' in os.path.basename(f) or '.data' in os.path.basename(f)]
    src = '.include "macro.inc"\n' + ''.join(open(f).read() + '\n' for f in text + ro)
    p = '%s/%s.s' % (W, u); open(p, 'w').write(src)
    a = subprocess.run(['mips64-linux-gnu-as', '-EL', '-march=r5900', '-mabi=o64', '-G0', '-I', W + '/include', '-o', 'build/target/%s.o' % u, p], capture_output=True, text=True)
    if a.returncode == 0:   # splat's `nonmatching` macro adds a <name>.NON_MATCHING symbol per function; objdiff does not need them
        subprocess.run(['mips64-linux-gnu-objcopy', '--wildcard', '--strip-symbol=*.NON_MATCHING', 'build/target/%s.o' % u])
    print(u, 'OK' if a.returncode == 0 else 'FAILED\n' + a.stderr[-500:], len(text), 'text file(s),', len(ro), 'rodata file(s)')
if EXTRA: shutil.rmtree(W, ignore_errors=True)
