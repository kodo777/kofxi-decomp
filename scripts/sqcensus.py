"""Save-style census of the library labels: CodeWarrior (game) saves callee-saved registers with `sq`, the GCC-built libraries
(Sony, libc, CRI, network) with `sd` (docs/CLASSIFICATION.md, 2026-12-21 audit: 1,297 of 1,300 matched CW functions that save
s-registers are sq-only; 0 of 4,318 library ones outside the exceptions below use sq). A library-labelled function that saves an
s-register (s0-s7, fp, ra) with `sq` to the stack is probably mislabelled game code. Assumes no library was built with SN's ProDG
compiler, which also saves with `sq` (no SN/ProDG strings in the ELF; docs/CLASSIFICATION.md 'Save style').

  python3 -I scripts/sqcensus.py            list every library-labelled function with an sq save (known ones marked)
  python3 -I scripts/sqcensus.py --check    exit 1 on one not listed in config/sq_lib_known.tsv (scripts/passthrough_census.py
                                            --check runs it, so scripts/test-batch.sh does on every pass)

Function ranges: build/labels.json starts minus config/false_starts.tsv, each to the next start (code ends at 0x358400).
config/sq_lib_known.tsv: addr, reason (a reviewed exception: the function stays library).
Also the queue coverage: every game-labelled function is a docs/QUEUE.md row (any status) or inside a config/cfiles.tsv unit
(UNQUEUED lines; --check fails on any)."""
import json, os, struct, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE, CODE_HI = 0xFFF00, 0x358400
SAVED = set(range(16, 24)) | {30, 31}

def _addrs(p):
    p = os.path.join(R, p)
    return {int(l.split('\t')[0], 0) for l in open(p) if l.strip() and not l.startswith('#')} if os.path.exists(p) else set()

def run():
    elf = open(os.environ.get('ORIG', os.path.join(R, 'orig/SLPS_256.60')), 'rb').read()
    lab = json.load(open(os.path.join(R, 'build/labels.json')))
    fs = _addrs('config/false_starts.tsv')
    A = sorted(a for a in (int(k, 16) for k in lab) if a < CODE_HI and a not in fs)
    known = _addrs('config/sq_lib_known.tsv')
    lines, bad, hits = [], 0, set()
    for i, a in enumerate(A):
        if lab[hex(a)] != 'lib': continue
        e = A[i + 1] if i + 1 < len(A) else CODE_HI
        n = 0
        for p in range(a, e, 4):
            w = struct.unpack_from('<I', elf, p - BASE)[0]
            if w >> 26 == 0x1F and (w >> 21) & 31 == 29 and (w >> 16) & 31 in SAVED: n += 1   # sq sN, off(sp)
        if n:
            hits.add(a)
            if a in known: lines.append('known\t0x%X\t%d sq save(s)' % (a, n))
            else: bad += 1; lines.append('NEW\t0x%X\t%d sq save(s) in a library-labelled function: game code? (relabel in config/label_overrides.tsv, or list it in config/sq_lib_known.tsv with the reason)' % (a, n))
    for a in sorted(known - hits): lines.append('GONE\t0x%X\t(no sq save or no longer library: remove it from config/sq_lib_known.tsv)' % a)
    lines.append('# sq census: %d library function%s with sq saves, %d known, %d new' % (len(hits), '' if len(hits) == 1 else 's', len(hits & known), bad))
    # queue coverage: every game-labelled function is a docs/QUEUE.md row (any status: todo, matched, parked, deferred, failed,
    # blocked, asm-only, skip, gcc-unit, ...) or lies inside a unit of config/cfiles.tsv. A game function in neither is never
    # matched and never ported: the two UNCERTAIN runs 0x30C060/0x316BB0 (18 functions) were left out that way until 2026-12-24
    queued = set()
    qp = os.path.join(R, 'docs/QUEUE.md')
    for l in open(qp) if os.path.exists(qp) else ():
        c = [x.strip() for x in l.split('|')]
        if len(c) > 2 and c[2].startswith('0x'): queued.add(int(c[2], 16))
    units = []
    for l in open(os.path.join(R, 'config/cfiles.tsv')):
        c = l.rstrip('\n').split('\t')
        if len(c) >= 3 and c[1].startswith('0x'): units.append((int(c[1], 0), int(c[2], 0)))
    units.sort(); ulo = [u[0] for u in units]
    import bisect
    def in_unit(a):
        i = bisect.bisect_right(ulo, a) - 1
        return i >= 0 and units[i][0] <= a < units[i][1]
    lost = [a for a in A if lab[hex(a)] == 'game' and a not in queued and not in_unit(a)]
    for a in lost: lines.append('UNQUEUED\t0x%X\tgame-labelled but neither a docs/QUEUE.md row nor inside a config/cfiles.tsv unit '
                                '(scripts/gen_queue.py excluded it? give it a row: todo, or asm-only/skip/blocked with a reason)' % a)
    lines.append('# queue coverage: %d game functions, %d outside the queue and the units' % (sum(1 for a in A if lab[hex(a)] == 'game'), len(lost)))
    return lines, bad + len(lost)

if __name__ == '__main__':
    if len(sys.argv) > 1 and sys.argv[1] not in ('--check',): sys.exit(__doc__)
    l, bad = run(); print('\n'.join(l))
    sys.exit(1 if bad and '--check' in sys.argv else 0)
