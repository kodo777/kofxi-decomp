#!/usr/bin/env python3
"""Range proofs for the compiler's unsigned-conversion fix-ups (config/port_unreachable.tsv rows; docs/PORT.md 'Verifying attempts').

usage: python3 -I scripts/mipsdiff/fixup.py scan ADDR [--tsv]   the fix-up sites of the function at ADDR, each with its verdict
       python3 -I scripts/mipsdiff/fixup.py check                every fix-up row of config/port_unreachable.tsv re-derived
       python3 -I scripts/mipsdiff/fixup.py --test               the positive/negative self-test (synthetic code)

CodeWarrior converts unsigned values through signed instructions and fixes up the out-of-range half:
  u32 -> float   bltz[l] R, T ... T: srl X,R,1 / andi / or / mtc1 / cvt.s.w / add.s     taken iff R >= 2^31
  float -> u32   lui K,0x4f00 / mtc1 K,$fK / c.le.s $fK,$fX / bc1t[l] ... sub.s / trunc   taken iff x >= 2^31
mipsdiff wants both directions of every branch covered; the taken direction of a fix-up can only be reached by a value >= 2^31,
which many sites can never see (a colour byte converted through an unsigned type). This tool proves that, or refuses:
reaching definitions of the tested register over the function's control-flow graph (delay slots and branch-likely slots as
executed, calls clobbering the caller-saved registers, jump-table targets reached from the dispatch), then a value interval
per definition, recursively through its sources. A site is justified only when every definition reaching it has a bound
below 2^31. Unbounded on purpose (never justified): full-width loads (lw, lwu, ld, lq: memory can hold anything), function
arguments (entry), call results and clobbers, values carried round a loop (a cycle in the definitions), subtractions that can
go negative, a sum whose bound reaches 2^31, a division by an interval holding 0, float division by an interval holding 0,
an accumulator (mula.s/madda.s/madd.s) fed by an unbounded value, lwc1 from anything but a constant address in .rodata.
`check` prints, per row: justified (with the bound), or 'not provable' (the reason stays a human one: the row's text must say
why; e.g. a quotient whose divisor is never 0 for reasons outside the function), or 'NOT A FIX-UP SITE' (exit 1); and a
u32->float row whose reason claims a reaching-definition check but which the tool cannot prove also exits 1.
Exit 0 / 1 as above, 2 usage, 3 tooling error."""
import json, math, os, re, struct, subprocess, sys

R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
RODATA = (0x3D4700, 0x405700)
LIMIT = 1 << 31
INT = set('zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp s8 fp ra'.split())
CLOBBER = set('at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 t8 t9 ra lo hi'.split()) | {'$f%d' % i for i in range(20)}
CBR = set('beq bne blez bgtz bltz bgez bltzal bgezal bc1f bc1t'.split())
LBR = set('beql bnel blezl bgtzl bltzl bgezl bc1fl bc1tl'.split())
NODEST = set('sb sh sw sd sq swl swr sdl sdr swc1 sdc1 sqc2 mtc1 ctc1 mtlo mthi mtlo1 mthi1 sync sync.l sync.p cache pref break '
             'syscall teq tne tge tlt tgeu tltu ei di eret j jr mult multu div divu mult1 multu1 div1 divu1 madd maddu madd1 '
             'maddu1'.split())
TOP = None


