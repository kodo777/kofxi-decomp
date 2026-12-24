"""Argument seeds for mipsdiff: real values for a function's integer parameters, run before random mutation.

Three sources, all from the original:
  1. call sites: constants (or words loaded from fixed addresses of the base image) in a0..a3 before each jal, and through
     wrappers: when a caller passes its own incoming parameter on (moved through saved registers, possibly shifted or masked),
     the caller's call sites count too (two levels up);
  2. field cases: the function's own comparisons on its parameters. A small register tracker follows each parameter through
     move/srl/andi/and-with-constant, so it sees `(code >> 8) & 0xF == 4` as the case 4 of the field (shift 8, mask 0xF), a
     direct `code == 0x412` as a whole-value case, `code & 0x10000000` tested against zero as a flag bit, and slti/sltiu bounds;
     each case is written into every base value (the field replaced, the rest kept), flags set and cleared;
  3. runtime: values the port logged at the function's entry (port PORT_ARGLOG=<name>, lines `arglog: <name> a0 a1 a2 a3`),
     passed with --argseed LOG.
"""
import re

M32 = 0xFFFFFFFF
FULL = None


def _w(ram, pc): return int.from_bytes(ram[pc:pc + 4], 'little')


def regmap(params):
    """[(kind, register)] per parameter position, as the EE ABI passes them: integers and pointers in a0..t3 (GPR 4..11) and
    floats in f12..f19, each class numbered on its own (a (float, ptr, ptr) function takes f12, a0, a1). params: the prototype
    string ('p', 'i', 'f' per parameter) or a count (all integers). Every per-parameter list here is indexed by position."""
    if isinstance(params, int): params = 'p' * params
    out = []; ni = nf = 0
    for p in params:                       # past the eighth of a class the argument is on the stack: ('s', None), no register
        if p == 'f': out.append(('f', 12 + nf) if nf < 8 else ('s', None)); nf += 1
        else: out.append(('g', 4 + ni) if ni < 8 else ('s', None)); ni += 1
    return out


def by_position(params, per_reg):
    """per-integer-register lists (a0, a1, ...) placed at their parameter positions (float positions get empty sets)"""
    return [set(per_reg[r - 4]) if k == 'g' and r - 4 < len(per_reg) else set() for k, r in regmap(params)]


def record(m, params):
    """the argument registers of each parameter position at a call (the snapshot recorders)"""
    return tuple((m.gpr[r] if k == 'g' else m.fpr[r] if k == 'f' else 0) & M32 for k, r in regmap(params)) or (m.gpr[4] & M32,)
def _sx(v): return v - 0x10000 if v & 0x8000 else v


CALLER_SAVED = (1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 31)
BRANCH_OPS = {4: 0, 5: 0, 6: 0, 7: 0, 20: 1, 21: 1, 22: 1, 23: 1}        # op -> likely


def _flow(ram, pc):
    """(successors of the instruction at pc, branch target if pc is a branch/jump, likely, call): delay slots handled by the caller"""
    w = _w(ram, pc); op = w >> 26; rt = (w >> 16) & 31; fn = w & 63
    if op in BRANCH_OPS: return pc + 4 + (_sx(w & 0xFFFF) << 2), BRANCH_OPS[op], False, False
    if op == 1 and rt in (0, 1, 2, 3, 16, 17, 18, 19):
        return pc + 4 + (_sx(w & 0xFFFF) << 2), rt in (2, 3, 18, 19), rt >= 16, False
    if op == 2: return ((pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2)), False, None, True     # j: unconditional
    if op == 3: return None, False, True, False                                             # jal: a call
    if op == 0 and fn == 9: return None, False, True, False                                 # jalr
    if op == 0 and fn == 8: return None, False, None, True                                  # jr: the end
    return None, False, False, False


