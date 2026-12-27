"""Port census (docs/PORT-DESIGN.md sections 1 and 4): what the game code needs from outside it, from the original ELF.

  calls    every `jal` in a game function (build/labels.json 'game', all queue rows, matched or not) to a function outside the
           game: the library functions the port must provide, with call sites and callers (build/port/gen/libcalls.tsv)
  ptrs     every 4-aligned word of the data region (0x358400-0x405700) equal to a function start, classified
           (build/port/gen/codeptrs.tsv, config/port_relocs_review.tsv for the ambiguous ones):
             table      another code-pointer word within 16 bytes (scene tables, callback arrays, op tables)
             reloc-ref  alone, but its address is taken or loaded by game code (dataref.py: addr/load) and its target is never
                        called directly (only reachable through a pointer)
             lib-data   alone or in a table, but only library code references the region (CRI internals): no relocation, the
                        library is reimplemented and the trap catches a stray use
             shorts     a pair of 16-bit fields that happens to equal a function start: the target's low half is below 0x200 and at
                        least two other words within 12 bytes are non-zero pairs of shorts below 0x400 that are no code pointers
                        (UI part records: {u, v, w, h} tables; 0x3D20D4 = 0x002000E0, w 224 h 32, was relocated to a host
                        address and drew the Graphic Setting title 65520 pixels wide, 2026-12-28); never relocated
                        (static check 2026-12-28 of the 87 words: no code loads one and calls or jumps through it, or passes
                        or stores it where a function pointer is expected; 19 flagged sites all index past their table's
                        handlers or take records/coordinates, 6 words are unreferenced, 28 callees given the tables
                        contain no jalr)
             ambiguous  none of the above: an integer that may merely equal a code address; listed for review
           A relocation is applied for table and reloc-ref words (to the host function of the same symbol: game C, or the
           library function's port version or trapping stub), and for reviewed ambiguous words marked `yes` in config/port_relocs_review.tsv (columns addr, target,
           decision yes/no/?, reason; the script keeps decisions across runs). A reviewed yes/no there overrides the class of any word
           (a bitmask table whose words equal a function start, e.g. 0x3B8D04); such rows are kept with the ambiguous ones.
Function starts: build/labels.json plus every function the C units define at an address (scripts/cstarts.py: second entry
points such as script command handlers, which data tables point at).
Usage: python3 -I scripts/portcensus.py [--summary]   (needs orig/SLPS_256.60, build/labels.json, build/dataref.tsv)"""
import collections, json, os, re, struct, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ELF = open(os.path.join(R, 'orig/SLPS_256.60'), 'rb').read()
BASE = 0xFFF00   # file offset = address - BASE (one segment from 0x100000)
DLO, DHI, CODE_END = 0x358400, 0x405700, 0x358400
def W(a): return struct.unpack_from('<I', ELF, a - BASE)[0]
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cstarts
C_FUNCS = cstarts.c_functions()   # {address: C name}: every function the C units define

def labels():
    d = json.load(open(os.path.join(R, 'build/labels.json')))
    starts = sorted((int(k, 16), v) for k, v in d.items())
    false = set()
    p = os.path.join(R, 'config/false_starts.tsv')
    if os.path.exists(p):
        for l in open(p):
            m = re.match(r'\s*(0x[0-9a-fA-F]+)', l)
            if m: false.add(int(m.group(1), 16))
    starts = [(a, k) for a, k in starts if a not in false]
    have = {a for a, _ in starts}                   # entry points the C units define that labels.json does not list (cstarts.py)
    starts = sorted(starts + [(a, 'game') for a in C_FUNCS if a not in have])
    out = []
    for i, (a, k) in enumerate(starts):
        end = starts[i + 1][0] if i + 1 < len(starts) else CODE_END
        out.append((a, min(end, CODE_END), k))
    return out

def names():
    n = {}
    for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
        m = re.match(r'(\w+) = (0x[0-9A-Fa-f]+);', l)
        if m: n.setdefault(int(m.group(2), 16), m.group(1))
    for a, nm_ in C_FUNCS.items(): n.setdefault(a, nm_)
    lib = {}
    p = os.path.join(R, 'config/port_libnames.tsv')
    if os.path.exists(p):
        for l in open(p):
            c = l.rstrip('\n').split('\t')
            if len(c) >= 2 and c[0].startswith('0x'): lib[int(c[0], 16)] = c[1:]
    return n, lib