class Code:
    """instructions {addr: (op, args)} of one function, its CFG (successors and predecessors) and definitions"""

    def __init__(self, ins, lo, hi):
        self.I, self.lo, self.hi, self.warn = ins, lo, hi, []
        self.succ = {a: [] for a in ins}
        jr = []
        for a, (op, ar) in ins.items():
            prev = ins.get(a - 4)
            if op in CBR or op in LBR or op in ('j', 'jal', 'jalr', 'jr'):
                t = self.target(op, ar)
                if op in LBR: self.succ[a] = [(a + 4, 0), (a + 8, 0)]      # taken: through the slot; not taken: the slot skipped
                else: self.succ[a] = [(a + 4, 0)]
                s = []
                if op in ('jal', 'jalr'): s = [(a + 8, 1)]                    # 1: the call runs between the slot and a+8
                elif op == 'jr':
                    if ar[0] != 'ra': jr.append(a + 4)
                else:
                    if t is not None: s.append((t, 0))
                    if op in CBR and not self.uncond(op, ar): s.append((a + 8, 0))
                    if op == 'beq' and self.uncond(op, ar): pass
                self.succ.setdefault(a + 4, [])
                self.slot = getattr(self, 'slot', {}); self.slot[a + 4] = s
            elif not (prev and (prev[0] in CBR or prev[0] in LBR or prev[0] in ('j', 'jal', 'jalr', 'jr'))):
                self.succ[a] = [(a + 4, 0)]
        for a, s in getattr(self, 'slot', {}).items(): self.succ[a] = s
        self.pred = {a: [] for a in ins}
        self.live = self.reach(jr)
        for a, s in self.succ.items():
            if a not in self.live: continue             # dead code (e.g. a branch-likely slot's copy before its target): defines nothing
            for t, c in s:
                if t in self.pred: self.pred[t].append((a, c))
                elif not (lo <= t < hi): self.warn.append('0x%X: branch out of the function (0x%X)' % (a, t))
        if jr:                                  # jump table: the targets are the instructions nothing else reaches
            n = 0
            dead = self.dead()
            for a in ins:
                if a != lo and not self.pred[a] and a not in dead: self.pred[a] = [(j, 0) for j in jr]; n += 1
            self.warn.append('jump table (jr at %s): %d targets taken as reached from the dispatch (%d dead branch-likely slot copies left out)'
                             % (','.join('0x%X' % (j - 4) for j in jr), n, len(dead & set(ins))))

    def reach(self, jr):
        """instructions reachable from the entry (with a jump table, every instruction that is not a dead likely-slot copy)"""
        seen, work = set(), [self.lo]
        while work:
            a = work.pop()
            if a in seen or a not in self.I: continue
            seen.add(a); work.extend(t for t, _ in self.succ.get(a, []))
        if jr: seen |= set(self.I) - self.dead()     # the dispatch targets: everything but the dead likely-slot copies
        return seen

    def dead(self):
        """a branch-likely's slot is also emitted before its target as a dead copy (no predecessor; CodeWarrior)"""
        ins = self.I
        return {self.target(op, ar) - 4 for b, (op, ar) in ins.items() if op in LBR and self.target(op, ar) is not None
                and ins.get(self.target(op, ar) - 4) == ins.get(b + 4)}

    @staticmethod
    def target(op, ar):
        return int(ar[-1], 16) if ar and re.match(r'0x[0-9a-f]+$', ar[-1]) and op not in ('jr', 'jalr') else None

    @staticmethod
    def uncond(op, ar):
        return op == 'beq' and ar[0] == 'zero' and ar[1] == 'zero' or op == 'j'

    def dests(self, a):
        op, ar = self.I[a]
        if op in CBR or op in LBR: return set()
        if op == 'jal': return {'ra'}
        if op == 'mtc1': return {ar[1]}
        out = set()
        if op in ('mult', 'multu', 'madd', 'maddu', 'div', 'divu'): out |= {'lo', 'hi'}
        if op in ('mult1', 'multu1', 'div1', 'divu1', 'madd1', 'maddu1'): out |= {'lo1', 'hi1'}
        if op in ('mula.s', 'adda.s', 'suba.s', 'madda.s', 'msuba.s'): return {'acc'}   # no FP register written
        if op in ('mtlo', 'mthi'): out.add(op[2:])
        if op in ('mult', 'multu', 'madd', 'maddu', 'mult1', 'multu1') and len(ar) == 3 and ar[0] != 'zero': out.add(ar[0])
        if op in NODEST or op.startswith('c.') or op.startswith('bc') or not ar: return out
        if ar[0] in INT and ar[0] != 'zero' or ar[0].startswith('$f'): out.add(ar[0])
        return out

    def defs(self, pc, reg):
        """the definitions of reg reaching the instruction at pc: instruction addresses, ('call', a), ('entry',)"""
        out, seen, work = set(), set(), list(self.pred.get(pc, []))
        if pc == self.lo: out.add(('entry',))
        while work:
            p, call = work.pop()
            if call and reg in CLOBBER: out.add(('call', p - 4)); continue
            if p in seen: continue
            seen.add(p)
            if reg in self.dests(p): out.add(p); continue
            if p == self.lo: out.add(('entry',))
            work.extend(self.pred[p])
        return out


