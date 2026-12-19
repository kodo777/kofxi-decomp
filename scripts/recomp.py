#!/usr/bin/env python3
"""recomp: static recompilation of pure library functions (no hardware, no syscalls) from the original MIPS into portable C over
an EE register context, for the port (docs/PORT.md 'Recompiled library functions').

  recomp.py [--out FILE] [--list config/port_recomp.tsv]

config/port_recomp.tsv: address, then the C prototype the game calls it with (`-` for a function only other recompiled code
calls). Callees that have no host version and lie outside every game unit are recompiled too (listed in the output's header).
The output (build/port/gen/recomp.c by default, generated, never committed) compiles both natively and with CodeWarrior:
`scripts/mipsdiff/mipsdiff.py check recomp --src build/port/gen/recomp.c` checks every function against the original.
Exit 2 on an instruction it does not translate (named, with the function).
"""
import json, os, re, struct, sys, bisect

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ELF = os.path.join(R, 'orig/SLPS_256.60')
CODE_LO, CODE_HI = 0x100000, 0x358400
RODATA = (0x3D4700, 0x405700)
GPR = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
       's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']

class Unsupported(Exception): pass

def load():
    e = open(ELF, 'rb').read()
    def w(a): return struct.unpack_from('<I', e, a - 0x100000 + 0x100)[0]
    labels = sorted(int(k, 16) for k in json.load(open(os.path.join(R, 'build/labels.json'))))
    return e, w, labels

def host_defined():
    """FUN_xxxxxxxx names that already have a host version (defined in port/ C sources)"""
    out = set()
    for dp, dn, fn in os.walk(os.path.join(R, 'port')):
        for f in fn:
            if f.endswith('.c'):
                for m in re.finditer(r'^[A-Za-z_][\w \*]*\b(FUN_00[0-9a-f]{6})\s*\(', open(os.path.join(dp, f), errors='replace').read(), re.M):
                    out.add(int(m.group(1)[4:], 16))
    return out

def game_ranges():
    out = []
    for l in open(os.path.join(R, 'config/cfiles.tsv')):
        p = l.rstrip('\n').split('\t')
        if len(p) >= 3 and p[1].startswith('0x'): out.append((int(p[1], 16), int(p[2], 16)))
    for f in os.listdir(os.path.join(R, 'nonmatching')):
        m = re.match(r'fun_00([0-9a-f]{6})\.c$', f)
        if m: out.append((int(m.group(1), 16), int(m.group(1), 16) + 1))
    return out

def sx16(x): return x - 0x10000 if x & 0x8000 else x

def r(n): return '0' if n == 0 else 'c->r[%d]' % n
def s32(e): return '(s64)(s32)(%s)' % e

