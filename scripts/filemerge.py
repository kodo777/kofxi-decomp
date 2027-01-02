"""Merge consecutive matched C units into one source file (a candidate original file from scripts/filesplit.py) and verify it.

  python3 -I scripts/filemerge.py START END [--name UNIT] [--keep-on-fail] [--no-strings] [--classify]
START..END must be covered exactly by consecutive config/cfiles.tsv units whose functions are all `matched`.
The merged file gets the first unit's name (or --name), every unit's header lines once (in order) and the function bodies
in address order; every comment is kept (the comment block above a function stays with it; a merge that would lose one is refused). String literals: `extern char s_xxxxxx[];` strings used only by functions inside the range become C literals,
(`#pragma readonly_strings on` is the build default, src/symbols.h: CW emits them as .rodata, one section per string, deduplicated, 8-aligned or
16-aligned when longer than 16 bytes, in order of first use; that reproduces the original string pools), and the
merged unit owns the pool's address range. Then `make split` + `make -s verify`. On a DIFFERENT image the change is undone
(git restore of the touched files) unless --keep-on-fail. --classify: only the string-pool check (prints BOUNDARY/POOL OK), nothing changed. Prints a one-line result; exit 0 = MATCH, 1 = different, 2 = refused.
Run it in a scratch worktree (it edits config/cfiles.tsv, src/, docs/QUEUE.md notes)."""
import bisect, collections, os, re, subprocess, sys

def die(msg, code=2): print('REFUSED: ' + msg); sys.exit(code)
a = [x for x in sys.argv[1:] if not x.startswith('--')]
if len(a) < 2: die('usage: filemerge.py START END [--name UNIT] [--keep-on-fail] [--no-strings] [--classify]')
START, END = int(a[0], 0), int(a[1], 0)
NAME = sys.argv[sys.argv.index('--name') + 1] if '--name' in sys.argv else None
elf = open(os.environ.get('ORIG', 'orig/SLPS_256.60'), 'rb').read()
B = lambda x: elf[x - 0xFFF00]

rows = open('config/cfiles.tsv').read().split('\n')
U = []                                     # (row index, name, start, end, extra ranges)
for i, l in enumerate(rows):
    r = l.split('\t')
    if len(r) >= 3 and r[1].startswith('0x'):
        s, e = int(r[1], 16), int(r[2], 16)
        if s < END and e > START: U.append((i, r[0], s, e, [int(x, 16) for x in r[3:] if x.startswith('0x')]))
U.sort(key=lambda u: u[2])
if U and U[-1][3] > END: END = U[-1][3]     # END may be the last function's end; the unit ends at the next function start
if not U or U[0][2] != START or U[-1][3] != END or any(U[k][3] != U[k + 1][2] for k in range(len(U) - 1)):
    die('0x%X-0x%X is not covered exactly by consecutive C units: %s' % (START, END, ' '.join('%s[0x%X-0x%X]' % (u[1], u[2], u[3]) for u in U)))
if len(U) < 2: die('only one unit in the range')
Q = {}
for l in open('docs/QUEUE.md'):
    c = [x.strip() for x in l.split('|')]
    if len(c) > 9 and c[1].isdigit(): Q[int(c[2], 16)] = c[8]
notm = [hex(x) for x in Q if START <= x < END and Q[x] != 'matched']
if notm: die('functions in the range not matched: ' + ' '.join(notm))
srcs = ['src/%s.c' % u[1] for u in U]
for p in srcs:
    if not os.path.exists(p): die(p + ' missing')
    if 'build/asm_inc' in open(p).read() or 'INCLUDE_ASM' in open(p).read(): die(p + ' has INCLUDE_ASM pieces (library code inside the unit): not merged by this tool')

# code references into the data region, by function (strings used only inside the range)
F = sorted(int(f.split('\t')[0], 16) for f in open('build/fp.tsv') if not f.startswith('addr'))
def fstart(x): return F[bisect.bisect_right(F, x) - 1]
users = collections.defaultdict(set)
for l in open('build/dataref.tsv'):
    d, k, fr, op = l.rstrip('\n').split('\t'); users[int(d, 16)].add(fstart(int(fr, 16)))