def parse(text):
    ins = {}
    for l in text.splitlines():
        m = re.match(r'\s*([0-9a-f]+):\s+[0-9a-f]{8}\s+(\S+)\s*(.*)$', l)
        if m: ins[int(m.group(1), 16)] = (m.group(2), [x.strip() for x in m.group(3).split(',')] if m.group(3).strip() else [])
    return ins


def mem(a):
    m = re.match(r'(-?\w+)\((\w+)\)$', a)
    return (int(m.group(1), 0), m.group(2)) if m else (None, None)


def u(lo, hi, w=32):
    return (lo, hi) if -(1 << (w - 1)) <= lo <= hi < (1 << (w - 1)) else TOP


def join(xs):
    if any(x is TOP for x in xs) or not xs: return TOP
    return (min(x[0] for x in xs), max(x[1] for x in xs))


class Ranges:
    """value intervals: integers as (lo, hi) of the sign-extended register, floats as ('f', lo, hi), FP registers holding
    integer bits (mtc1) as ('i', lo, hi); TOP = unknown"""

    def __init__(self, code, elf=None):
        self.c, self.elf, self.memo, self.busy, self.why = code, elf, {}, set(), {}

    def at(self, pc, reg):
        """the interval of reg just before the instruction at pc"""
        if reg == 'zero': return (0, 0)
        k = (pc, reg)
        if k in self.memo: return self.memo[k]
        if k in self.busy: self.note('loop', pc, reg); return TOP
        self.busy.add(k)
        vs = []
        for d in self.c.defs(pc, reg):
            if isinstance(d, tuple):
                vs.append(TOP); self.note(d[0], d[1] if len(d) > 1 else self.c.lo, reg)
            else: vs.append(self.value(d, reg))
        self.busy.discard(k)
        v = TOP if not vs else (vs[0] if all(x == vs[0] for x in vs) else self.joinany(vs))
        self.memo[k] = v
        return v

    def note(self, kind, a, reg):
        self.why.setdefault((kind, a, reg), None)

    @staticmethod
    def joinany(vs):
        if any(v is TOP for v in vs): return TOP
        kinds = {len(v) for v in vs}
        if kinds == {2}: return join(vs)
        if all(len(v) == 3 for v in vs) and {v[0] for v in vs} == {'i', 'f'}:     # constant bits joined with floats: as floats
            def asf(v):
                if v[0] == 'f': return v
                if v[1] != v[2]: return None
                x = struct.unpack('<f', struct.pack('<I', v[1] & 0xFFFFFFFF))[0]
                return ('f', x, x) if math.isfinite(x) else None
            vs = [asf(v) for v in vs]
            if None in vs: return TOP
        if all(len(v) == 3 for v in vs) and len({v[0] for v in vs}) == 1:
            return (vs[0][0], min(v[1] for v in vs), max(v[2] for v in vs))
        return TOP

    def fl(self, pc, reg):
        """an FP register as a float interval (integer bits converted only when constant)"""
        v = self.at(pc, reg)
        if v is TOP: return TOP
        if v[0] == 'f': return v[1:]
        if v[0] == 'i' and v[1] == v[2]:
            x = struct.unpack('<f', struct.pack('<I', v[1] & 0xFFFFFFFF))[0]
            return (x, x) if math.isfinite(x) else TOP
        return TOP

    def value(self, a, reg):
        op, ar = self.c.I[a]
        v = self.eval(a, op, ar, reg)
        if v is TOP: self.note(op, a, reg)
        return v

    def eval(self, a, op, ar, reg):
        I = lambda r: self.at(a, r)
        imm = lambda s: int(s, 0)
        if reg in ('lo', 'hi'):
            if reg == 'hi' or op not in ('mult', 'multu', 'div', 'divu'): return TOP
            return self.muldiv(op, I(ar[-2]), I(ar[-1]))
        if reg.startswith('$f') or reg == 'acc': return self.feval(a, op, ar)
        if op in ('lbu',): return (0, 255)
        if op == 'lb': return (-128, 127)
        if op == 'lhu': return (0, 65535)
        if op == 'lh': return (-32768, 32767)
        if op in ('lw', 'lwu', 'ld', 'lq', 'ldl', 'ldr', 'lwl', 'lwr'): return TOP
        if op == 'lui': return u(((imm(ar[1]) << 16) ^ 0x80000000) - 0x80000000, ((imm(ar[1]) << 16) ^ 0x80000000) - 0x80000000)
        if op in ('slt', 'sltu', 'slti', 'sltiu'): return (0, 1)
        if op in ('mflo', 'mfhi'): return I(op[2:])
        if op in ('addiu', 'daddiu'):
            x = I(ar[1]); return TOP if x is TOP else u(x[0] + imm(ar[2]), x[1] + imm(ar[2]), 32 if op == 'addiu' else 64)
        if op in ('addu', 'daddu', 'or', 'subu', 'dsubu', 'and', 'xor') and 'zero' in ar[1:] and op not in ('subu', 'dsubu', 'and'):
            o = ar[2] if ar[1] == 'zero' else ar[1]; return I(o)
        if op in ('addu', 'daddu'):
            x, y = I(ar[1]), I(ar[2])
            return TOP if TOP in (x, y) else u(x[0] + y[0], x[1] + y[1], 32 if op == 'addu' else 64)
        if op in ('subu', 'dsubu'):
            x, y = I(ar[1]), I(ar[2])
            return TOP if TOP in (x, y) else u(x[0] - y[1], x[1] - y[0], 32 if op == 'subu' else 64)
        if op == 'andi':
            x = I(ar[1]); m = imm(ar[2])
            return (0, m if x is TOP or x[0] < 0 else min(m, x[1]))
        if op == 'ori':
            x = I(ar[1]); m = imm(ar[2])
            if x is TOP or x[0] < 0: return TOP
            if x[0] == x[1]: return (x[0] | m, x[0] | m)
            return (0, (1 << max(x[1].bit_length(), m.bit_length())) - 1)
        if op == 'and':
            xs = [x for x in (I(ar[1]), I(ar[2])) if x is not TOP and x[0] >= 0]
            return (0, min(x[1] for x in xs)) if xs else TOP
        if op in ('or', 'xor'):
            x, y = I(ar[1]), I(ar[2])
            if TOP in (x, y) or x[0] < 0 or y[0] < 0: return TOP
            return (0, (1 << max(x[1].bit_length(), y[1].bit_length())) - 1)
        if op == 'sll':
            x = I(ar[1]); s = imm(ar[2]); return TOP if x is TOP else u(x[0] << s, x[1] << s)
        if op == 'sra':
            x = I(ar[1]); s = imm(ar[2]); return TOP if x is TOP else (x[0] >> s, x[1] >> s)
        if op == 'srl':
            x = I(ar[1]); s = imm(ar[2])
            if x is not TOP and x[0] >= 0 and x[1] < (1 << 31): return (x[0] >> s, x[1] >> s)
            return u(0, 0xFFFFFFFF >> s) if s else TOP
        if op in ('mult', 'multu') and len(ar) == 3: return self.muldiv(op, I(ar[1]), I(ar[2]))
        if op in ('movz', 'movn'):
            return join([I(ar[0]), I(ar[1])])
        return TOP

    @staticmethod
    def muldiv(op, x, y):
        if TOP in (x, y): return TOP
        if op in ('mult', 'multu'):
            if op == 'multu' and (x[0] < 0 or y[0] < 0): return TOP
            p = [x[i] * y[j] for i in (0, 1) for j in (0, 1)]
            return u(min(p), max(p))
        if y[0] <= 0 <= y[1]: return TOP                     # a divisor interval holding 0: the EE leaves lo unpredictable
        if op == 'divu' and (x[0] < 0 or y[0] < 0): return TOP
        m = max(abs(x[0]), abs(x[1]))
        return (0, m) if op == 'divu' else (-m, m)

    def feval(self, a, op, ar):
        F = lambda r: self.fl(a, r)
        if op == 'mtc1':
            x = self.at(a, ar[0]) if ar[0] != 'zero' else (0, 0)
            return TOP if x is TOP else ('i', x[0], x[1])
        if op == 'cvt.s.w':
            x = self.at(a, ar[1])
            return ('f', float(x[1]), float(x[2])) if x is not TOP and x[0] == 'i' else TOP
        if op == 'lwc1':
            off, base = mem(ar[1]); b = self.at(a, base) if base else TOP
            if b is TOP or b[0] != b[1] or self.elf is None: return TOP
            ad = (b[0] + off) & 0xFFFFFFFF
            if not RODATA[0] <= ad < RODATA[1]: return TOP
            x = struct.unpack_from('<f', self.elf, ad - 0xFFF00)[0]
            return ('f', x, x) if math.isfinite(x) else TOP
        if op == 'mov.s': x = F(ar[1]); return TOP if x is TOP else ('f',) + x
        if op in ('mula.s', 'adda.s', 'suba.s', 'madda.s', 'msuba.s', 'madd.s', 'msub.s'):
            fs, ft = (ar[0], ar[1]) if op.endswith('a.s') else (ar[1], ar[2])   # madd.s/msub.s: fd = ACC +- fs * ft (ACC kept)
            x, y = F(fs), F(ft)
            if TOP in (x, y): return TOP
            if op in ('adda.s', 'suba.s'): return ('f', x[0] + y[0], x[1] + y[1]) if op == 'adda.s' else ('f', x[0] - y[1], x[1] - y[0])
            p = [x[i] * y[j] for i in (0, 1) for j in (0, 1)]; p = (min(p), max(p))
            if op == 'mula.s': return ('f',) + p
            c = self.at(a, 'acc')
            if c is TOP or c[0] != 'f': return TOP
            return ('f', c[1] + p[0], c[2] + p[1]) if op in ('madda.s', 'madd.s') else ('f', c[1] - p[1], c[2] - p[0])
        if op == 'neg.s': x = F(ar[1]); return TOP if x is TOP else ('f', -x[1], -x[0])
        if op == 'abs.s':
            x = F(ar[1])
            if x is TOP: return TOP
            m = max(abs(x[0]), abs(x[1])); return ('f', 0.0 if x[0] <= 0 <= x[1] else min(abs(x[0]), abs(x[1])), m)
        if op in ('add.s', 'sub.s', 'mul.s', 'div.s', 'max.s', 'min.s'):
            x, y = F(ar[1]), F(ar[2])
            if TOP in (x, y): return TOP
            if op == 'add.s': return ('f', x[0] + y[0], x[1] + y[1])
            if op == 'sub.s': return ('f', x[0] - y[1], x[1] - y[0])
            if op == 'max.s': return ('f', max(x[0], y[0]), max(x[1], y[1]))
            if op == 'min.s': return ('f', min(x[0], y[0]), min(x[1], y[1]))
            if op == 'div.s':
                if y[0] <= 0 <= y[1]: return TOP
                y = (1 / y[1], 1 / y[0])
            p = [x[i] * y[j] for i in (0, 1) for j in (0, 1)]
            return ('f', min(p), max(p))
        return TOP