def main():
    summary = '--summary' in sys.argv
    if any(a not in ('--summary',) for a in sys.argv[1:]): print(__doc__, file=sys.stderr); sys.exit(2)
    L = labels(); N, LIB = names()
    kind = {a: k for a, e, k in L}
    owner = []   # (start, end, kind) sorted, for "which function contains address x"
    import bisect
    st = [a for a, e, k in L]
    def func_of(x):
        i = bisect.bisect_right(st, x) - 1
        return L[i] if i >= 0 and x < L[i][1] else None
    fname = lambda a: N.get(a, 'FUN_%08x' % a)

    # ---- calls
    calls = collections.defaultdict(lambda: [0, set()]); jalr = 0; jalr_funcs = set(); inner = collections.Counter()
    for a, e, k in L:
        if k != 'game': continue
        for x in range(a, e, 4):
            w = W(x)
            if w >> 26 == 3:
                t = ((x + 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
                if kind.get(t) == 'lib': calls[t][0] += 1; calls[t][1].add(a)
                elif t not in kind: inner[t] += 1
            elif w >> 26 == 0 and (w & 0x3F) == 9: jalr += 1; jalr_funcs.add(a)
    os.makedirs(os.path.join(R, 'build/port/gen'), exist_ok=True)
    with open(os.path.join(R, 'build/port/gen/libcalls.tsv'), 'w') as f:
        f.write('# generated by scripts/portcensus.py: library functions called from game code (addr, symbol, port name, subsystem, sites, callers)\n')
        for t in sorted(calls):
            ln = LIB.get(t, ['', ''])
            f.write('0x%x\t%s\t%s\t%s\t%d\t%d\n' % (t, fname(t), ln[0], ln[1] if len(ln) > 1 else '', calls[t][0], len(calls[t][1])))

    # ---- code pointers in data
    refs = collections.defaultdict(set)   # data address -> kinds of code refs ('game'/'lib')
    p = os.path.join(R, 'build/dataref.tsv')
    for l in open(p):
        c = l.rstrip('\n').split('\t')
        if len(c) < 3 or c[1] not in ('addr', 'load', 'store'): continue
        f_ = func_of(int(c[2], 16))
        refs[int(c[0], 16)].add(f_[2] if f_ else 'lib')
    ref_starts = sorted(refs)
    def region_refs(x, back=0x400):
        """kinds of code that reference the nearest referenced address at or below x (within `back` bytes): the table's base"""
        i = bisect.bisect_right(ref_starts, x) - 1
        if i >= 0 and x - ref_starts[i] <= back: return refs[ref_starts[i]]
        return set()
    called = set()
    for a, e, k in L:
        for x in range(a, e, 4):
            w = W(x)
            if w >> 26 == 3: called.add(((x + 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2))
    ptr = {x: W(x) for x in range(DLO, DHI, 4) if W(x) in kind}
    review_p = os.path.join(R, 'config/port_relocs_review.tsv')
    review = {}
    if os.path.exists(review_p):
        for l in open(review_p):
            c = l.rstrip('\n').split('\t')
            if len(c) >= 3 and c[0].startswith('0x'): review[int(c[0], 16)] = c
    rows = []; cnt = collections.Counter(); amb = []
    for x, t in sorted(ptr.items()):
        near = any(y in ptr for y in range(x - 16, x + 17, 4) if y != x)
        rk = refs.get(x, set()) | region_refs(x)
        tk = kind[t]
        small = lambda w: w != 0 and (w >> 16) < 0x400 and (w & 0xFFFF) < 0x400
        if rk and 'game' not in rk: cls = 'lib-data'
        elif (t & 0xFFFF) < 0x200 and sum(1 for y in range(x - 12, x + 16, 4) if y != x and y not in ptr and small(W(y))) >= 2:
            cls = 'shorts'
        elif near: cls = 'table'
        elif rk and t not in called: cls = 'reloc-ref'
        else: cls = 'ambiguous'
        if cls == 'ambiguous' and tk == 'lib' and review.get(x, [0, 0, '?'])[2] == '?':
            # a library target in data no game code references: whatever it is, only library code (reimplemented) could use it,
            # and a stray jump through it hits the trap with its name
            review[x] = ['0x%x' % x, '0x%x' % t, 'no', 'auto: library target, no game code references the region']
        if cls == 'ambiguous':
            d = review.get(x, [None, None, '?', ''])[2]
            reloc = d == 'yes'; amb.append((x, t, d, review.get(x, [None, None, '?', ''])[3] if x in review else ''))
        elif x in review and review[x][2] in ('yes', 'no'):    # a reviewed decision overrides the class
            reloc = review[x][2] == 'yes'; amb.append((x, t, review[x][2], review[x][3] if len(review[x]) > 3 else ''))
        else:
            reloc = cls in ('table', 'reloc-ref')   # to the host function of that name: game C, or the library's port version / trapping stub
        cnt[cls] += 1
        rows.append((x, t, fname(t), tk, cls, 'yes' if reloc else 'no'))
    with open(os.path.join(R, 'build/port/gen/codeptrs.tsv'), 'w') as f:
        f.write('# generated by scripts/portcensus.py: data words equal to a function start (data addr, target, symbol, target kind, class, relocate)\n')
        for r in rows: f.write('0x%x\t0x%x\t%s\t%s\t%s\t%s\n' % r)
    with open(review_p, 'w') as f:
        f.write('# ambiguous code-pointer words (scripts/portcensus.py): addr, target, decision (yes = relocate, no = an integer, ? = not reviewed), reason.\n'
                '# Only the decision and reason columns are kept across runs; the boot-state comparison (docs/PORT-DESIGN.md section 9) catches mistakes.\n')
        for x, t, d, why in amb:
            ctx = ' '.join('%08x' % W(y) for y in range(x - 8, x + 12, 4))
            f.write('0x%x\t0x%x\t%s\t%s\t%s %s, words around: %s\n' % (x, t, d, why or '', fname(t), kind[t], ctx) if not why else
                    '0x%x\t0x%x\t%s\t%s\n' % (x, t, d, why))
    print('library functions called from game code: %d (%d call sites); jalr: %d in %d game functions; jal to non-function addresses: %d'
          % (len(calls), sum(v[0] for v in calls.values()), jalr, len(jalr_funcs), sum(inner.values())))
    print('code-pointer words in data: %d (%s); relocated: %d; ambiguous: %d (%d reviewed)'
          % (len(rows), ', '.join('%s %d' % kv for kv in sorted(cnt.items())), sum(1 for r in rows if r[5] == 'yes'), len(amb),
             sum(1 for a in amb if a[2] in ('yes', 'no'))))
    if not summary:
        print('wrote build/port/gen/libcalls.tsv, build/port/gen/codeptrs.tsv, config/port_relocs_review.tsv')

if __name__ == '__main__':
    main()
