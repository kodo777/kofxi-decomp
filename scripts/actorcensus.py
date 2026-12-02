"""Actor offset census (CPU only, read-only): every load/store through an Actor pointer in the original machine code, matched or not.

Seeds come from src/: a function parameter typed `Actor *`, a parameter cast `((Actor *)p)`, a declaration `F(Actor *...)`, and the task
functions that load their Actor from the task's work pointer (`Actor *o = (Actor *)arg[4]`, i.e. `lw rX, 0x10(aK)`). From the seeds the
Actor is followed through registers in the original code (linear scan per function: moves copy it, any other write or a call kills it;
the delay slot runs before the call), and into callees: a register holding the Actor in a0..a3 at a `jal` makes that callee's parameter
an Actor too (repeated to a fixpoint). Every memory access `off(reg)` with reg holding the Actor is counted.

  python3 -I scripts/actorcensus.py [--min-callers N] [--out build/actor_census.tsv]
Writes the TSV (offset, widths, loads, stores, functions, example functions, actor.h member) and prints a summary: functions that take an
Actor (seeded / propagated), offsets seen, width conflicts, and how many of them include/actor.h already models.
--min-callers N: a propagated callee counts only if at least N call sites pass it the Actor (default 1). Callees in the library ranges are
never propagated into (memset/memcpy-like helpers)."""
import collections, glob, os, re, subprocess, sys
sys.path.append(os.path.dirname(os.path.abspath(__file__)))
import funcs as FN

ELF = os.environ.get('ORIG', 'orig/SLPS_256.60')
GAME = ((0x12E830, 0x1A8250), (0x2FDFF0, 0x358400))
game = lambda a: any(lo <= a < hi for lo, hi in GAME)
MINC = int(sys.argv[sys.argv.index('--min-callers') + 1]) if '--min-callers' in sys.argv else 1
OUT = sys.argv[sys.argv.index('--out') + 1] if '--out' in sys.argv else 'build/actor_census.tsv'
AREG = ['a0', 'a1', 'a2', 'a3']
CALLER_SAVED = set('v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 t8 t9 at'.split())
MEM = re.compile(r'^(lb|lbu|lh|lhu|lw|lwu|ld|lq|lwc1|ldc1|sb|sh|sw|sd|sq|swc1|sdc1|lwl|lwr|swl|swr|ldl|ldr|sdl|sdr)$')
WID = {'lb': 1, 'lbu': 1, 'sb': 1, 'lh': 2, 'lhu': 2, 'sh': 2, 'lw': 4, 'lwu': 4, 'sw': 4, 'lwc1': 4, 'swc1': 4, 'ld': 8, 'sd': 8,
       'ldc1': 8, 'sdc1': 8, 'lq': 16, 'sq': 16}

# ---- functions and their names
F = sorted((int(f[0], 16), int(f[1]) * 4) for f in (l.split('\t') for l in open('build/fp.tsv')) if f[0] != 'addr')
fsize = dict(F)
name2addr, addr2name = {}, {}
for l in open('config/symbol_addrs.txt'):
    m = re.match(r'(\w+) = (0x[0-9A-Fa-f]+);', l)
    if m and not m.group(1).startswith(('g_', 'D_')):
        a = int(m.group(2), 16); name2addr[m.group(1)] = a; addr2name.setdefault(a, m.group(1))
def addr_of(n):
    m = re.match(r'(?:FUN|fun|func)_([0-9a-fA-F]{8})$', n)
    return int(m.group(1), 16) if m else name2addr.get(n)
def nm(a): return addr2name.get(a, 'FUN_%08x' % a)

# ---- seeds from src/
seed_param = collections.defaultdict(set)    # function addr -> parameter indices holding an Actor
seed_task = collections.defaultdict(set)     # function addr -> parameter indices holding a task whose +0x10 is the Actor
def params_of(sig):
    m = re.search(r'\((.*)\)\s*$', re.sub(r'\s+', ' ', sig.strip()))
    if not m or m.group(1).strip() in ('', 'void'): return []
    out = []
    for p in FN.split_params(m.group(1)):
        w = re.findall(r'\w+', p); out.append((p, w[-1] if w else ''))
    return out