class Fn:
    def __init__(self, addr, end, w, ctx):
        self.addr, self.end, self.w, self.ctx = addr, end, w, ctx
        self.targets = set(); self.calls = set(); self.jtab = []

    def set(self, n, e):
        return '' if n == 0 else 'c->r[%d] = %s;' % (n, e)

    def insn(self, pc):
        """C for one non-branch instruction at pc"""
        x = self.w(pc); op = x >> 26; rs = (x >> 21) & 31; rt = (x >> 16) & 31; rd = (x >> 11) & 31; sa = (x >> 6) & 31
        fn = x & 63; imm = x & 0xFFFF; si = sx16(imm)
        RS, RT = r(rs), r(rt)
        if x == 0: return ''
        if op == 0:
            if fn == 0: return self.set(rd, s32('(u32)%s << %d' % (RT, sa)))
            if fn == 2: return self.set(rd, s32('(u32)%s >> %d' % (RT, sa)))
            if fn == 3: return self.set(rd, s32('(s32)%s >> %d' % (RT, sa)))
            if fn == 4: return self.set(rd, s32('(u32)%s << (%s & 31)' % (RT, RS)))
            if fn == 6: return self.set(rd, s32('(u32)%s >> (%s & 31)' % (RT, RS)))
            if fn == 7: return self.set(rd, s32('(s32)%s >> (%s & 31)' % (RT, RS)))
            if fn == 10: return 'if (%s == 0) %s' % (RT, self.set(rd, RS) or ';')
            if fn == 11: return 'if (%s != 0) %s' % (RT, self.set(rd, RS) or ';')
            if fn == 15: return ''                                   # sync
            if fn == 13: return 'port_recomp_break(0x%X);' % pc
            if fn == 16: return self.set(rd, 'c->hi')
            if fn == 18: return self.set(rd, 'c->lo')
            if fn == 17: return 'c->hi = %s;' % RS
            if fn == 19: return 'c->lo = %s;' % RS
            if fn == 20: return self.set(rd, '(u64)%s << (%s & 63)' % (RT, RS))
            if fn == 22: return self.set(rd, '(u64)%s >> (%s & 63)' % (RT, RS))
            if fn == 23: return self.set(rd, '(u64)((s64)%s >> (%s & 63))' % (RT, RS))
            if fn in (24, 25):                                       # mult/multu (rd gets lo)
                t = 's64' if fn == 24 else 'u64'; c = 's32' if fn == 24 else 'u32'
                return '{ u64 p_ = (u64)((%s)(%s)%s * (%s)(%s)%s); c->lo = %s; c->hi = %s; %s }' % (
                    t, c, RS, t, c, RT, s32('p_'), s32('p_ >> 32'), self.set(rd, 'c->lo'))
            if fn in (26, 27): return 'ee_div(&c->lo, &c->hi, %s, %s, %d);' % (RS, RT, fn == 26)
            if fn == 32 or fn == 33: return self.set(rd, s32('(u32)%s + (u32)%s' % (RS, RT)))
            if fn == 34 or fn == 35: return self.set(rd, s32('(u32)%s - (u32)%s' % (RS, RT)))
            if fn == 36: return self.set(rd, '%s & %s' % (RS, RT))
            if fn == 37: return self.set(rd, '%s | %s' % (RS, RT))
            if fn == 38: return self.set(rd, '%s ^ %s' % (RS, RT))
            if fn == 39: return self.set(rd, '~(%s | %s)' % (RS, RT))
            if fn == 42: return self.set(rd, '(s64)%s < (s64)%s' % (RS, RT))
            if fn == 43: return self.set(rd, '(u64)%s < (u64)%s' % (RS, RT))
            if fn == 44 or fn == 45: return self.set(rd, '%s + %s' % (RS, RT))
            if fn == 46 or fn == 47: return self.set(rd, '%s - %s' % (RS, RT))
            if fn == 56: return self.set(rd, '(u64)%s << %d' % (RT, sa))
            if fn == 58: return self.set(rd, '(u64)%s >> %d' % (RT, sa))
            if fn == 59: return self.set(rd, '(u64)((s64)%s >> %d)' % (RT, sa))
            if fn == 60: return self.set(rd, '(u64)%s << %d' % (RT, sa + 32))
            if fn == 62: return self.set(rd, '(u64)%s >> %d' % (RT, sa + 32))
            if fn == 63: return self.set(rd, '(u64)((s64)%s >> %d)' % (RT, sa + 32))
        if op in (8, 9): return self.set(rt, s32('(u32)%s + %d' % (RS, si)))
        if op == 10: return self.set(rt, '(s64)%s < (s64)%d' % (RS, si))
        if op == 11: return self.set(rt, '(u64)%s < (u64)(s64)%d' % (RS, si))
        if op == 12: return self.set(rt, '%s & 0x%X' % (RS, imm))
        if op == 13: return self.set(rt, '%s | 0x%X' % (RS, imm))
        if op == 14: return self.set(rt, '%s ^ 0x%X' % (RS, imm))
        if op == 15: return self.set(rt, '(u64)(s64)(s32)0x%X' % (imm << 16))
        if op in (24, 25): return self.set(rt, '%s + (s64)%d' % (RS, si))
        A = 'EA((u32)%s + %d)' % (RS, si)
        loads = {32: ('s8', 1), 33: ('s16', 1), 35: ('s32', 1), 36: ('u8', 0), 37: ('u16', 0), 39: ('u32', 0), 55: ('u64', 0)}
        if op in loads:
            t, sg = loads[op]
            return self.set(rt, '(u64)(%s)*(%s *)%s' % ('s64' if sg else 'u64', t, A))
        stores = {40: 'u8', 41: 'u16', 43: 'u32', 63: 'u64'}
        if op in stores: return '*(%s *)%s = (%s)%s;' % (stores[op], A, stores[op], RT)
        if op == 30:                                                  # lq
            a = 'EA(((u32)%s + %d) & ~15u)' % (RS, si)
            return '' if rt == 0 else '{ u64 *q_ = (u64 *)%s; c->r[%d] = q_[0]; c->rh[%d] = q_[1]; }' % (a, rt, rt)
        if op == 31:                                                  # sq
            a = 'EA(((u32)%s + %d) & ~15u)' % (RS, si)
            return '{ u64 *q_ = (u64 *)%s; q_[0] = %s; q_[1] = %s; }' % (a, RT, '0' if rt == 0 else 'c->rh[%d]' % rt)
        if op == 28:                                                  # MMI
            if fn == 24 and sa == 0:                                  # mult1
                return '{ u64 p_ = (u64)((s64)(s32)%s * (s64)(s32)%s); c->lo1 = %s; c->hi1 = %s; %s }' % (
                    RS, RT, s32('p_'), s32('p_ >> 32'), self.set(rd, 'c->lo1'))
            if fn == 41 and sa == 18:                                 # por
                return '' if rd == 0 else 'c->r[%d] = %s | %s; c->rh[%d] = %s | %s;' % (
                    rd, RS, RT, rd, '0' if rs == 0 else 'c->rh[%d]' % rs, '0' if rt == 0 else 'c->rh[%d]' % rt)
        raise Unsupported('0x%08X at 0x%X' % (x, pc))

    def branch(self, pc):
        """(kind, condition C or None, target) for a control-transfer instruction, or None"""
        x = self.w(pc); op = x >> 26; rs = (x >> 21) & 31; rt = (x >> 16) & 31; fn = x & 63
        tgt = (pc + 4 + (sx16(x & 0xFFFF) << 2)) & 0xFFFFFFFF
        RS, RT = r(rs), r(rt)
        if op == 0 and fn == 8: return ('jr', rs, None)
        if op == 0 and fn == 9: raise Unsupported('jalr at 0x%X' % pc)
        if op == 2: return ('j', None, (pc & 0xF0000000) | ((x & 0x3FFFFFF) << 2))
        if op == 3: return ('jal', None, (pc & 0xF0000000) | ((x & 0x3FFFFFF) << 2))
        conds = {4: '%s == %s' % (RS, RT), 5: '%s != %s' % (RS, RT), 6: '(s64)%s <= 0' % RS, 7: '(s64)%s > 0' % RS}
        if op in conds: return ('b', conds[op], tgt)
        if op in (20, 21, 22, 23): return ('l', conds[op - 16], tgt)
        if op == 1:
            c = {0: '(s64)%s < 0' % RS, 1: '(s64)%s >= 0' % RS}
            if rt in (0, 1): return ('b', c[rt], tgt)
            if rt in (2, 3): return ('l', c[rt - 2], tgt)
            if rt in (16, 17, 18, 19): raise Unsupported('bltzal/bgezal at 0x%X' % pc)
        if op == 0 and fn == 12: raise Unsupported('syscall at 0x%X' % pc)
        if op == 16: raise Unsupported('COP0 at 0x%X' % pc)
        return None

    def emit(self):
        out = []; pc = self.addr
        hwreg = {}                                         # hardware: a register-space page (EE, VU, GS, IOP) used as a base
        for p in range(self.addr, self.end, 4):
            x = self.w(p); op = x >> 26; rs = (x >> 21) & 31; rt = (x >> 16) & 31; rd = (x >> 11) & 31
            if op == 15:
                if 0x1000 <= (x & 0xFFFF) < 0x2000: hwreg[rt] = x & 0xFFFF
                else: hwreg.pop(rt, None)
                continue
            if op in (32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 46, 55, 63, 30, 31) and rs in hwreg:
                raise Unsupported('hardware register page 0x%04X0000 accessed at 0x%X' % (hwreg[rs], p))
            dest = rd if op == 0 or op == 28 else rt if op in (8, 9, 10, 11, 12, 13, 14, 24, 25) or 32 <= op <= 39 or op == 55 or op == 30 else None
            if op == 13 and rs in hwreg and dest is not None: hwreg[dest] = hwreg[rs]; continue   # ori keeps the page
            if op in (8, 9) and rs in hwreg and dest is not None: hwreg[dest] = hwreg[rs]; continue
            if dest is not None: hwreg.pop(dest, None)
        for p in range(self.addr, self.end, 4):
            b = self.branch(p)
            if b and b[0] in ('b', 'l', 'j') and b[2] is not None:
                if not (self.addr <= b[2] < self.end): raise Unsupported('branch out of the function at 0x%X' % p)
                self.targets.add(b[2])
        # jump-table targets: words in .rodata pointing into the function
        for a in range(RODATA[0], RODATA[1], 4):
            v = self.ctx['w'](a)
            if self.addr <= v < self.end and not v & 3: self.jtab.append(v); self.targets.add(v)
        skip = set()
        for p in range(self.addr, self.end, 4):
            if p in self.targets: out.append('L_%X:;' % p)
            if p in skip: continue
            b = self.branch(p)
            if not b:
                s = self.insn(p)
                if s: out.append('    ' + s)
                continue
            kind, cond, tgt = b
            delay = self.insn(p + 4) if not self.branch(p + 4) else None
            if delay is None and p + 4 < self.end: raise Unsupported('branch in a delay slot at 0x%X' % (p + 4))
            skip.add(p + 4)
            if p + 4 in self.targets: raise Unsupported('a delay slot that is a branch target at 0x%X' % (p + 4))
            if kind == 'b':
                out.append('    { int br_ = %s; %s if (br_) goto L_%X; }' % (cond, delay, tgt))
            elif kind == 'l':
                out.append('    if (%s) { %s goto L_%X; }' % (cond, delay, tgt))
            elif kind == 'j':
                out.append('    %s goto L_%X;' % (delay, tgt))
            elif kind == 'jal':
                self.calls.add(tgt)
                out.append('    %s c->r[31] = 0x%X; CALL_%X(c);' % (delay, p + 8, tgt))
            elif kind == 'jr':
                if cond == 31: out.append('    %s return;' % delay)
                else:
                    cases = ' '.join('case 0x%X: goto L_%X;' % (t, t) for t in sorted(set(self.jtab)))
                    if not cases: raise Unsupported('jr through a register with no jump table at 0x%X' % p)
                    out.append('    { u32 t_ = (u32)%s; %s switch (t_) { %s default: port_recomp_break(0x%X); return; } }' % (r(cond), delay, cases, p))
        out.append('    return;')
        return out

