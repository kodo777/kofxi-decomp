"""Compile calibrate-manifest functions with ee-gcc 2.96 at several -O levels and compare with the original ELF
(same masking/diff as calibrate.py). Usage: python3 -I scripts/gcccal.py --manifest build/blockers.tsv"""
import argparse, csv, os, subprocess, sys
sys.path.append(os.path.dirname(os.path.abspath(__file__)))
import calibrate as C
G = os.path.abspath('tools/compilers/ee-gcc2.96/bin/ee-gcc')
ap = argparse.ArgumentParser(); ap.add_argument('--manifest', default='calib/manifest.tsv'); ap.add_argument('--out', default='build/gcccal')
ap.add_argument('--extra', default='-Isrc -Iinclude'); a = ap.parse_args(); os.makedirs(a.out, exist_ok=True)
for r in csv.DictReader(open(a.manifest), delimiter='\t'):
    addr, size = int(r['addr'], 0), int(r['size'], 0); cells = []
    for fl in ('-O0', '-O1', '-O2', '-O3', '-O2 -msoft-float', '-O2 -mcheck-zero-division'):
        o = os.path.join(a.out, '%s_%s.o' % (r['symbol'], fl.replace(' ', '').replace('-', '')))
        if os.path.exists(o): os.remove(o)
        p = subprocess.run([G, '-c', '-G0', '-mips3', '-fno-common'] + a.extra.split() + fl.split() + ['-o', o, r['src']], capture_output=True, text=True)
        if not os.path.exists(o): cells.append('%s:CFAIL(%s)' % (fl, p.stderr.strip().splitlines()[0][:60] if p.stderr.strip() else '?')); continue
        try: new, rel = C.extract(o, r['symbol'], size); cells.append('%s:%s' % (fl, C.diff(C.original(addr, size), new, rel)))
        except Exception as e: cells.append('%s:ERR' % fl)
    print(r['symbol'], ' | '.join(cells))