def track(ram, lo, hi, init, on_cmp=None, stop=None):
    """dataflow over [lo, hi) along branches (delay slots included, likely branches' slots only when taken; a call's caller-saved
    registers are lost after it): regs[r] = (param, shift, mask, add) for registers holding ((param >> shift) & mask) + add (mask None: all
    bits), consts[r] = known constants; at a join a register keeps the first value that reached it (a may-analysis: these are
    input seeds, not facts). on_cmp(param, shift, mask, kind, value) for comparisons; stop: return the state on entry to that pc"""
    ins = {lo: (dict(init), {0: 0})}; work = [lo]; seen_cmp = set(); visits = {}
    def merge(pc, st):
        if not (lo <= pc < hi): return
        if pc not in ins: ins[pc] = (dict(st[0]), dict(st[1])); work.append(pc); return
        r0, c0 = ins[pc]; ch = False
        for k, v in st[0].items():
            if k not in r0: r0[k] = v; ch = True
        for k, v in st[1].items():
            if k not in c0 and k not in r0: c0[k] = v; ch = True
        if ch: work.append(pc)
    def cmp_once(*a):
        if on_cmp and a not in seen_cmp: seen_cmp.add(a); on_cmp(*a)
    while work:
        pc = work.pop()
        visits[pc] = visits.get(pc, 0) + 1
        if visits[pc] > 50: continue
        regs, consts = dict(ins[pc][0]), dict(ins[pc][1])
        tgt, likely, kind, uncond = _flow(ram, pc)
        _step(ram, pc, regs, consts, cmp_once)
        if tgt is None and kind is False and not uncond:                 # an ordinary instruction
            merge(pc + 4, (regs, consts)); continue
        # a branch, jump or call at pc: run its delay slot here
        st_d = (dict(regs), dict(consts)); _step(ram, pc + 4, st_d[0], st_d[1], cmp_once)
        if kind is True:                                                 # a call (jal/jalr; bltzal family as a call too)
            for r in CALLER_SAVED: st_d[0].pop(r, None); st_d[1].pop(r, None)
        if tgt is not None and kind is not True: merge(tgt, st_d)
        w_ = _w(ram, pc)
        if w_ >> 26 == 0 and w_ & 63 == 8 and (w_ >> 21) & 31 != 31:   # jr through a jump table: every entry is a successor
            for t_ in jump_table(ram, pc, lo, hi): merge(t_, st_d)
        if uncond: continue
        merge(pc + 8, st_d if not likely else (regs, consts))
    return ins.get(stop, ({}, {})) if stop is not None else (ins, None)


def jump_table(ram, pc, lo, hi):
    """targets of the `jr rX` at pc when rX was loaded from a table: lui/addiu base, lw rX, imm(...) in the 8 instructions
    before; the entry count from an sltiu bound in the 16 before (else entries while they point inside [lo, hi))"""
    r = (_w(ram, pc) >> 21) & 31; base = None; n = None; hi_ = {}
    for q in range(max(lo, pc - 64), pc, 4):
        w = _w(ram, q); op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31
        if op == 15: hi_[rt] = (w & 0xFFFF) << 16
        elif op == 9 and rs in hi_: hi_[rt] = (hi_[rs] + _sx(w & 0xFFFF)) & M32; base = hi_[rt]
        elif op == 35 and rt == r and q >= pc - 32 and base is not None: base = (base + _sx(w & 0xFFFF)) & M32
        elif op == 11: n = _sx(w & 0xFFFF)
    out = []
    if base is None or not (0x100000 <= base < len(ram) - 4): return out
    for k in range(n if n and 0 < n <= 512 else 512):
        t = _w(ram, base + 4 * k)
        if not (lo <= t < hi) or t & 3:
            if n: continue
            break
        out.append(t)
    return out