PROTO = re.compile(r'^\s*(?P<ret>[\w\s\*]+?)\s*\b(?P<name>FUN_00[0-9a-f]{6})\s*\((?P<args>[^)]*)\)\s*$')

def wrapper(addr, proto):
    m = PROTO.match(proto)
    if not m: raise SystemExit('bad prototype for 0x%X: %s' % (addr, proto))
    ret = m.group('ret').strip(); args = [a.strip() for a in m.group('args').split(',') if a.strip() and a.strip() != 'void']
    names = []; decl = []
    for i, a in enumerate(args):
        if re.search(r'\b(float|double)\b', a) and '*' not in a: raise SystemExit('float parameter in 0x%X: not supported yet' % addr)
        if re.search(r'\blong\s+long\b', a): raise SystemExit('64-bit parameter in 0x%X: not supported yet' % addr)
        n = 'p%d' % i; names.append(n); decl.append(re.sub(r'\s*\b\w+\s*$', '', a) + ' ' + n if re.search(r'\w\s+\**\w+$', a) else a + ' ' + n)
    body = ['%s %s(%s)' % (ret, m.group('name'), ', '.join(decl) or 'void'), '{', '    EECtx ctx_, *c = &ctx_;', '    EE_FRAME_ENTER(c);']
    for i, n in enumerate(names[:8]): body.append('    c->r[%d] = (u64)(s64)(s32)(u32)%s;' % (4 + i, n))
    for i, n in enumerate(names[8:]): body.append('    *(u64 *)EA((u32)c->r[29] + %d) = (u64)(s64)(s32)(u32)%s;' % (8 * i, n))
    body.append('    R_%X(c);' % addr)
    body.append('    EE_FRAME_LEAVE(c);')
    if ret != 'void': body.append('    return (%s)(u32)c->r[2];' % ret)
    body.append('}')
    return body

