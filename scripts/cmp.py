"""Side-by-side diff of one calibration function vs the original.
Usage: python3 -I scripts/cmp.py SYMBOL BUILD_ID "FLAGS" [manifest]   e.g. FUN_001541c0 mwcps2-3.0.1b198-051011 "-O4,p" """
import csv, subprocess, os, sys, tempfile, re, difflib
sym, build, flags = sys.argv[1:4]
man = sys.argv[4] if len(sys.argv) > 4 else 'calib/manifest.tsv'
r = next(x for x in csv.DictReader(open(man), delimiter='\t') if x['symbol'] == sym)
o = os.path.abspath('build/cmp_%s.o' % sym)
if os.path.exists(o): os.remove(o)
p = subprocess.run([os.path.abspath('tools/bin/wibo'), 'mwccps2.exe', '-c', '-lang', 'c', '-sdatathreshold', '0'] + flags.split() +
                   ['-o', o, os.path.abspath(r['src'])], cwd='tools/compilers/' + build, capture_output=True, text=True, env=dict(os.environ, MWCIncludes='/x'))
out = (p.stdout + p.stderr).replace('### mwccps2.exe Usage Warning:\n#   Environment variable \'MWCIncludes\' not found\n', '').strip()
if out: print(out[:1500])
if not os.path.exists(o): sys.exit(1)
def norm(txt):
    L = []
    for l in txt.splitlines():
        m = re.match(r'\s*[0-9a-f]+:\s+[0-9a-f]{8}\s+(.*)', l)
        if m:
            s = re.sub(r'[0-9a-f]+ <[^>]*>', 'X', m.group(1))
            L.append(re.sub(r'\s+', ' ', re.sub(r'0x[0-9a-f]+|<[^>]*>', 'X', s)).strip())
    return L
new = subprocess.run(['mips64-linux-gnu-objdump', '-EL', '-m', 'mips:5900', '-d', o], capture_output=True, text=True).stdout
# keep only this symbol's body
blk = re.search(r'<%s>:\n(.*?)(?:\n\n|\Z)' % sym, new, re.S)
nl = norm(blk.group(1)) if blk else []
old = subprocess.run([sys.executable, '-I', 'scripts/dis.py', r['addr'], r['size']], capture_output=True, text=True).stdout
ol = norm(old)
print('orig %d instrs, new %d instrs' % (len(ol), len(nl)))
for l in difflib.unified_diff(ol, nl, 'orig', 'new', lineterm='', n=2): print(l)