def cstring(x):
    out = []
    while B(x) != 0:
        c = B(x)
        out.append('\\"' if c == 0x22 else '\\\\' if c == 0x5C else chr(c) if 32 <= c < 127 else '\\n' if c == 10 else '\\t' if c == 9 else '\\%03o' % c)
        x += 1
    return '"' + ''.join(out) + '"', x + 1     # literal, end (after the NUL)

CM = re.compile(r'/\*(?:[^*]|\*(?!/))*\*/')          # one C comment (no nesting)
def cnorm(c): return re.sub(r'\s+', ' ', c)
def statements(head):   # split a unit's header into statements (preprocessor lines, comments, `;`-terminated declarations at brace depth 0)
    out, cur, depth, com = [], [], 0, []      # com: lines of a comment spanning several lines
    for l in head.split('\n'):
        s = l.strip()
        if com or (not cur and s.startswith('/*') and '*/' not in s):     # a comment over several lines is one statement
            com.append(l)
            if '*/' in s: out.append('\n'.join(com)); com = []
            continue
        if not cur and (not s or s.startswith('#') or (s.startswith('/*') and s.endswith('*/') and not CM.sub('', s).strip())):
            if s: out.append(l)
            continue
        cur.append(l); code = CM.sub('', l); depth += code.count('{') - code.count('}')
        if depth == 0 and code.strip().endswith(';'): out.append('\n'.join(cur)); cur = []
    if com: out.append('\n'.join(com))
    if cur: out.append('\n'.join(cur))
    return out
def ident(stmt):          # declared identifier of a simple extern declaration, else None
    m = re.match(r'\s*extern\s+[^;{(]*\(\s*\*+\s*(\w+)\s*(?:\[[^\]]*\]\s*)*\)\s*\(', stmt)   # a function pointer (or table of them):
    if m: return (m.group(1), False)                                                              # `T (*name[])(...)` is an object (2027-01-01)
    m = re.match(r'\s*extern\s+[^;{]*?\b(\w+)\s*(\(|\[|;)', stmt)
    if m: return (m.group(1), m.group(2) == '(')
    m = re.match(r'\s*(?!typedef|struct\b|union\b|enum\b|static\b|#)[A-Za-z_][\w \*]*?\b(\w+)\s*\([^{;]*\)\s*;', stmt, re.S)   # prototype without `extern`
    return (m.group(1), True) if m else (None, None)
def norm(h): return re.sub(r'\s+', ' ', re.sub(r'/\*.*?\*/', '', h, flags=re.S)).strip()   # comparison form: no comments, one space
def split_decl(stmt):    # `extern T a[], *b, c;` -> one declaration per name (functions and initialisers are left alone)
    m = re.match(r'\s*extern\s+((?:const\s+|volatile\s+|unsigned\s+|signed\s+|struct\s+)*\w+)\s+([^;(){}=]+);\s*(/\*.*\*/)?\s*$', stmt, re.S)
    if not m or ',' not in m.group(2): return [stmt]
    items = [x.strip() for x in m.group(2).split(',')]
    if not all(re.match(r'^\**\s*\w+\s*(\[[^\]]*\])*$', x) for x in items): return [stmt]
    out = ['extern %s %s;' % (m.group(1), x) for x in items]
    if m.group(3): out.append(m.group(3))    # the trailing comment, kept as its own statement
    return out