def sites(code):
    """(branch address, kind, tested register(s))"""
    out = []
    for a, (op, ar) in sorted(code.I.items()):
        if op in ('bltz', 'bltzl'):
            r = ar[0]; t = Code.target(op, ar)
            tgt = [code.I.get(x) for x in ((a + 4,) if op == 'bltzl' else ()) + ((t,) if t is not None else ())]
            fall = [code.I.get(a + 8 + 4 * i) for i in range(3)]
            if any(x and x[0] == 'srl' and x[1][1] == r and x[1][2] in ('0x1', '1') for x in tgt) and \
               any(x and x[0] == 'mtc1' and x[1][0] == r for x in fall):
                out.append((a, 'u32->float', r))
        elif op in ('bc1t', 'bc1tl'):
            c = code.I.get(a - 4)
            if c and c[0] == 'c.le.s': out.append((a, 'float->u32', tuple(c[1])))
    return out


def verdict(code, rg, site):
    a, kind, r = site
    rg.why.clear(); rg.memo.clear()                 # fresh, so the reasons of this site are all collected
    if kind == 'u32->float':
        v = rg.at(a, r)
        ok = v is not TOP and v[0] >= 0 and v[1] < LIMIT
        what = '%s in [%d, %d]' % (r, v[0], v[1]) if v is not TOP else '%s unbounded' % r
    else:
        k = rg.fl(a - 4, r[0]); x = rg.fl(a - 4, r[1])
        if k is TOP or k[0] != k[1] or k[0] != float(LIMIT):
            return False, 'the compared constant %s is not 2^31 (%s)' % (r[0], k)
        ok = x is not TOP and x[1] * (1 + 1e-6) < LIMIT
        what = '%s in [%.6g, %.6g]' % (r[1], x[0], x[1]) if x is not TOP else '%s unbounded' % r[1]
    if not ok and not rg.why: what += ' (outside [0, 2^31))'
    if not ok:
        why = sorted('%s at 0x%X (%s)' % (k_, a_, r_) for k_, a_, r_ in rg.why)
        what += ': ' + '; '.join(why[:6]) + (' ...' if len(why) > 6 else '')
    return ok, what