def _step(ram, pc, regs, consts, on_cmp=None):
    def kill(r): regs.pop(r, None); consts.pop(r, None)
    if True:
        w = _w(ram, pc); op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; rd = (w >> 11) & 31; sa = (w >> 6) & 31
        imm = w & 0xFFFF; fn = w & 63
        if op == 0:
            if fn in (0x25, 0x2D, 0x21) and (rt == 0 or rs == 0):          # or/daddu/addu with zero: a move
                src = rs if rt == 0 else rt
                v = regs.get(src); c = consts.get(src); kill(rd)
                if rd and v: regs[rd] = v
                if rd and c is not None: consts[rd] = c
            elif fn in (2, 0x3A) and rt in regs:                           # srl / dsrl
                p, s, m, d = regs[rt]; kill(rd)
                if rd and d == 0: regs[rd] = (p, s + sa, (m >> sa) if m is not None else (M32 >> (s + sa)), 0)
            elif fn == 0x24 and (rs in regs and rt in consts or rt in regs and rs in consts):   # and with a constant mask
                v, c = (regs[rs], consts[rt]) if rs in regs else (regs[rt], consts[rs]); p, s, m, d = v; kill(rd)
                if rd and d == 0: regs[rd] = (p, s, c & (m if m is not None else M32 >> s), 0)
            elif fn in (0x25, 0x26, 0x21, 0x2D) and (rs in regs) != (rt in regs):        # or/xor/addu with an untracked value:
                v = regs[rs] if rs in regs else regs[rt]; kill(rd)                     # the parameter's other fields are kept
                if rd: regs[rd] = v                                                    # (code = (code & 0xFF) | 0x30000100)
            elif fn in (0x2A, 0x2B) and on_cmp and (rs in regs and rt in consts):            # slt/sltu field, const
                p, s, m, d = regs[rs]; on_cmp(p, s, m, 'lt', (consts[rt] - d) & M32); kill(rd)
            elif fn in (0x2A, 0x2B) and on_cmp and (rt in regs and rs in consts):
                p, s, m, d = regs[rt]; on_cmp(p, s, m, 'lt', (consts[rs] + 1 - d) & M32); kill(rd)
            elif fn in (8, 9, 0x0C, 0x0D, 0x0F) or fn in (0x18, 0x19, 0x1A, 0x1B): pass    # jr/jalr/syscall/break/sync, mult/div
            elif rd: kill(rd)
        elif op == 15: kill(rt); consts[rt] = imm << 16
        elif op in (13, 14):                                               # ori / xori
            c = consts.get(rs); v = regs.get(rs); kill(rt)
            if c is not None: consts[rt] = c | imm if op == 13 else c ^ imm
            elif v: regs[rt] = v
        elif op in (9, 25):                                                # addiu / daddiu
            c = consts.get(rs); v = regs.get(rs); kill(rt)
            if c is not None: consts[rt] = (c + _sx(imm)) & M32
            elif v: regs[rt] = v[:3] + (v[3] + _sx(imm),)                  # a field plus a constant (idx - 110 < 2: cases 110, 111)
        elif op == 12:                                                     # andi
            v = regs.get(rs); kill(rt)
            if v and v[3] == 0: p, s, m, d = v; regs[rt] = (p, s, imm & (m if m is not None else M32 >> s), 0)
        elif op in (10, 11):                                               # slti / sltiu
            v = regs.get(rs); kill(rt)
            if v and on_cmp:
                on_cmp(*v[:3], 'lt', (_sx(imm) - v[3]) & M32)
                if v[3] and 0 < _sx(imm) <= 64:                            # field + d < n with d != 0: the window -d .. n-1-d
                    for x in range(_sx(imm)): on_cmp(*v[:3], 'eq', (x - v[3]) & M32)
        elif op in (4, 5, 20, 21):                                         # beq/bne(l)
            if on_cmp and not (rs == 0 and rt == 0):
                for a, b in ((rs, rt), (rt, rs)):
                    if a in regs and b in consts:
                        p, s, m, d = regs[a]; on_cmp(p, s, m, 'eq', (consts[b] - d) & M32)
        elif op in (6, 7, 22, 23, 1):                                      # blez/bgtz/bltz/bgez on a field: sign/zero cases
            if on_cmp and rs in regs: p, s, m, d = regs[rs]; on_cmp(p, s, m, 'eq', (-d) & M32)
        elif op == 3 or op == 2: pass                                      # jal/j (the delay slot is the next instruction)
        elif op in (32, 33, 34, 35, 36, 37, 38, 39, 55, 30, 49, 53): kill(rt)   # loads
        elif op in (40, 41, 43, 63, 31, 57, 61, 47): pass                  # stores, cache
        elif op == 28: kill(rd)                                            # MMI: rd
        elif op == 17 or op == 18: kill(rt) if rs in (0, 1, 2) else None   # mfc1/dmfc1/cfc1 (and the COP2 moves)
        else: kill(rt)