# dead-stripped stand-ins (scripts/dstrip.py, docs/TOOLS.md "Dead-stripped functions"): a unit's `#ifdef __MWERKS__` block with a
# static dstrip_ function goes with that unit's body (not the merged header). One per merged file: the first in address order stays in
# front of its unit's function (its compiler state carries on to the later ones); a later identical block is dropped, a different one
# with the same name is refused; make verify decides whether the later units still match.
DSTRIP = re.compile(r'^#ifdef __MWERKS__\n(?:[ \t]*/\*(?:[^*]|\*(?!/))*\*/[ \t]*\n)*static\b[^\n;{]*\b(dstrip_\w+)\s*\([^;{]*\)\s*\{.*?^\}\n#endif\n\n?', re.M | re.S)
dstrip_kept = {}
heads, bodies, seen = [], [], set()
allc = []                                    # every comment of every unit: each must be in the merged file (checked below)
# rename-outs (2026-12-29, docs/CONSOLIDATION.md "Blockers"): a unit that keeps its own declaration of a name symbols.h also declares
# renames the shared one out of the way: `#define X X_shared_h` / `#include "symbols.h"` / `#undef X`. The merged file keeps one
# #include, so every unit's pairs are gathered here and put around it (defines before, undefs right after, deduplicated); two units
# renaming one name to different targets, or keeping different own declarations of a renamed name, are refused.
RENAME = re.compile(r'^\s*#define\s+(\w+)\s+(\1_\w*h)\b')   # X_shared_h, X_symbols_h, X_funcs_h, X_h
renames, rdefs, rundefs = {}, [], []
def keep(d):                                 # one header statement, deduplicated: comments by their text, code by norm()
    s = d.strip()
    m = RENAME.match(s)
    if m:
        if m.group(1) in renames and renames[m.group(1)] != m.group(2): die('%s renamed to %s and to %s by two units' % (m.group(1), renames[m.group(1)], m.group(2)))
        if m.group(1) not in renames: renames[m.group(1)] = m.group(2); rdefs.append(d)
        return
    m = re.match(r'^\s*#undef\s+(\w+)\s*$', s)
    if m and m.group(1) in renames:
        if m.group(1) not in {re.match(r'\s*#undef\s+(\w+)', u).group(1) for u in rundefs}: rundefs.append(d)
        return
    if s.startswith('#') and not s.startswith('#include'):   # #pragma/#define/#undef/#if change state: each unit's stays where it is
        heads.append(d); return                                 # (a second `#pragma pack(1)` ... `#pragma pack()` pair dropped as a
    k = ('c', cnorm(s)) if not CM.sub('', d).strip() else norm(d)   # duplicate left its struct unpacked, 2026-12-08)
    if k not in seen: seen.add(k); heads.append(d)
for p in srcs:
    t = open(p).read(); allc += [cnorm(c) for c in CM.findall(t)]
    ds = []
    for dm in list(DSTRIP.finditer(t))[::-1]:
        t = t[:dm.start()] + t[dm.end():]
        if dm.group(1) not in dstrip_kept: ds.insert(0, dm.group(0))
        elif norm(dstrip_kept[dm.group(1)]) != norm(dm.group(0)): die('%s: %s differs from the one in an earlier unit' % (p, dm.group(1)))
    for d in ds: dstrip_kept[DSTRIP.match(d).group(1)] = d
    if 'dstrip_' in CM.sub('', t): die(p + ': a dstrip_ name outside a dead-stripped stand-in block (#ifdef __MWERKS__ ... #endif)')
    # a K&R-style definition (`f(a, b) void *a; int b; {`, 2027-01-01) has its parameter declarations between `)` and `{`
    m = re.search(r'^(?!extern|typedef|#)(?:PORT_TYPE\(\w+\)\s*\**\s*\w+|[A-Za-z_][\w \*]*\b\w+)\s*\([^;{]*\)(?:\s*(?:/\*(?:[^*]|\*(?!/))*\*/|[A-Za-z_][\w \*,\[\]]*;))*\s*\{', t, re.M)   # PORT_TYPE(t): include/port.h
    if not m: die('no function definition found in ' + p)
    # the comment block directly above the first function (its name line, its desc, over one or several lines) goes with the body
    # and so do #pragma lines among those comments or directly above it (a unit's `#pragma push` / setting for its first
    # function: in the head they would reach every function of the merged file, 2027-01-01)
    blk = re.search(r'(?:^[ \t]*(?:/\*(?:[^*]|\*(?!/))*\*/|#pragma\b[^\n]*)[ \t]*\n)*\Z', t[:m.start()], re.M)
    head, body = t[:blk.start()], t[blk.start():]
    for l in statements(head):
        for d in split_decl(l):
            if CM.search(d) and '{' not in d and CM.sub('', d).strip():   # a declaration with comments: the comments become statements of their own
                keep(CM.sub('', d).strip()); [keep(c) for c in CM.findall(d)]
            else: keep(d)
    bodies.append((''.join(ds) + body).strip('\n'))