def load(addr):
    lab = json.load(open(os.path.join(R, 'build/labels.json')))
    ks = sorted(int(k, 16) for k in lab)
    if addr not in ks: sys.exit('fixup: 0x%X is not a function start (build/labels.json)' % addr)
    hi = next((k for k in ks if k > addr), addr + 4)
    elf = open(os.path.join(R, 'orig/SLPS_256.60'), 'rb').read()
    d = os.path.join(R, 'build/scratch'); os.makedirs(d, exist_ok=True)
    p = os.path.join(d, 'fixup-%x.bin' % addr)
    open(p, 'wb').write(elf[addr - 0xFFF00:hi - 0xFFF00])
    r = subprocess.run(['mips64-linux-gnu-objdump', '-EL', '-m', 'mips:5900', '-b', 'binary', '-D', '-z', '-M', 'no-aliases,gpr-names=32',
                        '--adjust-vma=0x%x' % addr, p], capture_output=True, text=True)
    os.unlink(p)
    if r.returncode: print('TOOLING ERROR: objdump: %s' % r.stderr.strip(), file=sys.stderr); sys.exit(3)
    return Code(parse(r.stdout), addr, hi), elf


def func_of(a):
    lab = json.load(open(os.path.join(R, 'build/labels.json')))
    ks = sorted(int(k, 16) for k in lab)
    return max(k for k in ks if k <= a)