def field_cases(ram, lo, hi, params):
    """{param position: set((shift, mask, value))} from the function's comparisons on its integer parameters"""
    rm = regmap(params)
    out = {i: set() for i in range(len(rm))}
    def on_cmp(p, s, m, kind, v):
        if p not in out: return
        if kind == 'lt':
            for d in (-1, 0): out[p].add((s, m, (v + d) & M32))
            if 0 < v <= 64:                                                # a switch bound: every case below it
                for x in range(v): out[p].add((s, m, x))
        else:
            out[p].add((s, m, v & M32))
            if m is not None and 1 < bin(m).count('1') <= 4 and (m // (m & -m)) & (m // (m & -m) + 1) == 0:   # contiguous
                for x in range(0, m + 1, m & -m): out[p].add((s, m, x))       # a small field (up to 16 values): all of them
            if m is not None and m & (m - 1) == 0 and v == 0: out[p].add((s, m, m))   # a flag test: set and clear
    track(ram, lo, hi, {r: (i, 0, None, 0) for i, (k, r) in enumerate(rm) if k == 'g' and r < 8}, on_cmp)
    return out


def callsite_values(ram, target, params, code_lo, code_hi, func_start, callsite_args, depth=2, seen=None):
    """[set()] per parameter position: call-site constants, plus wrappers' call sites when the parameter is the wrapper's own
    parameter (wrappers are followed through a0..a3 as all-integer functions)"""
    seen = seen if seen is not None else set()
    rm = regmap(params)
    out = by_position(params, callsite_args(ram, target, sum(1 for k, _ in rm if k == 'g')))
    if depth == 0 or target in seen: return out
    seen.add(target)
    jal = 0x0C000000 | (target >> 2)
    for pc in range(code_lo, code_hi, 4):
        if _w(ram, pc) != jal: continue
        f = func_start(pc)
        if f is None or f in seen: continue
        regs, consts = track(ram, f, pc + 4, {4 + i: (i, 0, None, 0) for i in range(4)}, stop=pc)
        regs, consts = dict(regs), dict(consts); _step(ram, pc + 4, regs, consts)          # the jal's delay slot
        for i, (k_, r_) in enumerate(rm):
            v = regs.get(r_) if k_ == 'g' and r_ < 8 else None
            if not v: continue
            p, s, m, d = v                                                 # the wrapper's parameter p, shifted and masked, plus d
            up = callsite_values(ram, f, p + 1, code_lo, code_hi, func_start, callsite_args, depth - 1, seen)
            for x in up[p]: out[i].add((((x >> s) & (m if m is not None else M32)) + d) & M32)
    return out


def runtime_values(path, name, params):
    """[set()] per parameter position from the port's arglog lines (`arglog: NAME a0 a1 a2 a3`: integer registers)"""
    rm = regmap(params); out = [set() for _ in rm]
    if not path: return out
    for line in open(path, errors='replace'):
        m_ = re.search(r'arglog: (\S+) ((?:0x[0-9A-Fa-f]+ ?)+)', line)
        if not m_ or m_.group(1) != name: continue
        xs = m_.group(2).split()
        for i, (k, r) in enumerate(rm):
            if k == 'g' and r - 4 < len(xs): out[i].add(int(xs[r - 4], 16))
    return out


def runtime_tuples(path, name, params):
    """the --argseed tuples whole, in file order (a call's arguments together: e.g. aligned dst + aligned src + a long n), at their
    parameter positions (the log holds integer registers; float positions get 0)"""
    rm = regmap(params); out = []
    if not path: return out
    for line in open(path, errors='replace'):
        m_ = re.search(r'arglog: (\S+) ((?:0x[0-9A-Fa-f]+ ?)+)', line)
        if m_ and m_.group(1) == name:
            xs = [int(x, 16) for x in m_.group(2).split()] + [0] * 8
            out.append(tuple(xs[r - 4] if k == 'g' else 0 for k, r in rm))
    return out


def apply_case(base, case):
    s, m, v = case
    if m is None: return (v << s) & M32
    return (base & ~((m << s) & M32) | ((v & m) << s)) & M32


def seeds(ram, opc, lo, hi, params, code_lo, code_hi, func_start, callsite_args, name, arglog=None, cap=20000, snap=None):
    """(argument tuples to run first, {param: cases} for field-aware mutation, per-parameter base values, report lines)"""
    n = len(params)
    ints = [i for i, p in enumerate(params) if p != 'f']
    cs = callsite_values(ram, opc, params, code_lo, code_hi, func_start, callsite_args)
    rt = runtime_values(arglog, name, params)
    sv, stuples, nf = snap if snap else ([set() for _ in range(n)], [], 0)
    cases = field_cases(ram, lo, hi, params)
    bases = [sorted(cs[i] | rt[i] | sv[i] | {0}) for i in range(n)]
    out = []; seen = set()
    def add(t):
        if t not in seen and len(out) < cap: seen.add(t); out.append(t)
    for t in stuples: add(tuple((list(t) + [0] * n)[:n]))             # the snapshot tuples whole, as the game passed them
    for t in runtime_tuples(arglog, name, params): add(t)                    # the runtime tuples whole (as the comment below says)
    # the runtime tuples whole (the parameters together, as the game passed them), then each parameter's values over the
    # first value of the others, then every case written into every base value of its parameter
    first = [bases[i][0] if i in ints else 0 for i in range(n)]
    for i in ints:
        for b in bases[i]:
            t = list(first); t[i] = b; add(tuple(t))
    ctx = [tuple((list(t) + [0] * n)[:n]) for t in stuples[:64]] + [tuple(first)]   # the snapshot tuples as contexts: a case
    for i in ints:                                                       # written into a real call keeps its other arguments
        for c in sorted(cases.get(i, ()), key=lambda c: (c[0], c[1] or 0, c[2])):
            for t0 in ctx:
                t = list(t0); t[i] = apply_case(t0[i], c); add(tuple(t))
    for i in ints:
        for b in bases[i]:
            for c in sorted(cases.get(i, ()), key=lambda c: (c[0], c[1] or 0, c[2])):
                t = list(first); t[i] = apply_case(b, c); add(tuple(t))
    rep = ['argument seeds: %d tuples; per parameter: %s' % (len(out), ', '.join(
        '%s %d call-site + %d runtime + %d snapshot values, %d field cases' % (
            'a%d' % (regmap(params)[i][1] - 4) if regmap(params)[i][0] == 'g' else 'stack%d' % i, len(cs[i]), len(rt[i]), len(sv[i]), len(cases.get(i, ())))
        for i in ints)) + ('; %d snapshot tuples from %d callers' % (len(stuples), nf) if snap else '')]
    return out, cases, bases, rep


def sample_callers(machs, target, params, code_lo, code_hi, func_start, callsite_args, in_game, steps=200_000, per=24, seed=7):
    """values the game passes in the snapshots: every game caller of target (and the callers of those, two levels) runs on each
    base image with its own call-site values (and 0) as arguments, target's entry replaced by a recorder that logs a0..a3 and
    returns -1. [set()] per parameter, and the distinct tuples in the order found"""
    import random
    rnd = random.Random(seed)
    ram = machs[0].m.ram
    def callers(t):
        jal = 0x0C000000 | (t >> 2); out = set()
        for pc in range(code_lo, code_hi, 4):
            if _w(ram, pc) == jal:
                f = func_start(pc)
                if f is not None and in_game(f): out.add(f)
        return out
    lvl1 = callers(target); lvl2 = set()
    for f in lvl1: lvl2 |= callers(f)
    funcs = sorted(lvl1) + sorted(lvl2 - lvl1 - {target})
    log = []; seen = set()
    nparams = len(regmap(params))
    def rec(m):
        t = record(m, params)
        if t not in seen: seen.add(t); log.append(t)
        m.gpr[2] = M32 | (0xFFFFFFFF << 32)
    for mach in machs:
        old = mach.opaque.get(target); mach.opaque[target] = ('argseed recorder', rec)
        try:
            for f in funcs:
                cs = callsite_args(ram, f, 4)
                tries = {(0, 0, 0, 0)}
                for _ in range(per):
                    tries.add(tuple(rnd.choice(sorted(c) + [0, 1]) if c else rnd.choice((0, 0, 1, 2)) for c in cs))
                for t in sorted(tries):
                    try: mach.run(f, list(t), [], {}, max_steps=steps)
                    except Exception: pass
        finally:
            if old is None: mach.opaque.pop(target, None)
            else: mach.opaque[target] = old
    out = [set() for _ in range(nparams)]
    for t in log:
        for i in range(min(nparams, len(t))): out[i].add(t[i])
    return out, log, len(funcs)


# the frame sampler's view of the game (base images are PCSX2 snapshots of this build): the two libpad DMA frames of port 0
# (button word at +2/+3, active low; build/mipsdiff/base*.bin show 00 73 FF FF 7F 7F 7F 7F there), and the per-frame queue
# counters the main loop's draw/print flushes reset after sys_updateFrame (gfx_flushPrintQueue: g_1da2a10; gfx_flushDrawQueue,
# which needs VU0 macro mode: the prim count at 0x1DA29E0). Zeroing them stands for the flushes; nothing drawn is compared.
PAD_FRAMES = (0x9BEB40, 0x9BEBC0)
FRAME_RESETS = (0x1DA2A10, 0x1DA29E0)


def sample_frames(machs, target, params, root, frames=600, hold=8, seed=3, cache=None):
    """values the game passes in the snapshots' own state: `frames` frames of root (sys_updateFrame) on each base image, each
    frame's writes kept (stack aside), random buttons held for hold/2 frames out of every hold, target's entry replaced by a
    recorder (logs a0..a3, returns -1). Returns ([set()] per parameter, tuples in order, frames run per base)"""
    import random, json, os
    nparams = len(regmap(params))
    if cache and os.path.exists(cache):
        j = json.load(open(cache)); log = [tuple(t) for t in j['tuples']]; ran = j['frames']
    else:
        log = []; seen = set(); ran = []
        def rec(m):
            t = record(m, params)
            if t not in seen: seen.add(t); log.append(t)
            m.gpr[2] = (1 << 64) - 1
        for mach in machs:
            rnd = random.Random(seed); old = mach.opaque.get(target); mach.opaque[target] = ('argseed recorder', rec)
            saved = []; btn = 0xFFFF; n = 0
            try:
                for fr in range(frames):
                    if fr % hold == 0: btn = 0xFFFF & ~(1 << rnd.randrange(16)) & ~((1 << rnd.randrange(16)) if rnd.random() < .5 else 0)
                    if fr % hold == hold // 2: btn = 0xFFFF
                    mem = {}
                    for b in PAD_FRAMES: mem[b + 2] = btn & 0xFF; mem[b + 3] = btn >> 8
                    for a in FRAME_RESETS:
                        for k in range(4): mem[a + k] = 0
                    r = mach.run(root, [], [], mem, max_steps=50_000_000)
                    if r.status != 'ok': break
                    for a, v in r.mem.items():                         # keep the frame (journaled so the image is restored)
                        bm, bo = mach.m._where(a, 1); saved.append((bm, bo, bm[bo])); bm[bo] = v
                    n += 1
            finally:
                for bm, bo, v in reversed(saved): bm[bo] = v
                if old is None: mach.opaque.pop(target, None)
                else: mach.opaque[target] = old
            ran.append(n)
        if cache:
            os.makedirs(os.path.dirname(cache), exist_ok=True)
            json.dump({'tuples': [list(t) for t in log], 'frames': ran}, open(cache, 'w'))
    out = [set() for _ in range(nparams)]
    for t in log:
        for i in range(min(nparams, len(t))): out[i].add(t[i])
    return out, log, ran


def presets(name, root):
    """[(preset name, {address: byte, 'rets': {function: values}})] for function `name` from config/mipsdiff_presets.tsv"""
    import os
    p = os.path.join(root, 'config', 'mipsdiff_presets.tsv'); out = []
    if not os.path.exists(p): return out
    syms = {}
    for l in open(os.path.join(root, 'config', 'symbol_addrs.txt')):
        m_ = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+);', l)
        if m_: syms[m_.group(1)] = int(m_.group(2), 16)
    def addr(t):
        t = t.strip(); m_ = re.fullmatch(r'(\w+?)(?:\+(0x[0-9A-Fa-f]+))?', t)
        if t.startswith('0x') and '+' not in t: return int(t, 16)
        return syms[m_.group(1)] + (int(m_.group(2), 16) if m_.group(2) else 0)
    for l in open(p):
        if l.startswith('#') or not l.strip(): continue
        c = l.rstrip('\n').split('\t')
        if c[0] != name: continue
        mem = {}
        for part in c[2].split(';'):
            loc, val = part.split('=')
            if loc.startswith('ret@'):                  # ret@FUNC=V[,V...]: an opaque library function's return values, in call
                rets = mem.setdefault('rets', {})       # order, the last one repeating (mipsdiff.opaque_model)
                rets[addr(loc[4:])] = tuple(int(x, 0) for x in val.split(','))
                continue
            loc, width = loc.rsplit(':', 1)
            m_ = re.fullmatch(r'(.+?)\+(0x[0-9A-Fa-f]+)\*(\d+)', loc)
            base, stride, n = (addr(m_.group(1)), int(m_.group(2), 16), int(m_.group(3))) if m_ else (addr(loc), 0, 1)
            v = int(val, 0)
            for k in range(n):
                for b in range(int(width)): mem[base + k * stride + b] = (v >> (8 * b)) & 255
        out.append((c[1], mem))
    return out