text = '\n'.join(bodies)
lits, strs = {}, []
if '--no-strings' not in sys.argv:
    for s in sorted(set(re.findall(r'\bextern\s+(?:const\s+)?char\s+(s_[0-9a-f]{6})\s*\[\s*\]\s*;', '\n'.join(heads)))):
        x = int(s[2:], 16)
        if not users[x] or not all(START <= f < END for f in users[x]): continue     # used outside the range: stays extern
        lit, e = cstring(x)
        # CW aligns a literal of <= 4 bytes to 4, 5..16 bytes to 8: an 8-aligned short string with a free (zero) 4-aligned slot just
        # before it was at least 5 bytes in the original, so it is padded with NULs to 5 (0x33C9C0's ">" at 0x404E68, 2027-01-01)
        if e - x <= 4 and x % 8 == 0 and all(B(a) == 0 for a in range(x - 4, x)) and all(B(a) == 0 for a in range(e, x + 5)):
            lit = lit[:-1] + '\\0' * (x + 5 - e) + '"'; e = x + 5
        lits[s] = lit; strs.append((x, e))
strs.sort()
ranges = []
# string pool check (2026-12-30): the pool must be exactly these strings, only zero padding between them. Non-zero bytes between
# them are classified by who references them (build/dataref.tsv):
#   inside  - every reference comes from a function inside the range: the same file's data in another section order. The strings
#             stay extern (as --no-strings): the bytes stay where they are, the merge goes on.
#   outside - some reference comes from code outside the range: the file boundary may be wrong. Refused with `BOUNDARY:`
#             (mergetier lists it in docs/MERGE-REVIEW.md), no merge.
#   unreferenced - no code reference and no data pointer into it: usually the tail of an item a unit declared as an s_ string (a
#             table whose first byte is 0, 2026-12-30). No evidence about the boundary: treated like inside (strings extern), named.
# Bytes reached only through a pointer in data (a `char *tbl[]` of strings) have no code reference: a data word pointing into the
# gap counts as a reference by the users of the item that holds the word (the nearest referenced address at or below it, 4 KB at most).
# A gap of zero bytes is classified the same way when code references an address in it (an empty string "" of another file).
# Strings far apart (a gap over POOL_GAP bytes) are separate pools, not interleaving: their strings stay extern, the merge goes on.
POOL_GAP = 0x100
DK = sorted(users)
_ptr = None
def ptr_words():
    global _ptr
    if _ptr is None:
        _ptr = collections.defaultdict(list)
        lo, hi = strs[0][0], strs[-1][1]
        for off in range(0, len(elf) - 3, 4):
            w = int.from_bytes(elf[off:off + 4], 'little')
            if lo <= w < hi: _ptr[w].append(off + 0xFFF00)
    return _ptr
def gap_refs(lo, hi):
    refs = {d: set(users[d]) for d in DK[bisect.bisect_left(DK, lo):bisect.bisect_left(DK, hi)]}
    for w, locs in ptr_words().items():
        if lo <= w < hi:
            for loc in locs:
                i = bisect.bisect_right(DK, loc) - 1
                if i >= 0 and loc - DK[i] < 0x1000: refs.setdefault(w, set()).update(users[DK[i]])
    return refs