def scan(addr, tsv):
    code, elf = load(addr); rg = Ranges(code, elf)
    for w in code.warn: print('  note: ' + w)
    n = 0
    for s in sites(code):
        ok, what = verdict(code, rg, s); n += ok
        if tsv:
            if ok: print('0x%X\ttaken\tFUN_%08X %s fix-up: %s on every path (scripts/mipsdiff/fixup.py)' % (s[0], addr, s[1], what))
        else: print('0x%X %-10s %s  %s' % (s[0], s[1], 'justified   ' if ok else 'not provable', what))
    if not tsv: print('%d sites, %d justified' % (len(sites(code)), n))
    return 0


def check():
    rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(R, 'config/port_unreachable.tsv')) if l.strip() and not l.startswith('#')]
    rows = [r for r in rows if re.search(r'(u32->float|float->u32) fix-up', r[2])]
    cache, bad, tally = {}, 0, {}
    for r in rows:
        a = int(r[0], 16); f = func_of(a)
        if f not in cache:
            code, elf = load(f); cache[f] = (code, Ranges(code, elf), {s[0]: s for s in sites(code)})
        code, rg, ss = cache[f]
        if a not in ss or r[1] != 'taken':
            print('0x%X %s: NOT A FIX-UP SITE (%s)' % (a, r[1], r[2][:80])); bad += 1; continue
        ok, what = verdict(code, rg, ss[a])
        tag = 'justified' if ok else 'not provable'
        tally[(ss[a][1], tag)] = tally.get((ss[a][1], tag), 0) + 1
        claim = ss[a][1] == 'u32->float' and 'reaching-definition' in r[2]
        if not ok and claim: bad += 1; tag = 'CLAIMED BUT NOT PROVABLE'
        print('0x%X %-10s %-12s %s' % (a, ss[a][1], tag, what))
    print('%d fix-up rows: %s' % (len(rows), ', '.join('%s %s %d' % (k[0], k[1], n) for k, n in sorted(tally.items()))))
    return 1 if bad else 0


# ---- self-test: synthetic functions (objdump no-aliases layout), positive cases must be justified, negative ones refused
U32_TAIL = '''  {b:x}:\t00000000 \tbltz\tt2,0x{t:x}
  {b4:x}:\t00000000 \tsll\tzero,zero,0x0
  {b8:x}:\t00000000 \tmtc1\tt2,$f2
  {bc:x}:\t00000000 \tbeq\tzero,zero,0x{e:x}
  {b10:x}:\t00000000 \tcvt.s.w\t$f2,$f2
  {t:x}:\t00000000 \tsrl\tt5,t2,0x1
  {t4:x}:\t00000000 \tandi\tt2,t2,0x1
  {t8:x}:\t00000000 \tor\tt5,t5,t2
  {tc:x}:\t00000000 \tmtc1\tt5,$f2
  {t10:x}:\t00000000 \tcvt.s.w\t$f2,$f2
  {t14:x}:\t00000000 \tadd.s\t$f2,$f2,$f2
  {e:x}:\t00000000 \tjr\tra
  {e4:x}:\t00000000 \tsll\tzero,zero,0x0
'''


