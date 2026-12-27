"""Matched functions most similar to a given one, by their target code (orig/SLPS_256.60), as references for matching it.

Each function's words become a sequence of normalised opcodes: the mnemonic only (primary opcode plus the funct/fmt/sub-op
fields that pick it), registers, immediates, offsets and call targets dropped, so relocations do not matter. Two
sequences are compared by Levenshtein distance normalised to 0..1 (score = 1 - distance / longer length, as
ethteck/coddog does), computed with the bit-parallel algorithm of Myers/Hyyro on Python ints (one pass of a few
big-int operations per word of the second sequence). A cheap prefilter skips pairs that cannot be close: length ratio
below --min-ratio (default 0.5), a call count that differs by more than half (at least 2 apart), and a different fpu flag
(dropped again when it leaves fewer than N candidates). Candidates are the `matched` rows of docs/QUEUE.md whose C is
found in src/ (a definition of the row's name); the query itself is never listed.

Usage: python3 -I scripts/similar.py ADDR [-n N] [--c K] [--max-chars C] [--min-ratio R] [--no-fpu]
         print the top N (default 5): score, address, name, size, src path; --c K also prints the C of the top K
         (each cut at --max-chars, default 6000, with a marker)
       python3 -I scripts/similar.py --open [-n N] [-j J]
         every open row (parked, deferred, failed, todo, retry): top N each -> build/similar_open.tsv
         (addr, rank, score, ref addr, ref name, src), J processes (default 4); SIMILAR_EXTRA=FILE appends FILE's 0x rows (a test stand-in)
       python3 -I scripts/similar.py --brief ADDR [-n 3]
         one line per hit, for fn.py info / brief
       python3 -I scripts/similar.py --prompt ADDR [--c 2] [--max-chars 4000] [--min-score 0.45]
         the parked-tier prompt section: a heading and the C of the top K scoring at least --min-score, empty output if none
         (a check of 20 matched functions: hits >= 0.45 were the same helper family; below 0.4 mostly generic look-alikes)"""
import os, re, sys, struct, glob
from concurrent.futures import ProcessPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ELF = os.path.join(ROOT, 'orig', 'SLPS_256.60')
OPEN = ('parked', 'deferred', 'failed', 'todo', 'retry')

def usage(msg=None):
    if msg: print('similar.py: ' + msg, file=sys.stderr)
    print(__doc__, file=sys.stderr); sys.exit(2)

# ---------------------------------------------------------------- ELF and decoding
def load_text():
    d = open(ELF, 'rb').read()
    phoff, = struct.unpack_from('<I', d, 28); phentsz, phnum = struct.unpack_from('<HH', d, 42)
    segs = []
    for i in range(phnum):
        t, off, va, pa, fsz = struct.unpack_from('<5I', d, phoff + i * phentsz)
        if t == 1 and fsz: segs.append((va, off, fsz))
    return d, segs

