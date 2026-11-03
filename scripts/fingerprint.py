"""Per-function codegen features from the raw ELF: delay-slot fill, branch-likely use, etc. Used to tell CodeWarrior
output (few filled delay slots, no branch-likely) from GCC-built library code. Writes TSV to stdout.
Function starts = Ghidra FUN_ names in the export  U  all jal targets inside the code range."""
import re, struct, sys
ELF, SRC = 'analysis/work/SLPS_256.60', 'analysis/work/SLPS_256.60.c'
CODE_LO, CODE_HI = 0x100000, 0x35A000
e = open(ELF, 'rb').read()
W = lambda a: struct.unpack_from('<I', e, a - 0xFFF00)[0]
starts = set(int(m, 16) for m in re.findall(r'^[A-Za-z_][^;(]*\bFUN_([0-9a-f]{8})\(.*\)\s*$', open(SRC, encoding='utf-8', errors='replace').read(), re.M))
starts.add(0x100008)
for a in range(CODE_LO, CODE_HI, 4):
    w = W(a)
    if w >> 26 == 3:
        t = ((w & 0x3FFFFFF) << 2) | 0
        if CODE_LO <= t < CODE_HI: starts.add(t)
import os
def _addrs(f): return {int(l.split('\t')[0], 0) for l in open(f) if l.strip() and not l.startswith('#')} if os.path.exists(f) else set()
starts |= _addrs('config/extra_starts.tsv')    # real functions only referenced from data / built by lui+addiu (scripts/hidden.py)
starts -= _addrs('config/false_starts.tsv')    # Ghidra starts that are mid-function
S = sorted(s for s in starts if CODE_LO <= s < CODE_HI)
def feats(lo, hi):
    f = dict(words=(hi - lo) // 4, br=0, brnop=0, likely=0, jal=0, jalnop=0, mmi=0, sqlq=0, cop1=0, daddu_move=0, or_move=0, ssp=0)
    for a in range(lo, hi, 4):
        w = W(a); op = w >> 26
        isbr = op in (4, 5, 6, 7, 2) or (op == 1 and ((w >> 16) & 0x1F) < 8) or (op == 0x11 and (w >> 21 & 0x1F) == 8)
        lk = op in (0x14, 0x15, 0x16, 0x17) or (op == 1 and ((w >> 16) & 0x1F) in (2, 3, 0x12, 0x13)) or (op == 0x11 and (w >> 21 & 0x1F) == 8 and ((w >> 16) & 3) >= 2)
        d = W(a + 4) if a + 4 < hi + 4 else 1
        if op == 3: f['jal'] += 1; f['jalnop'] += d == 0
        if isbr or lk: f['br'] += 1; f['brnop'] += d == 0
        if lk: f['likely'] += 1
        if op == 0x1C: f['mmi'] += 1
        if op in (0x1E, 0x1F): f['sqlq'] += 1
        if op == 0x11: f['cop1'] += 1
        if op == 0 and (w & 0x7FF) == 0x2D and (w >> 16 & 0x1F) == 0: f['daddu_move'] += 1
        if op == 0 and (w & 0x7FF) == 0x25 and (w >> 16 & 0x1F) == 0: f['or_move'] += 1
    return f
keys = None
for i, s in enumerate(S):
    hi = S[i + 1] if i + 1 < len(S) else CODE_HI
    f = feats(s, hi)
    if keys is None: keys = list(f); print('addr\t' + '\t'.join(keys))
    print('%06x\t' % s + '\t'.join(str(f[k]) for k in keys))