if strs:
    pos, gaps, far = strs[0][0], [], []
    for x, e in strs:
        if x - pos > POOL_GAP: far.append((pos, x))
        elif any(B(y) for y in range(pos, x)) or any(users[d] for d in DK[bisect.bisect_left(DK, pos):bisect.bisect_left(DK, x)]):
            gaps.append((pos, x))     # non-zero bytes, or a referenced item of zero bytes (an empty string: 0x3DC650, 2027-01-02)
        pos = e
    if far and not gaps:
        print('note: strings in %d separate pools (gaps %s): strings kept extern' % (len(far) + 1, ' '.join('0x%X-0x%X' % g for g in far)))
        lits, strs = {}, []
    elif gaps:
        kinds = []
        for lo, hi in gaps:
            refs = gap_refs(lo, hi)
            fr = set().union(*refs.values()) if refs else set()
            out = sorted(f for f in fr if not START <= f < END)
            nz = [y for y in range(lo, hi) if B(y)]
            unref = [y for y in nz if not any(d <= y for d in refs if refs[d])]   # non-zero bytes before the first referenced item
            kinds.append(('outside' if out else 'unreferenced' if not fr or unref else 'inside', lo, hi, out))
        if any(k == 'outside' for k, _, _, _ in kinds):
            print('BOUNDARY: string pool 0x%X-0x%X: %s' % (strs[0][0], strs[-1][1], '; '.join(
                '0x%X-0x%X %s%s' % (lo, hi, k, (' (used by %s)' % ' '.join('0x%X' % f for f in out[:6])) if out else '') for k, lo, hi, out in kinds if k != 'inside')))
            die('string pool interleaved with data used outside the range: the file boundary may be wrong; listed for review, not merged')
        print('note: string pool 0x%X-0x%X interleaved with data %s%s: strings kept extern' % (strs[0][0], strs[-1][1], '; '.join(
            '0x%X-0x%X %s' % (lo, hi, 'used only inside the range' if k == 'inside' else 'no reference (the tail of an item declared as a string, a table?)')
            for k, lo, hi, _ in kinds), ', and %d separate pools' % (len(far) + 1) if far else ''))
        lits, strs = {}, []
if strs:
    ranges.append((strs[0][0], (strs[-1][1] + 3) & ~3))
if '--classify' in sys.argv: print('POOL OK: %s' % ('%d string literal(s) from one pool' % len(lits) if lits else 'strings kept extern or none')); sys.exit(0)
if any(x >= 0x405700 for u in U for x in u[4]): die('a unit owns a .bss range (scripts/bssplace.py): merging such units is not supported yet')
for u in U: ranges += [(u[4][k], u[4][k + 1]) for k in range(0, len(u[4]), 2)]
ranges.sort(); mr = []
for s, e in ranges:
    if mr and s < mr[-1][1]: die('rodata ranges overlap: 0x%X-0x%X and 0x%X-0x%X' % (mr[-1][0], mr[-1][1], s, e))
    # ranges only zero padding apart (alignment, < 16 bytes) are one section: one object has one .rodata range (0x131170's units'
    # 0x3DC550-0x3DC58C and 0x3DC590-0x3DC5A8, 2027-01-01)
    if mr and mr[-1][1] <= s < mr[-1][1] + 16 and not any(elf[mr[-1][1] - 0xFFF00:s - 0xFFF00]): mr[-1] = (mr[-1][0], e)
    else: mr.append((s, e))
for s in lits: heads = [h for h in heads if not re.match(r'\s*extern\s+(?:const\s+)?char\s+%s\s*\[\s*\]\s*;' % s, h)]
for s, lit in lits.items(): text = re.sub(r'\b%s\b' % s, lambda m, lit=lit: lit, text)   # lambda: no escape processing of the literal
# the same identifier declared differently by two units: a function declared `f()` in one and with a prototype in another
# keeps the prototype; any other difference is a real conflict (types disagree between the units) and is refused
# functions defined in the merged file (a K&R-style definition does not match below: it gives no prototype, so the units' own
# declarations of it stay, as in the original file): their own signature replaces every unit's extern for them (an extern may disagree
# with the definition in another unit, e.g. `unsigned char f(void *)` vs `int f(char *a)`); verify decides if the calls still match
defs = {}
for m in re.finditer(r'^((?:static\s+)?(?:inline\s+)?(?:PORT_TYPE\(\w+\)\s*\**\s*|[A-Za-z_][\w \*]*?\b)(\w+)\s*\((?:[^;{()]|\([^;{()]*\))*\))\s*\{', text, re.M):   # (one nesting: PORT_REGW(long) a)
    defs.setdefault(m.group(2), re.sub(r'\s+', ' ', m.group(1)) + ';')