for p in sorted(glob.glob('src/*.c')):
    t = FN.strip_comments(open(p).read()); items = FN.toplevel(t)
    for k, s, a, b in items:
        if k == 'stmt' and 'Actor' in s and '(' in s:
            f = FN.parse_fn(s)
            if f and f[2]:
                ad = addr_of(f[0])
                for i, ty in enumerate(f[2]):
                    if ad and re.match(r'(struct )?Actor \*$', ty): seed_param[ad].add(i)
    defs = [(s, a, b) for k, s, a, b in items if k == 'def']
    for i, (s, a, b) in enumerate(defs):
        f = FN.parse_fn(s)
        if not f: continue
        ad = addr_of(f[0])
        if ad is None: continue
        body_end = defs[i + 1][1] if i + 1 < len(defs) else len(t)
        body = t[b:body_end]
        for j, (pt, pn) in enumerate(params_of(s)):
            if re.search(r'\bActor\s*\*', pt): seed_param[ad].add(j)
            elif pn and re.search(r'\(\s*Actor\s*\*\s*\)\s*%s\b(?!\s*\[)' % re.escape(pn), body): seed_param[ad].add(j)
            if pn and re.search(r'\(\s*Actor\s*\*\s*\)\s*\(?\s*(?:\(\s*int\s*\*\s*\)\s*)?%s\s*\)?\s*\[\s*4\s*\]' % re.escape(pn), body): seed_task[ad].add(j)
            if pn and re.search(r'\(\s*Actor\s*\*\s*\)\s*%s\s*->\s*work\b' % re.escape(pn), body): seed_task[ad].add(j)

# ---- disassembly of the game code (original ELF)
def disasm():
    cache = 'build/actor_census.dis'
    if not os.path.exists(cache) or os.path.getmtime(cache) < os.path.getmtime(ELF):
        with open(cache, 'w') as o:
            for lo, hi in GAME:
                o.write(subprocess.run(['mips64-linux-gnu-objdump', '-d', '-m', 'mips:5900', '-z', '--start-address=0x%x' % lo,
                                        '--stop-address=0x%x' % hi, ELF], capture_output=True, text=True).stdout)
    ins = {}
    for l in open(cache):
        m = re.match(r'\s+([0-9a-f]+):\t[0-9a-f]+ \t(\S+)\s*(.*)$', l)
        if m: ins[int(m.group(1), 16)] = (m.group(2), [x.strip() for x in m.group(3).split(',')] if m.group(3) else [])
    return ins
INS = disasm()

def dest(op, ar):
    """register written by an instruction (None if none)"""
    if not ar: return None
    if MEM.match(op): return ar[0] if op.startswith('l') and not op.endswith('c1') else None
    if op in ('jal', 'jalr', 'j', 'jr', 'b', 'bal') or op.startswith(('b', 'mt', 'ctc', 'sync', 'break', 'syscall', 'teq', 'tne', 'cache')): return None
    if op.endswith(('.s', '.d', '.w')) or op.startswith(('mfc1', 'cvt')): return ar[0] if op.startswith('mfc1') else None
    return ar[0]

acc = collections.defaultdict(lambda: collections.Counter())     # offset -> Counter((op), ...)
accf = collections.defaultdict(set)                              # offset -> function addrs
calls = collections.defaultdict(lambda: collections.Counter())   # callee -> Counter(param index)
subobj = collections.defaultdict(set)                            # (offset, callee, param) -> callers passing &actor->member
def scan(fa, actor_params, task_params, record=True):
    A = {AREG[i]: 0 for i in actor_params if i < 4}        # register -> offset into the Actor it points at
    T = {AREG[i] for i in task_params if i < 4}
    out = []
    a, end = fa, fa + fsize.get(fa, 0)
    while a < end:
        if a not in INS: a += 4; continue
        op, ar = INS[a]
        if op == 'jal' or (op == 'jalr' and len(ar) >= 1):
            nxt = a + 4                                     # the delay slot runs first
            if nxt in INS:
                op2, ar2 = INS[nxt]; step(op2, ar2, A, T, fa, record)
            if op == 'jal':
                try: tgt = int(ar[0], 16)
                except ValueError: tgt = None
                if tgt is not None:
                    for i, r in enumerate(AREG):
                        if A.get(r) == 0: out.append((tgt, i))
                        elif r in A and record: subobj[(A[r], tgt, i)].add(fa)
            for r in CALLER_SAVED: A.pop(r, None); T.discard(r)
            a += 8; continue
        step(op, ar, A, T, fa, record)
        a += 4
    return out