HEADER = r'''/* RECOMPILED STOPGAP. Generated by scripts/recomp.py from orig/SLPS_256.60: do not edit, do not commit.
   A machine translation of original library code, kept only until each function has a clean reimplementation or real C
   (docs/PORT.md 'Recompiled stopgaps': the list and the plan for each). The port logs the count at startup.
   Functions: %s */
typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef int s32;
typedef unsigned short u16; typedef short s16; typedef unsigned char u8; typedef signed char s8;
typedef struct { u64 r[32], rh[32], lo, hi, lo1, hi1; } EECtx;
#ifdef __MWERKS__
/* CodeWarrior (scripts/mipsdiff): EE addresses are pointers; the EE frames live in a local array (inside the stack window) */
#define EA(a) ((void *)(u32)(a))
#define EE_FRAME_ENTER(c) char stk_[0x2000]; { int i_; for (i_ = 0; i_ < 32; i_++) (c)->r[i_] = (c)->rh[i_] = 0; } (c)->r[29] = ((u32)stk_ + 0x1F00) & ~15u
#define EE_FRAME_LEAVE(c)
static void port_recomp_break(u32 pc) { (void)pc; *(volatile int *)0 = 0; }
#else
#include "recomp_rt.h"
#endif
static void ee_div(u64 *lo, u64 *hi, u64 a_, u64 b_, int sgn)
{
    if (sgn) {
        s32 a = (s32)a_, b = (s32)b_;
        if (b == 0) { *lo = (u64)(s64)(a < 0 ? 1 : -1); *hi = (u64)(s64)a; return; }
        if (a == (s32)0x80000000 && b == -1) { *lo = (u64)(s64)a; *hi = 0; return; }
        *lo = (u64)(s64)(a / b); *hi = (u64)(s64)(a %% b);
    } else {
        u32 a = (u32)a_, b = (u32)b_;
        if (b == 0) { *lo = (u64)(s64)-1; *hi = (u64)(s64)(s32)a; return; }
        *lo = (u64)(s64)(s32)(a / b); *hi = (u64)(s64)(s32)(a %% b);
    }
}
'''