heads = [h for h in heads if ident(h)[0] not in defs]
_late = set(re.findall(r'\}\s*(\w+)\s*;', text)) | set(re.findall(r'\btypedef\s+[^;{}]*?\b(\w+)\s*;', text))   # types defined between functions
_late -= set(re.findall(r'\}\s*(\w+)\s*;', '\n'.join(heads))) | set(re.findall(r'\btypedef\s+[^;{}]*?\b(\w+)\s*;', '\n'.join(heads)))
heads += [s for k, s in defs.items() if not s.startswith('static') and not (set(re.findall(r'\w+', s)) & _late)]   # a prototype using a later type stays out (its definition follows the type)
by = collections.defaultdict(list)
for h in heads:
    k, isfn = ident(h)
    if k: by[k].append((h, isfn))
drop, conflicts = set(), []
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import funcs as FN
def fkey(h):   # a function declaration compares by its types (`extern`, parameter names and spelling ignored)
    f = FN.parse_fn(norm(h)) if '(' in h else None
    return ('fn', f[1], f[2]) if f else norm(h)
for k, ds in by.items():
    if len(ds) < 2: continue
    forms = {fkey(h) for h, _ in ds}
    if k in renames and len(forms) > 1: die('%s: renamed out of symbols.h and declared differently by two units: %s' % (k, ' | '.join(norm(h) for h, _ in ds)))
    if len(forms) < 2: drop |= {h for h, _ in ds[1:]}; continue
    if all(f for _, f in ds):
        proto = [h for h, _ in ds if not re.search(r'\(\s*\)\s*;', h)]
        if len({norm(h) for h in proto}) == 1: drop |= {h for h, _ in ds if h != proto[0]}; continue
    alts = []                                        # one statement per distinct form, in unit order
    for h, _ in ds:
        if fkey(h) not in {fkey(a) for a in alts}: alts.append(h)
    conflicts.append((k, alts))
heads = [h for h in heads if h not in drop]
heads = [h for h in heads if not ident(h)[1]] + [h for h in heads if ident(h)[1]]   # function declarations after every type they may use
if rdefs:   # the gathered rename-outs around the one #include "symbols.h" (see keep())
    inc = [i for i, h in enumerate(heads) if re.match(r'\s*#include\s+"symbols\.h"', h)]
    if not inc: die('rename-outs (#define X X_shared_h) but no #include "symbols.h" in the units')
    j = max(k for k, h in enumerate(heads) if re.match(r'\s*#include\b', h))   # undefs after the last #include (port.h, funcs.h may declare it)
    i = inc[0]; heads = heads[:i] + rdefs + heads[i:j + 1] + rundefs + heads[j + 1:]
import itertools
choices = list(itertools.islice(itertools.product(*[range(len(a)) for _, a in conflicts]), 16))
if len(choices) == 16 and conflicts: print('note: more than 16 declaration combinations, trying the first 16')
name = NAME or U[0][1]
pre = ''   # readonly_strings is the build default (src/symbols.h)
KNOWN = 'config/passthrough_known.tsv'   # known census findings, keyed by src/<unit>.c: they follow the merge
PROTOS = 'port/include/port_protos.h'   # its prototypes are guarded by unit name (PORT_UNIT_<unit>): the merged unit takes them over
touched = ['config/cfiles.tsv', 'docs/QUEUE.md', 'config/dstrip_units.txt', PROTOS, KNOWN] + srcs + ['src/%s.c' % name]
backup = {p: open(p).read() for p in set(touched) if os.path.exists(p)}
def clean_objs():
    for u in U:
        o = 'build/src/%s.c.o' % u[1]
        if os.path.exists(o): os.remove(o)
def restore():
    for p in set(touched):
        if p in backup: open(p, 'w').write(backup[p])
        elif os.path.exists(p): os.remove(p)
    clean_objs(); subprocess.run(['make', '-s', 'split'], capture_output=True)
