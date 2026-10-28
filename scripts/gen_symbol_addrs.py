"""config/symbol_addrs.txt for splat: every function start found by scripts/fingerprint.py (Ghidra FUN_ names + jal targets)
inside the real code range [0x100000, 0x358400). Run scripts/fingerprint.py > build/fp.tsv first."""
starts = [int(l.split('\t')[0], 16) for l in open('build/fp.tsv').read().splitlines()[1:]]
starts = [s for s in starts if s < 0x358400]
open('config/symbol_addrs.txt', 'w').write(''.join('FUN_%08x = 0x%X; // type:func\n' % (s, s) for s in starts))
print(len(starts), 'functions')