def u32case(body):
    lines = [l.strip() for l in body.strip().splitlines()]
    out, a = [], 0x1000
    for l in lines:
        op, _, rest = l.partition(' ')
        out.append('  %x:\t00000000 \t%s\t%s' % (a, op, rest.strip())); a += 4
    b = a
    tail = U32_TAIL.format(b=b, b4=b + 4, b8=b + 8, bc=b + 12, b10=b + 16, t=b + 20, t4=b + 24, t8=b + 28, tc=b + 32, t10=b + 36,
                           t14=b + 40, e=b + 44, e4=b + 48)
    text = '\n'.join(out) + '\n' + tail
    code = Code(parse(text), 0x1000, b + 52)
    s = sites(code)
    assert len(s) == 1 and s[0][1] == 'u32->float', s
    return verdict(code, Ranges(code), s[0])


def fcase(body):
    lines = [l.strip() for l in body.strip().splitlines()]
    out, a = [], 0x2000
    for l in lines + ['lui t2,0x4f00', 'mtc1 t2,$f2', 'c.le.s $f2,$f3', 'bc1tl 0x%x' % (0x2000 + 4 * (len(lines) + 7)),
                      'sub.s $f2,$f3,$f2', 'trunc.w.s $f2,$f3', 'jr ra', 'sll zero,zero,0x0', 'trunc.w.s $f2,$f2', 'jr ra', 'sll zero,zero,0x0']:
        op, _, rest = l.partition(' ')
        out.append('  %x:\t00000000 \t%s\t%s' % (a, op, rest.strip())); a += 4
    code = Code(parse('\n'.join(out)), 0x2000, a)
    s = sites(code)
    assert len(s) == 1 and s[0][1] == 'float->u32', s
    return verdict(code, Ranges(code), s[0])


