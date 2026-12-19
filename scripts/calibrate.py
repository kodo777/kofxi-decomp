"""Compile each function in a manifest with every CodeWarrior PS2 build x flag set (via wibo), then compare the
object's function bytes with the original ELF. Relocated words are masked (J/JAL: 26-bit target, others: 16-bit imm).
A result is only MATCH when every unmasked word is identical and the length is equal.

Usage: python3 -I scripts/calibrate.py [--manifest calib/manifest.tsv] [--builds REGEX] [--out build/calib]
Prints one row per build x flags (cell per function: OK, or diff-words/total, or ERR) and a summary of rows where all match."""
import argparse, csv, glob, os, re, struct, subprocess, sys, itertools
from concurrent.futures import ThreadPoolExecutor

ELF = os.environ.get('ORIG', 'orig/SLPS_256.60')
VADDR_TO_OFF = 0xFFF00
WIBO = 'tools/bin/wibo'
BASE = ['-c', '-lang', 'c', '-sdatathreshold', '0']      # -sdatathreshold 0: original addresses globals with lui/lo16, not $gp
EXTRA = ''
OPTS = [f'-O{n}{s}' for n in (0, 1, 2, 3, 4) for s in ('', ',p', ',s')]

def original(addr, size):
    with open(ELF, 'rb') as f:
        f.seek(addr - VADDR_TO_OFF); return f.read(size)

def parse_obj(path, func):
    d = open(path, 'rb').read()
    shoff, = struct.unpack_from('<I', d, 0x20); shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x2E)
    sh = []
    for i in range(shnum):
        n, t, fl, ad, off, sz, lk, inf, al, es = struct.unpack_from('<IIIIIIIIII', d, shoff + i * shentsize)
        sh.append(dict(n=n, t=t, off=off, sz=sz, lk=lk, inf=inf, es=es))
    def name(tab, o): s = d[tab['off'] + o:]; return s[:s.index(b'\0')].decode()
    texts = {i for i, s in enumerate(sh) if name(sh[shstrndx], s['n']) == '.text'}   # one .text section per function in a multi-function unit
    sym = next(s for s in sh if s['t'] == 2); st = sh[sym['lk']]
    start = size = text = None
    for i in range(sym['sz'] // 16):
        n, val, sz, info, oth, shn = struct.unpack_from('<IIIBBH', d, sym['off'] + i * 16)
        if shn in texts and name(st, n) == func: start, size, text = val, sz, shn
    if start is None: raise KeyError('no symbol ' + func)
    return d, sh, text, start, size

def extract(path, func, want):
    d, sh, text, start, size = parse_obj(path, func)
    size = size or want
    rel = set()
    for s in sh:
        if s['t'] == 9 and s['inf'] == text:
            for k in range(s['sz'] // 8):
                o, = struct.unpack_from('<I', d, s['off'] + k * 8)
                if start <= o < start + size: rel.add((o - start) // 4)
    return d[sh[text]['off'] + start:sh[text]['off'] + start + size], rel

def diff(orig, new, rel):
    if len(orig) != len(new): return 'len%d/%d' % (len(new) // 4, len(orig) // 4)
    bad = 0
    for i in range(len(orig) // 4):
        a, = struct.unpack_from('<I', orig, i * 4); b, = struct.unpack_from('<I', new, i * 4)
        if i in rel:
            m = 0xFC000000 if (a >> 26) in (2, 3) else 0xFFFF0000
            a &= m; b &= m
        bad += a != b
    return 'OK' if not bad else '%d/%d' % (bad, len(orig) // 4)

def find_cc(b):
    for n in ('mwccps2.exe', 'mwccmips.exe'):
        if os.path.exists(os.path.join(b, n)): return n

def job(a):
    b, cc, fl, fn, out = a
    o = os.path.join(out, '%s__%s__%s.o' % (os.path.basename(b), fl.replace(',', '').replace(' ', ''), fn['symbol']))
    if os.path.exists(o): os.remove(o)
    r = subprocess.run([os.path.abspath(WIBO), cc] + BASE + EXTRA.split() + fl.split() + ['-o', os.path.abspath(o), os.path.abspath(fn['src'])],
                       cwd=b, capture_output=True, text=True, env=dict(os.environ, MWCIncludes='/nonexistent'))
    if not os.path.exists(o): return 'CFAIL'
    try:
        new, rel = extract(o, fn['symbol'], fn['size']); return diff(original(fn['addr'], fn['size']), new, rel)
    except Exception as e: return 'ERR'

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--manifest', default='calib/manifest.tsv'); ap.add_argument('--builds', default='.')
    ap.add_argument('--out', default='build/calib'); ap.add_argument('--opts', default=None, help='comma-free list sep by space')
    ap.add_argument('--extra', default='', help='extra compiler flags (e.g. absolute -i paths) for every compile')
    a = ap.parse_args(); globals()['EXTRA'] = a.extra; os.makedirs(a.out, exist_ok=True)
    fns = [dict(r, addr=int(r['addr'], 0), size=int(r['size'], 0)) for r in csv.DictReader(open(a.manifest), delimiter='\t')]
    builds = sorted(b for b in glob.glob('tools/compilers/*') if os.path.isdir(b) and re.search(a.builds, b))
    opts = a.opts.split() if a.opts else OPTS
    jobs = [(os.path.abspath(b), find_cc(b), fl, fn, a.out) for b in builds if find_cc(b) for fl in opts for fn in fns]
    with ThreadPoolExecutor(8) as ex: res = list(ex.map(job, jobs))
    rows = {}
    for (b, cc, fl, fn, _), r in zip(jobs, res): rows.setdefault((os.path.basename(b), fl), {})[fn['symbol']] = r
    names = [f['symbol'] for f in fns]
    print('%-26s %-7s ' % ('build', 'flags') + ' '.join('%-13s' % n[-12:] for n in names))
    for (b, fl), r in rows.items():
        print('%-26s %-7s ' % (b, fl) + ' '.join('%-13s' % r[n] for n in names) + ('  <== ALL MATCH' if all(r[n] == 'OK' for n in names) else ''))
    full = [k for k, r in rows.items() if all(r[n] == 'OK' for n in names)]
    print('\nrows matching all %d functions: %s' % (len(names), full or 'none'))

if __name__ == '__main__': main()
