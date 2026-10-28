"""config/symbol_addrs.txt for splat: every function start found by scripts/fingerprint.py (Ghidra FUN_ names + jal targets)
inside the real code range [0x100000, 0x358400), with the names from calib/symbols.tsv overriding FUN_xxxxxxxx; data symbols
from that file are added as plain names. Run scripts/fingerprint.py > build/fp.tsv first."""
CODE_END = 0x358400
starts = [int(l.split('\t')[0], 16) for l in open('build/fp.tsv').read().splitlines()[1:]]
names = {int(a, 0): n for a, n in (l.split('\t')[:2] for l in open('calib/symbols.tsv').read().split('\n') if l.strip())}
out = {}
for s in starts:
    if s < CODE_END: out[s] = ('FUN_%08x' % s, 'func')
for a, n in names.items():
    out[a] = (n, 'func' if a < CODE_END and a in out else None)
with open('config/symbol_addrs.txt', 'w') as f:
    for a in sorted(out):
        n, ty = out[a]
        f.write('%s = 0x%X;%s\n' % (n, a, ' // type:%s' % ty if ty else ''))
print(len(out), 'symbols,', sum(1 for v in out.values() if v[1] == 'func'), 'functions')
