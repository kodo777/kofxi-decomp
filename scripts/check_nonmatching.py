"""Compile every nonmatching/*.c attempt with the build's CodeWarrior flags (same as scripts/diffkind.py) and list the ones that no longer compile.
Run after every struct/naming pass (`make check-nonmatching`): header changes (src/symbols.h, include/) can break saved attempts whose own
declarations clash with the new ones. Read-only apart from build/nmcheck/. Exit 1 if any attempt fails, 0 otherwise.
Usage: python3 -I scripts/check_nonmatching.py [-v] [UNIT ...]   (-v prints the compiler's error lines for each failure)"""
import concurrent.futures as cf, glob, os, re, subprocess, sys
CC = 'tools/compilers/mwcps2-3.0.1b198-051011'; OUT = os.path.abspath('build/nmcheck'); os.makedirs(OUT, exist_ok=True)
args = [a for a in sys.argv[1:] if not a.startswith('-')]; V = '-v' in sys.argv
units = args or sorted(os.path.basename(p)[:-2] for p in glob.glob('nonmatching/*.c'))
def build(u):
    o = '%s/%s.o' % (OUT, u)
    if os.path.exists(o): os.remove(o)
    r = subprocess.run([os.path.abspath('tools/bin/wibo'), 'mwccps2.exe', '-c', '-lang', 'c', '-sdatathreshold', '0', '-O4,p', '-i', os.path.abspath('src'),
                        '-i', os.path.abspath('include'), '-o', o, os.path.abspath('nonmatching/%s.c' % u)], cwd=CC, capture_output=True, text=True,
                       env=dict(os.environ, MWCIncludes='/nonexistent'))
    ok = r.returncode == 0 and os.path.exists(o)
    err = [l.strip('# ').rstrip() for l in (r.stdout + r.stderr).splitlines() if re.match(r'#\s+(\d+:|Error:|identifier|was declared|now declared|\S)', l)]
    first = next((e for i, e in enumerate(err) if e.startswith('Error')), '')
    detail = [e for e in err if not e.startswith(('mwccps2', 'File:', '---'))]
    return u, ok, detail
bad = []
with cf.ThreadPoolExecutor(4) as ex:
    for u, ok, detail in ex.map(build, units):
        if ok: continue
        bad.append(u)
        summ = next((d for d in detail if d.startswith(('identifier', 'undefined', 'illegal', 'declaration'))), detail[2] if len(detail) > 2 else '?')
        print('FAIL %s: %s' % (u, summ))
        if V: print('\n'.join('    ' + d for d in detail[:12]))
print('%d of %d nonmatching attempts compile%s' % (len(units) - len(bad), len(units), '' if not bad else '; failing: ' + ' '.join(bad)))
sys.exit(1 if bad else 0)