def step(op, ar, A, T, fa, record):
    if MEM.match(op) and len(ar) == 2:
        m = re.match(r'(-?(?:0x)?[0-9a-f]+)\((\w+)\)$', ar[1])
        if m:
            off, base = int(m.group(1), 0), m.group(2)
            if base in A and record:
                o = A[base] + off
                acc[o][op] += 1; accf[o].add(fa)
            d = dest(op, ar)
            if base in T and op == 'lw' and off == 0x10 and d:
                A[d] = 0; return
            if d: A.pop(d, None); T.discard(d)
            return
    if op in ('move', 'daddu', 'addu', 'or') and len(ar) == 3 and ar[2] == 'zero' or op == 'move' and len(ar) == 2:
        src = ar[1]; d = ar[0]
        if src in A: A[d] = A[src]; T.discard(d); return
        if src in T: T.add(d); A.pop(d, None); return
    if op in ('addiu', 'daddiu') and len(ar) == 3 and ar[1] in A:
        try: A[ar[0]] = A[ar[1]] + int(ar[2], 0); T.discard(ar[0]); return
        except ValueError: pass
    d = dest(op, ar)
    if d: A.pop(d, None); T.discard(d)

# task functions whose work area is an Actor: task_create(fn, name, prio, 0x60C, arg) and the two creators that pass their function
# arguments on (FUN_001647c0(parent, a1, fn1, fn2, ...): fn1's task gets a 0x60C work area and fn2's task shares it; FUN_00164aa0(.., .., fn)).
CREATORS = {0x155B50: ('a0', lambda K: K.get('a3') == 0x60C), 0x1647C0: ('a2', None), 0x164AA0: ('a2', None)}
def consts_scan():
    found = collections.Counter()
    for fa, sz in F:
        if not game(fa): continue
        K = {}; a = fa
        while a < fa + sz:
            if a not in INS: a += 4; continue
            op, ar = INS[a]
            if op == 'jal':
                if a + 4 in INS: cstep(*INS[a + 4], K)
                try: tgt = int(ar[0], 16)
                except ValueError: tgt = None
                if tgt in CREATORS:
                    regs = [CREATORS[tgt][0]] + (['a3'] if tgt == 0x1647C0 else [])
                    cond = CREATORS[tgt][1]
                    if cond is None or cond(K):
                        for r in regs:
                            if r in K and game(K[r]): found[K[r]] += 1
                for r in CALLER_SAVED: K.pop(r, None)
                a += 8; continue
            cstep(op, ar, K); a += 4
    return found
def cstep(op, ar, K):
    try:
        if op == 'lui': K[ar[0]] = (int(ar[1], 0) << 16) & 0xFFFFFFFF; return
        if op in ('addiu', 'daddiu') and ar[1] in K: K[ar[0]] = (K[ar[1]] + int(ar[2], 0)) & 0xFFFFFFFF; return
        if op == 'ori' and ar[1] in K: K[ar[0]] = K[ar[1]] | int(ar[2], 0); return
        if op == 'li': K[ar[0]] = int(ar[1], 0) & 0xFFFFFFFF; return
        if op in ('addiu', 'ori', 'daddiu') and ar[1] == 'zero': K[ar[0]] = int(ar[2], 0) & 0xFFFFFFFF; return
        if op == 'move' or (op in ('daddu', 'addu', 'or') and len(ar) == 3 and ar[2] == 'zero'):
            if ar[1] in K: K[ar[0]] = K[ar[1]]; return
    except (ValueError, IndexError): pass
    d = dest(op, ar)
    if d: K.pop(d, None)
for fn, n in consts_scan().items(): seed_task[fn].add(0)

def livein(fa, r):
    """the callee reads argument register r before writing it (else it is not a parameter)"""
    a = fa
    while a < fa + fsize.get(fa, 0):
        if a in INS:
            op, ar = INS[a]
            d = dest(op, ar)
            srcs = ar[1:] if d else ar
            if any(re.search(r'\b%s\b' % r, x) for x in srcs): return True
            if d == r: return False
            if op in ('jal', 'jr'): return False
        a += 4
    return False

actor_params = collections.defaultdict(set, {k: set(v) for k, v in seed_param.items()})
task_params = collections.defaultdict(set, {k: set(v) for k, v in seed_task.items()})
seeded = set(actor_params) | set(task_params)
for it in range(12):
    calls.clear()
    for fa in sorted(set(actor_params) | set(task_params)):
        if fa not in fsize: continue
        for tgt, i in scan(fa, actor_params[fa], task_params[fa], record=False): calls[tgt][i] += 1
    grew = False
    for tgt, c in calls.items():
        if not game(tgt) or tgt not in fsize: continue
        for i, n in c.items():
            if n >= MINC and i not in actor_params[tgt] and livein(tgt, AREG[i]): actor_params[tgt].add(i); grew = True
    if not grew: break