TESTS = [
    # (name, kind, body, expected justified)
    ('lbu byte', 'u', 'lbu t2,0(a0)', True),
    ('andi 0xffff of an argument', 'u', 'andi t2,a1,0xffff', True),
    ('sum of two bytes', 'u', 'lbu t3,0(a0)\nlbu t4,1(a0)\naddu t2,t3,t4', True),
    ('srl 1 of a full word', 'u', 'lw t3,0(a0)\nsrl t2,t3,0x1', True),
    ('byte survives a call in s0', 'u', 'lbu s0,0(a0)\njal 0x9000\nsll zero,zero,0x0\nor t2,s0,zero', True),
    ('byte times 255', 'u', 'lbu t3,0(a0)\naddiu t4,zero,255\nmult t2,t3,t4', True),
    ('lw full word', 'u', 'lw t2,0(a0)', False),
    ('ld doubleword', 'u', 'ld t2,0(a0)', False),
    ('lwu unsigned word', 'u', 'lwu t2,0(a0)', False),
    ('function argument', 'u', 'or t2,a0,zero', False),
    ('unbounded sum: byte + word', 'u', 'lbu t3,0(a0)\nlw t4,4(a0)\naddu t2,t3,t4', False),
    ('bounded parts, sum reaching 2^31', 'u', 'lui t3,0x4000\nlui t4,0x4000\naddu t2,t3,t4', False),
    ('subtraction of bytes (negative)', 'u', 'lbu t3,0(a0)\nlbu t4,1(a0)\nsubu t2,t3,t4', False),
    ('byte clobbered by a call (t2)', 'u', 'lbu t2,0(a0)\njal 0x9000\nsll zero,zero,0x0', False),
    ('call result', 'u', 'jal 0x9000\nsll zero,zero,0x0\nor t2,v0,zero', False),
    ('byte on one path, word on the other', 'u',
     'beq a1,zero,0x1010\nlbu t2,0(a0)\nlw t2,4(a0)\nsll zero,zero,0x0', False),
    ('loop counter', 'u', 'addiu t2,zero,0\naddiu t2,t2,1\nbne t2,a1,0x1004\nsll zero,zero,0x0', False),
    ('byte in a branch-likely slot (not-taken path keeps the word)', 'u',
     'lw t2,0(a0)\nbeql a1,zero,0x100c\nlbu t2,0(a0)\nsll zero,zero,0x0', False),
    ('dead branch-likely slot copy before the target', 'u',
     'lbu t3,0(a0)\nlbu t2,1(a0)\nbeql a1,zero,0x101c\nsrl t2,t3,0x1\nbeq zero,zero,0x101c\nsll zero,zero,0x0\nsrl t2,t3,0x1', True),
    ('jump table: a target reached from the dispatch with a word', 'u',
     'lbu t2,0(a0)\njr a1\nsll zero,zero,0x0\nlw t2,0(a0)\nbeq zero,zero,0x1018\nsll zero,zero,0x0', False),
    ('division by a byte that can be 0', 'u', 'lbu t3,0(a0)\nlbu t4,1(a0)\ndiv zero,t3,t4\nmflo t2', False),
    ('f: byte as float', 'f', 'lbu t3,0(a0)\nmtc1 t3,$f3\ncvt.s.w $f3,$f3', True),
    ('f: byte * 1.0', 'f', 'lbu t3,0(a0)\nmtc1 t3,$f3\ncvt.s.w $f3,$f3\nlui t4,0x3f80\nmtc1 t4,$f4\nmul.s $f3,$f3,$f4', True),
    ('f: byte / byte (divisor may be 0)', 'f',
     'lbu t3,0(a0)\nmtc1 t3,$f3\ncvt.s.w $f3,$f3\nlbu t4,1(a0)\nmtc1 t4,$f4\ncvt.s.w $f4,$f4\ndiv.s $f3,$f3,$f4', False),
    ('f: lwc1 from a pointer', 'f', 'lwc1 $f3,0(a0)', False),
    ('f: word as float (2^31-1 rounds to 2^31)', 'f', 'lw t3,0(a0)\nmtc1 t3,$f3\ncvt.s.w $f3,$f3', False),
    ('f: madd.s with no accumulator set (entry)', 'f', 'lbu t3,0(a0)\nmtc1 t3,$f3\ncvt.s.w $f3,$f3\nmadd.s $f3,$f3,$f3', False),
    ('f: mula.s byte*byte then madd.s byte*byte', 'f',
     'lbu t3,0(a0)\nmtc1 t3,$f3\ncvt.s.w $f3,$f3\nmula.s $f3,$f3\nmadd.s $f3,$f3,$f3', True),
    ('f: mula.s with a word', 'f',
     'lw t3,0(a0)\nmtc1 t3,$f4\ncvt.s.w $f4,$f4\nlbu t3,0(a0)\nmtc1 t3,$f3\ncvt.s.w $f3,$f3\nmula.s $f4,$f4\nmadd.s $f3,$f3,$f3', False),
    ('f: 1.0 on one path, byte / 255.0 on the other, times a byte', 'f',
     'lui t4,0x3f80\nbeq a1,zero,0x2024\nmtc1 t4,$f20\nlbu t3,0(a0)\nmtc1 t3,$f3\ncvt.s.w $f3,$f3\nlui t5,0x437f\nmtc1 t5,$f4\n'
     'div.s $f20,$f3,$f4\nlbu t3,1(a0)\nmtc1 t3,$f5\ncvt.s.w $f5,$f5\nmul.s $f3,$f5,$f20', True),
    ('f: argument register', 'f', 'mov.s $f3,$f12', False),
]


def selftest():
    bad = 0
    for name, kind, body, want in TESTS:
        ok, what = (u32case if kind == 'u' else fcase)(body)
        r = 'ok  ' if ok == want else 'FAIL'
        bad += ok != want
        print('%s %-62s %s (%s)' % (r, name, 'justified' if ok else 'refused', what[:110]))
    print('fixup self-test: %d/%d' % (len(TESTS) - bad, len(TESTS)))
    return 1 if bad else 0


def main(a):
    if a == ['--test']: return selftest()
    if a == ['check']: return check()
    if len(a) in (2, 3) and a[0] == 'scan' and (len(a) == 2 or a[2] == '--tsv'):
        try: addr = int(a[1], 16)
        except ValueError: pass
        else: return scan(addr, len(a) == 3)
    print(__doc__, file=sys.stderr); return 2


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