def words(d, segs, addr, size):
    for va, off, fsz in segs:
        if va <= addr and addr + size <= va + fsz:
            o = off + addr - va
            return struct.unpack_from('<%dI' % (size // 4), d, o)
    return ()

FPU_OPS = {0x11, 0x31, 0x39}                 # COP1, lwc1, swc1
def token(w):
    if w == 0: return ('nop',)
    op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; fn = w & 63; sa = (w >> 6) & 31
    if op == 0: return ('sp', fn)
    if op == 1: return ('ri', rt)
    if op == 0x10: return ('c0', rs, fn if rs == 0x10 else 0)
    if op == 0x11: return ('c1b', rt & 1) if rs == 8 else ('c1', rs, fn if rs in (0x10, 0x14) else 0)
    if op == 0x12: return ('c2', rs, fn if rs >= 0x10 else 0)
    if op == 0x1c: return ('mmi', fn, sa if fn in (0x08, 0x09, 0x28, 0x29) else 0)
    return ('op', op)

def is_call(w):
    op = w >> 26
    return op == 3 or (op == 0 and (w & 63) == 9)

# ---------------------------------------------------------------- queue and sources
def queue_rows():
    rows = []
    for l in open(os.path.join(ROOT, 'docs', 'QUEUE.md')):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 9 and c[1].isdigit() and c[2].startswith('0x') and c[4].isdigit():
            rows.append((int(c[2], 16), c[3], int(c[4]), c[8]))
    return rows

DEF = re.compile(r'^[A-Za-z_][^;{}()=]*?\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{', re.M)
def src_index():
    """name -> src path (relative), from function definitions in src/**/*.c"""
    idx = {}
    for p in sorted(glob.glob(os.path.join(ROOT, 'src', '**', '*.c'), recursive=True)):
        try: t = open(p, errors='replace').read()
        except OSError: continue
        for m in DEF.finditer(t):
            idx.setdefault(m.group(1), os.path.relpath(p, ROOT))
    return idx

def c_of(path, name, max_chars):
    t = open(os.path.join(ROOT, path), errors='replace').read()
    for m in DEF.finditer(t):
        if m.group(1) != name: continue
        # start at the line of the definition, include a comment block right above it
        s = t.rfind('\n', 0, m.start()) + 1
        i = m.end(); depth = 1
        while i < len(t) and depth:
            ch = t[i]
            if ch == '{': depth += 1
            elif ch == '}': depth -= 1
            i += 1
        body = t[s:i]
        if len(body) > max_chars: body = body[:max_chars] + '\n    /* ... cut at %d of %d chars ... */\n' % (max_chars, len(body))
        return body
    return None

# ---------------------------------------------------------------- distance
def lev(a, b):
    """Levenshtein distance of two int sequences, bit-parallel (Myers 1999 / Hyyro 2001)."""
    if len(a) < len(b): a, b = b, a
    m = len(a)
    if not m: return len(b)
    if not b: return m
    peq = {}
    for i, c in enumerate(a): peq[c] = peq.get(c, 0) | (1 << i)
    full = (1 << m) - 1; top = 1 << (m - 1)
    pv = full; mv = 0; score = m
    for c in b:
        eq = peq.get(c, 0)
        xv = eq | mv
        xh = (((eq & pv) + pv) ^ pv) | eq
        ph = mv | (~(xh | pv) & full)
        mh = pv & xh
        if ph & top: score += 1
        elif mh & top: score -= 1
        ph = ((ph << 1) | 1) & full
        mh = (mh << 1) & full
        pv = mh | (~(xv | ph) & full)
        mv = ph & xv
    return score

# ---------------------------------------------------------------- the corpus
class Corpus:
    def __init__(self):
        d, segs = load_text()
        self.rows = queue_rows()
        self.byaddr = {a: (n, s, st) for a, n, s, st in self.rows}
        tok = {}
        self.seq = {}; self.calls = {}; self.fpu = {}
        for a, n, s, st in self.rows:
            w = words(d, segs, a, s)
            if not w: continue
            self.seq[a] = [tok.setdefault(token(x), len(tok)) for x in w]
            self.calls[a] = sum(1 for x in w if is_call(x))
            self.fpu[a] = any((x >> 26) in FPU_OPS for x in w)
        idx = src_index()
        self.refs = []   # (addr, name, src)
        for a, n, s, st in self.rows:
            if st == 'matched' and a in self.seq and n in idx: self.refs.append((a, n, idx[n]))

    def similar(self, addr, n=5, min_ratio=0.5, fpu=True):
        if addr not in self.seq: return []
        q = self.seq[addr]; lq = len(q); cq = self.calls[addr]; fq = self.fpu[addr]
        def cands(use_fpu):
            out = []
            for a, name, src in self.refs:
                if a == addr: continue
                s = self.seq[a]; ls = len(s)
                if min(lq, ls) < min_ratio * max(lq, ls): continue
                c = self.calls[a]
                if abs(c - cq) > max(2, max(c, cq) // 2): continue
                if use_fpu and self.fpu[a] != fq: continue
                out.append((a, name, src))
            return out
        cs = cands(fpu)
        if fpu and len(cs) < n: cs = cands(False)
        scored = []
        for a, name, src in cs:
            s = self.seq[a]; lm = max(lq, len(s))
            # lower bound on the distance: the length difference; skip when even that cannot reach the current top n
            if len(scored) >= n:
                scored.sort(key=lambda r: -r[0]); scored = scored[:n]
                if 1 - abs(lq - len(s)) / lm <= scored[-1][0]: continue
            scored.append((1 - lev(q, s) / lm, a, name, src))
        scored.sort(key=lambda r: (-r[0], r[1]))
        return scored[:n]

def _open_job(args):
    a, n = args
    return a, CORPUS.similar(a, n)

CORPUS = None
def _init():
    global CORPUS
    CORPUS = Corpus()

def main():
    av = sys.argv[1:]
    if not av or av[0] in ('-h', '--help'): usage()
    def opt(name, default, conv):
        if name in av:
            i = av.index(name)
            if i + 1 >= len(av): usage(name + ' needs a value')
            v = av[i + 1]; del av[i:i + 2]
            try: return conv(v)
            except ValueError: usage('bad value for %s: %s' % (name, v))
        return default
    n = opt('-n', None, int); k = opt('--c', None, int); maxc = opt('--max-chars', None, int)
    ratio = opt('--min-ratio', 0.5, float); jobs = opt('-j', 4, int); minsc = opt('--min-score', None, float)
    nofpu = '--no-fpu' in av; av = [x for x in av if x != '--no-fpu']
    mode = None
    for m in ('--open', '--brief', '--prompt'):
        if m in av: mode = m; av.remove(m)
    if mode == '--open':
        if av: usage('--open takes no address')
        n = n or 5
        c = Corpus()
        todo = [a for a, nm, s, st in c.rows if st in OPEN and a in c.seq]
        with ProcessPoolExecutor(jobs, initializer=_init) as ex:
            res = list(ex.map(_open_job, [(a, n) for a in todo]))
        os.makedirs(os.path.join(ROOT, 'build'), exist_ok=True)
        out = os.path.join(ROOT, 'build', 'similar_open.tsv')
        with open(out, 'w') as f:
            f.write('addr\trank\tscore\tref_addr\tref_name\tsrc\n')
            for a, hits in res:
                for i, (sc, ra, rn, rs) in enumerate(hits):
                    f.write('0x%x\t%d\t%.3f\t0x%x\t%s\t%s\n' % (a, i + 1, sc, ra, rn, rs))
            if os.environ.get('SIMILAR_EXTRA'):   # test stand-in (scripts/test-batch.sh, re-eligibility): rows of a synthetic sibling, appended as given
                f.writelines(l for l in open(os.environ['SIMILAR_EXTRA']) if l.startswith('0x'))
        print('%s: %d open rows' % (os.path.relpath(out, ROOT), len(res))); return
    if len(av) != 1: usage('one ADDR expected')
    try: addr = int(av[0], 16)
    except ValueError: usage('bad address: ' + av[0])
    c = Corpus()
    if addr not in c.byaddr: print('similar.py: 0x%x is not a row of docs/QUEUE.md' % addr, file=sys.stderr); sys.exit(1)
    if mode == '--brief':
        for sc, a, name, src in c.similar(addr, n or 3, ratio, not nofpu):
            print('  %.3f  0x%06x %-34s %5d  %s%s' % (sc, a, name, c.byaddr[a][1], src, '' if sc >= 0.45 else '   (weak)'))
        return
    if mode == '--prompt':
        k = 2 if k is None else k; maxc = maxc or 4000
        hits = [h for h in c.similar(addr, max(k, 1), ratio, not nofpu)[:k] if h[0] >= (0.45 if minsc is None else minsc)]
        if not hits: return
        print('## Matched functions with the most similar target code (byte-identical C; references for idioms, types and declaration order)')
        print('Similarity: normalised opcode sequence (registers/immediates/relocations stripped), 1.0 = same instruction sequence.')
        for sc, a, name, src in hits:
            body = c_of(src, name, maxc)
            if body is None: continue
            print('\n### %s (0x%X, %d bytes, %s), similarity %.3f\n```c\n%s```' % (name, a, c.byaddr[a][1], src, sc, body if body.endswith('\n') else body + '\n'))
        return
    hits = c.similar(addr, n or 5, ratio, not nofpu)
    nm, sz, st = c.byaddr[addr]
    print('0x%x %s (%d bytes, %s): %d candidates in the corpus' % (addr, nm, sz, st, len(c.refs)))
    for sc, a, name, src in hits:
        print('  %.3f  0x%06x %-34s %5d  %s' % (sc, a, name, c.byaddr[a][1], src))
    for sc, a, name, src in hits[:k or 0]:
        print('\n/* ---- %s (0x%X), similarity %.3f, %s ---- */' % (name, a, sc, src))
        print(c_of(src, name, maxc or 6000) or '(definition not found)')

if __name__ == '__main__':
    main()
