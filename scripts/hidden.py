"""Find functions that are not function starts in build/labels.json (only referenced from data tables, so Ghidra and the jal scan missed them) and
sit inside the range of a labelled game function.   python3 -I scripts/hidden.py [--write]
A label range [a, next label) is walked; the function ends at the first `jr ra` (+ delay slot) that no forward branch / `j` target of the walk reaches
past. Zero words after it are padding; the next non-zero word is a candidate start. Candidates are classified:
  data     16-aligned and referenced by a word in the data/rodata area (callback / vtable entry): accepted
  codeptr  16-aligned, its address is built in code (lui + addiu/ori: a function pointer): accepted
  prologue 16-aligned, starts with `addiu sp,sp,-N` (a real prologue) but no data reference: accepted
  jtcase   referenced from a table that code inside the parent loads (a switch case body after the last jr ra): not a function
  leaf     16-aligned, neither: reported only (could be dead code or a jump-table case body)
  unaligned not 16-aligned (shared tail or an 8-mod-16 library piece): reported only
Prints a summary; --write puts the accepted ones into config/extra_starts.tsv (addr, parent, kind, size). Reads the ELF and build/labels.json only.
--write merges: every existing row is kept and only new accepted starts are added. Rows of kind `manual` are added by hand: starts this walk gets wrong, e.g. 0x196680..0x196740,
16-byte `j f; nop` callbacks of a table (0x366040) that their parent calls through `jalr` (classified jtcase), and the two functions they reach."""
import os, json, struct, sys
OFF = 0xFFF00; CODE_HI = 0x358400; DATA_LO = 0x358400
e = open(os.environ.get('ORIG', 'orig/SLPS_256.60'), 'rb').read()
W = lambda a: struct.unpack_from('<I', e, a - OFF)[0]
lab = json.load(open('build/labels.json')); A = sorted(int(k, 16) for k in lab)
end = {A[i]: (A[i + 1] if i + 1 < len(A) else CODE_HI) for i in range(len(A))}
DEND = len(e) + OFF - 3
ptrs = {a: W(a) for a in range(DATA_LO, DEND, 4) if 0x100000 <= W(a) < CODE_HI}   # every code-pointing word outside the code area
dataword = set(ptrs.values())
where = {}
for d, v in ptrs.items(): where.setdefault(v, []).append(d)
refs = sorted((int(l.split('\t')[0], 16), int(l.split('\t')[2], 16)) for l in open('build/dataref.tsv'))   # (data address, referencing code address)
import bisect
def table_of(d):   # [start, end) of the run of consecutive code pointers around data word d
    s_ = d
    while s_ - 4 in ptrs: s_ -= 4
    e_ = d + 4
    while e_ in ptrs: e_ += 4
    return s_, e_
def jumptable_of(p, par, hi):   # True if a table holding p is loaded by code inside the parent's own range [par, hi)
    for d in where.get(p, ()):
        ts, te = table_of(d); i = bisect.bisect_left(refs, (ts - 0x400, 0))
        while i < len(refs) and refs[i][0] < te:
            if ts - 0x400 <= refs[i][0] < te and par <= refs[i][1] < hi and refs[i][0] >= ts - 0x400: return True
            i += 1
    return False
codeptr = set()   # code addresses built in code by lui + addiu/ori (function pointers handed to registration calls)
_lui = {}
for _p in range(0x100000, CODE_HI, 4):
    _w = W(_p); _op = _w >> 26; _rt = (_w >> 16) & 31; _rs = (_w >> 21) & 31
    if _op == 0x0F: _lui[_rt] = (_w & 0xFFFF, _p)
    elif _op in (9, 13) and _rs in _lui and _p - _lui[_rs][1] <= 64:
        _i = _w & 0xFFFF; _i -= 0x10000 if _op == 9 and _i & 0x8000 else 0; _v = ((_lui[_rs][0] << 16) + _i) & 0xFFFFFFFF
        if 0x100000 <= _v < CODE_HI: codeptr.add(_v)