def main():
    a = sys.argv[1:]
    out = os.path.join(R, 'build/port/gen/recomp.c'); lst = os.path.join(R, 'config/port_recomp.tsv')
    if '--out' in a: out = a[a.index('--out') + 1]
    if '--list' in a: lst = a[a.index('--list') + 1]
    e, w, labels = load()
    host = host_defined(); games = game_ranges()
    def in_game(t): return any(lo <= t < hi for lo, hi in games)
    want = {}
    for l in open(lst):
        if l.startswith('#') or not l.strip(): continue
        p = l.rstrip('\n').split('\t')
        want[int(p[0], 16)] = p[1] if len(p) > 1 else '-'
    ctx = {'w': w}
    todo = list(want); fns = {}; ext = set()
    while todo:
        addr = todo.pop()
        if addr in fns: continue
        i = bisect.bisect_left(labels, addr)
        if i >= len(labels) or labels[i] != addr: raise SystemExit('0x%X is not a function start' % addr)
        f = Fn(addr, labels[i + 1], w, ctx)
        try: f.body = f.emit()
        except Unsupported as x: print('recomp: 0x%X: not translated: %s' % (addr, x), file=sys.stderr); sys.exit(2)
        fns[addr] = f
        for t in f.calls:
            if t in fns or t in want: continue
            if t in host or in_game(t): ext.add(t)
            else: todo.append(t)
    lines = [HEADER % ', '.join('0x%X' % x for x in sorted(fns))]
    for addr in sorted(fns): lines.append('static void R_%X(EECtx *c);' % addr)
    for t in sorted(ext):
        lines.append('extern u32 FUN_%08x();' % t)
        lines.append('static void CALL_%X(EECtx *c) { c->r[2] = (u64)(s64)(s32)FUN_%08x((u32)c->r[4], (u32)c->r[5], (u32)c->r[6], (u32)c->r[7], '
                     '(u32)c->r[8], (u32)c->r[9], (u32)c->r[10], (u32)c->r[11]); }' % (t, t))
    for addr in sorted(fns): lines.append('#define CALL_%X R_%X' % (addr, addr))
    for addr in sorted(fns):
        lines.append('/* RECOMPILED STOPGAP 0x%X */' % addr)
        lines.append('static void R_%X(EECtx *c)\n{' % addr)
        lines += fns[addr].body
        lines.append('}')
    for addr in sorted(want):
        if want[addr] != '-': lines += wrapper(addr, want[addr])
    # the native build gets the list of stopgaps (ps2rt logs it at startup); CodeWarrior (mipsdiff) does not need it
    lines.append('#ifndef __MWERKS__')
    lines.append('const unsigned int port_recomp_stopgaps[] = { %s };' % ', '.join('0x%X' % x for x in sorted(fns)))
    lines.append('const unsigned int port_nrecomp_stopgaps = %d;' % len(fns))
    lines.append('#endif')
    os.makedirs(os.path.dirname(out), exist_ok=True)
    open(out, 'w').write('\n'.join(lines) + '\n')
    print('recomp: %d functions (%d listed, %d callees), %d external callees -> %s' % (len(fns), len(want), len(fns) - len(want), len(ext), os.path.relpath(out, R)))

if __name__ == '__main__':
    main()