for fa in sorted(set(actor_params) | set(task_params)):
    if fa in fsize: scan(fa, actor_params[fa], task_params[fa])

# ---- actor.h members
members = {}
t = FN.strip_comments(open('include/actor.h').read())
body = t[t.index('{', t.index('typedef struct Actor')) + 1:t.index('} Actor;')]
off = 0
SZ = {'char': 1, 'unsigned char': 1, 'signed char': 1, 'short': 2, 'unsigned short': 2, 'int': 4, 'unsigned int': 4, 'float': 4}
for d in body.split(';'):
    d = d.strip()
    m = re.match(r'(.*?)\s*\b(\w+)\s*(?:\[\s*(.*?)\s*\])?$', d)
    if not m or not d: continue
    ty, name, n = m.group(1).strip(), m.group(2), m.group(3)
    sz = SZ.get(ty, 4)
    cnt = eval(n, {}) if n else 1
    if not name.startswith('pad'): members[off] = (name, ty)
    off += sz * cnt

os.makedirs(os.path.dirname(OUT) or '.', exist_ok=True)
loads = lambda c: sum(v for k, v in c.items() if k.startswith('l'))
with open(OUT, 'w') as o:
    o.write('offset\twidths\tloads\tstores\tfunctions\tseeded_functions\texamples\tactor_h\tops\n')
    for off in sorted(acc):
        c = acc[off]; w = sorted({WID.get(k, 0) for k in c})
        ex = ' '.join(nm(f) for f in sorted(accf[off])[:6])
        mem = '%s %s' % members[off][::-1] if off in members else ''
        o.write('0x%X\t%s\t%d\t%d\t%d\t%d\t%s\t%s\t%s\n' % (off, ','.join(map(str, w)), loads(c), sum(c.values()) - loads(c), len(accf[off]), len(accf[off] & seeded), ex, mem, ' '.join('%s:%d' % kv for kv in sorted(c.items()))))
nf = len([f for f in set(actor_params) | set(task_params) if f in fsize and (actor_params[f] or task_params[f])])
offs = sorted(o for o in acc if o >= 0)
conf = [o for o in offs if len({WID.get(k, 0) for k in acc[o]}) > 1]
print('functions taking an Actor: %d (%d seeded from src/, %d propagated through calls; min-callers %d)' % (nf, len(seeded & set(fsize)), nf - len(seeded & set(fsize)), MINC))
print('offsets accessed: %d (0x%X..0x%X), %d accesses; with several widths: %d; already in include/actor.h: %d of %d members seen' % (
    len(offs), offs[0] if offs else 0, offs[-1] if offs else 0, sum(sum(acc[o].values()) for o in offs), len(conf),
    len([o for o in members if o in acc]), len(members)))
prop = sorted(f for f in set(actor_params) | set(task_params) if f in fsize and f not in seeded)
with open(OUT.replace('.tsv', '_functions.tsv'), 'w') as o:
    o.write('function\tsource\tactor_params\ttask_params\n')
    for f in sorted(f for f in set(actor_params) | set(task_params) if f in fsize and (actor_params[f] or task_params[f])):
        o.write('%s\t%s\t%s\t%s\n' % (nm(f), 'seed' if f in seeded else 'propagated', ','.join(map(str, sorted(actor_params[f]))), ','.join(map(str, sorted(task_params[f])))))
with open(OUT.replace('.tsv', '_subobjects.tsv'), 'w') as o:
    o.write('offset\tcallee\tparam\tcallers\texamples\n')
    for (off, tgt, i), fs in sorted(subobj.items()):
        o.write('0x%X\t%s\t%d\t%d\t%s\n' % (off, nm(tgt), i, len(fs), ' '.join(nm(f) for f in sorted(fs)[:5])))
print('member addresses passed to callees (embedded objects/arrays): %d (offset, callee) pairs' % len(subobj))
only_prop = [o for o in offs if not (accf[o] & seeded)]
print('offsets seen only in propagated functions: %d (less reliable)' % len(only_prop))
print('wrote', OUT, 'and', OUT.replace('.tsv', '_functions.tsv'))