def target(p, w):
    op = w >> 26
    br = op in (4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17) or (op == 1 and ((w >> 16) & 0x1F) in (0, 1, 2, 3, 0x10, 0x11, 0x12, 0x13)) or (op == 0x11 and (w >> 21) & 0x1F == 8)
    if br:
        imm = w & 0xFFFF; imm -= 0x10000 if imm & 0x8000 else 0; return p + 4 + imm * 4
    if op == 2: return (p & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
    return None
def walk(s, hi):
    """end of the function starting at s (exclusive, after the delay slot), within [s, hi)"""
    p = s; reach = s
    while p < hi:
        w = W(p); t = target(p, w)
        if t is not None and p < t < hi: reach = max(reach, t)
        if w == 0x03E00008 and p + 8 > reach: return p + 8      # jr ra, nothing reaches beyond
        p += 4
    return hi
found = []; parents = 0
for a in A:
    if lab[hex(a)] != 'game' or a % 16: continue
    hi = end[a]; s = a; first = True
    while True:
        f = walk(s, hi)
        p = f
        while p < hi and W(p) == 0: p += 4
        if p >= hi: break
        if first: parents += 1; first = False
        w0 = W(p); kind = ('jtcase' if p in dataword and jumptable_of(p, a, hi) else 'data' if p in dataword else 'codeptr' if p in codeptr else 'prologue' if w0 >> 16 == 0x27BD and w0 & 0x8000 else 'leaf') if p % 16 == 0 else 'unaligned'
        found.append((p, a, kind)); s = p
rows = []
for i, (p, par, kind) in enumerate(found):
    nxt = next((q for q, pa, _ in found[i + 1:] if pa == par), end[par]); rows.append((p, par, kind, walk(p, nxt) - p, nxt - p))
by = {}
for r in rows: by.setdefault(r[2], []).append(r)
print('game-labelled functions with code after their real end: %d; hidden pieces: %d' % (parents, len(rows)))
for k in ('data', 'codeptr', 'prologue', 'jtcase', 'leaf', 'unaligned'):
    v = by.get(k, []); print('  %-9s %4d pieces, %6d function bytes (%d incl. padding)' % (k, len(v), sum(r[3] for r in v), sum(r[4] for r in v)))
if '--write' in sys.argv:
    # merge, never drop: the walk runs over the current labels, which already contain every start recorded earlier, so a start found before is
    # not found again; every existing row (and every `manual` row) is kept as it is and only new accepted starts are added
    acc = [r for r in rows if r[2] in ('data', 'codeptr', 'prologue')]
    P = 'config/extra_starts.tsv'
    lines = open(P).read().splitlines(True) if __import__('os').path.exists(P) else []
    if not lines or not lines[0].startswith('#'):
        lines.insert(0, '# addr\tparent\tkind\tsize : real function starts missed by Ghidra/jal scan (scripts/hidden.py --write); fingerprint.py adds them to the function starts\n')
    have = {int(l.split('\t')[0], 16) for l in lines if l.strip() and not l.startswith('#')}
    import csv
    units = [(int(r[1], 0), int(r[2], 0), r[0]) for r in csv.reader(open('config/cfiles.tsv'), delimiter='\t') if len(r) > 2 and r[1].startswith('0x')]
    inunit = lambda a: next((u for lo, hi, u in units if lo <= a < hi), None)
    new = [r for r in acc if r[0] not in have and not inunit(r[0])]
    for r in acc:   # a matched unit's C already holds these: left alone (a split would re-split a matched unit)
        if r[0] not in have and inunit(r[0]): print('  not added: 0x%x is inside the C unit %s' % (r[0], inunit(r[0])))
    with open(P, 'w') as f:
        f.writelines(lines)
        for p, par, k, sz, _ in new: f.write('0x%x\t0x%x\t%s\t%d\n' % (p, par, k, sz))
    print('wrote %s: %d starts kept, %d added' % (P, len(have), len(new)))
else:
    for r in rows[:15]: print('  0x%x in 0x%x %-9s %d bytes' % (r[0], r[1], r[2], r[3]))
    print('  ... (--write records the data/prologue ones)')