new = '\t'.join([name, '0x%x' % START, '0x%x' % END] + ['0x%x\t0x%x' % r for r in mr])
keep = {u[0] for u in U}; first = U[0][0]
rows = [new if i == first else l for i, l in enumerate(rows) if i == first or i not in keep]
open('config/cfiles.tsv', 'w').write('\n'.join(rows))
for p in srcs: os.remove(p)
if os.path.exists(PROTOS):
    pp = open(PROTOS).read()
    for u in U: pp = re.sub(r'\bPORT_UNIT_%s\b' % u[1], 'PORT_UNIT_' + name, pp)
    def _dedupe(m):   # `defined(PORT_UNIT_x) || defined(PORT_UNIT_x)` -> once
        seen = []
        for d in re.findall(r'defined\(\w+\)', m.group(1)):
            if d not in seen: seen.append(d)
        return '#if ' + ' || '.join(seen)
    pp = re.sub(r'^#if ((?:defined\(\w+\)(?: \|\| )?)+)$', _dedupe, pp, flags=re.M)
    open(PROTOS, 'w').write(pp)
if os.path.exists(KNOWN):
    kn = open(KNOWN).read()
    for u in U: kn = kn.replace('src/%s.c\t' % u[1], 'src/%s.c\t' % name)
    open(KNOWN, 'w').write(kn)
q = open('docs/QUEUE.md').read()
for u in U: q = q.replace('src/%s.c' % u[1], 'src/%s.c' % name)
open('docs/QUEUE.md', 'w').write(q)
if dstrip_kept:   # the merged unit inherits the units' dead-strip allowance (config/dstrip_units.txt, a user decision per unit)
    DL = open('config/dstrip_units.txt').read().split('\n') if os.path.exists('config/dstrip_units.txt') else []
    listed = {l.split()[0] for l in DL if l.strip() and not l.startswith('#')}
    if not listed & {u[1] for u in U}: restore(); die('a dstrip_ stand-in in a unit not listed in config/dstrip_units.txt')
    DL = [l for l in DL if not (l.strip() and not l.startswith('#') and l.split()[0] in {u[1] for u in U})]
    DL = [l for l in DL if l != ''] + ['%s    # merged from %s' % (name, ' '.join(u[1] for u in U if u[1] in listed)), '']
    open('config/dstrip_units.txt', 'w').write('\n'.join(DL))
info = '%d units -> src/%s.c (0x%X-0x%X), %d string literal(s), ranges %s' % (len(U), name, START, END, len(lits), ' '.join('0x%X-0x%X' % r for r in mr) or 'none')
last = ''
for ci, ch in enumerate(choices):
    lose = {h for (k, alts), c in zip(conflicts, ch) for j, h in enumerate(alts) if j != c}
    hs = [h for h in heads if h not in lose]
    out = cnorm('\n'.join(hs) + '\n' + text)
    miss = [c for c in dict.fromkeys(allc) if c not in out]
    if miss:   # never merge away a comment (a /* desc: */, a unit's name line): the units are restored and the merge refused
        restore(); die('the merged file would drop %d comment(s) of the units: %s' % (len(miss), ' | '.join(c[:80] for c in miss)))
    clean_objs(); open('src/%s.c' % name, 'w').write(pre + '\n'.join(hs) + '\n\n' + text + '\n')
    r = subprocess.run(['make', '-s', 'split'], capture_output=True, text=True)
    v = subprocess.run(['make', '-s', 'verify'], capture_output=True, text=True)
    picked = '; '.join('%s: %s' % (k, norm(alts[c])) for (k, alts), c in zip(conflicts, ch))
    if 'MATCH: image is byte-identical' in v.stdout:
        print('MATCH: ' + info + ('  | declarations that differed between the units, the one that matches: ' + picked if conflicts else '')); sys.exit(0)
    last = ' / '.join([l for l in (v.stdout + v.stderr).split('\n') if l.strip() and 'MWCIncludes' not in l and 'Usage Warning' not in l][-3:])
    if conflicts: print('    tried %d/%d (%s): no match' % (ci + 1, len(choices), picked))
print('DIFFERENT: ' + info + ' | ' + last + (' | declaration conflicts: ' + ' || '.join('%s: %s' % (k, ' | '.join(norm(a) for a in alts)) for k, alts in conflicts) if conflicts else ''))
if '--keep-on-fail' not in sys.argv: restore(); print('    restored the units')
sys.exit(1)
