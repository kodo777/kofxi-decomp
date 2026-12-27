"""fnstat: function-level statcheck prototype (docs/PORT-STATCHECK.md). Runs one matched function natively (gcc -m32, freestanding,
EE RAM mapped at the PS2 addresses) on a PCSX2 RAM image taken at the function's entry, and compares the RAM it leaves with what
PCSX2 leaves after the same call.

  build NAME [--cave 0xADDR] [--stub F,...] [--nonmatching F,...|all]
                                              host: compile the harness (build/fnstat/NAME/harness) and assemble the EE hook;
                                              --nonmatching compiles those callees from their nonmatching/ attempt (reported)
  install NAME [--slot N]                     PINE side: write the hook (cave first, the function's entry last)
  capture NAME [--a0 0xADDR] [--moving] [--nonzero OFF,...] [--when EXPR] [--max-calls N] [--timeout S] [--no-noise]
                                              PINE side: arm the hook, wait for a call (only one whose a0 is ADDR; with --moving
                                              one whose Actor has a non-zero velX/velY/stepX/stepY; with --nonzero one where a word
                                              at a0+OFF is non-zero (up to 4, both tested in the EE hook, so other calls are not
                                              parked); with --when one where EXPR is true, e.g. "s32(a0+0x18) != 0": names a0..t3
                                              sp ra f12..f15, readers u8 s8 u16 s16 u32 s32 f32; tested here, so each rejected call
                                              parks the EE for a few PINE round trips), read RAM before and after it (and a second
                                              read of each, for the noise mask), release the EE. --timeout S (default 60) bounds the
                                              whole search, rejected calls included
  capture NAME --survey N [--timeout S]       PINE side: look at N calls and list the a0 values seen (Actor targets: position,
                                              velocity, how often moving), to pick --a0
  uninstall NAME [--slot N]                   PINE side: restore the function's entry
  pnach NAME                                  the hook as a PCSX2 patch file instead of install (build/fnstat/NAME/fnstat.pnach)
  compare DIR                                 host: run the harness in rz (the verdict), rn and mx modes (rt/rt.c), diff with PCSX2's after-image over the
                                              function's data (pointer arguments' objects, referenced data symbols, native writes);
                                              exit 0 MATCH, 1 DIFFERENT, 4 NOTHING TESTED
  selftest                                    host: the whole flow against a fake PINE server (no PCSX2)

The PINE-side commands need only the standard library: with the flatpak PCSX2 the socket is inside the sandbox, so run them there
(`flatpak enter <instance> python3 -I scripts/fnstat/fnstat.py capture ...`; docs/PORT-STATCHECK.md). Only matched functions
(src/) are compiled; a callee without matched C becomes a stub that ends the run with its name (exit 3)."""
import json, os, random, re, struct, subprocess, sys, time

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
RT = os.path.join(ROOT, 'scripts', 'fnstat', 'rt')
OUT = os.path.join(ROOT, 'build', 'fnstat')
ELF = os.path.join(ROOT, 'orig', 'SLPS_256.60')
RAM_LO, RAM_HI, SPR_LO, SPR_SZ = 0x00100000, 0x02000000, 0x70000000, 0x4000
IMG = RAM_HI - RAM_LO + SPR_SZ
# game functions that call the libgcc soft-double helpers (0x1215E8-0x123140; FLOAT-AUDIT.md): IEEE round-to-nearest on the PS2
SOFTDOUBLE = set('''FUN_0019c130 FUN_0019f060 FUN_00205960 FUN_0020aa20 FUN_0020ebb0 FUN_00302f50 FUN_003034b0 FUN_00304290 FUN_003046e0
FUN_003112f0 FUN_00313590 FUN_00353890 actor_flushDrawQueue actor_scaleDamage challenge_updateDummy gfx_drawPrimCircle gfx_drawPrimQueue
gfx_queueScaledSprite math_sinAngle16 practice_applyDummyAction rand_unitFloat scene_GalleryPlayDemo stage_selectForFight
sys_getFrameElapsedMs sys_getTimeMicros'''.split())
MODES = ('mx', 'rz', 'rn')   # rz (the port rule) decides the verdict; rn shows a PC's default, mx the old rule (soft double to nearest)
VERDICT = 'rz'               # toward zero everywhere: the EE FPU, and the game's fp-bit soft double (pack_f/pack_d truncate; FLOAT-AUDIT.md)
DATA_LO = 0x00305700         # first byte after the ELF's code: an untyped argument holding an address at or above it is data
WINDOW = 0x60C               # bytes compared behind such an argument (an Actor's size; most untyped pointers are Actors)
CAVE = 0x000FE000            # mailbox; hook code at CAVE + 0x100. Checked to be zero (or our own hook) before install.
MAGIC = 0x54534E46           # 'FNST'
M_ARM, M_STATE, M_V0, M_HITS, M_F0, M_A0, M_ARGS = 4, 8, 12, 16, 20, 24, 32
M_FILT, NFILT = 0x60, 4      # hook-side filter: offsets (> 0, word aligned; 0 ends the list); a call is taken only if a word at a0+off is non-zero
WAIT_DONE = 10.0             # seconds a released call gets to reach its end (state 3)
NARGS = 14                   # a0 a1 a2 a3 t0 t1 t2 t3 sp ra f12 f13 f14 f15
CFLAGS = ['-std=gnu99', '-m32', '-ffreestanding', '-fno-pie', '-fno-pic', '-O2', '-msse2', '-mfpmath=sse', '-malign-double',
          '-fno-strict-aliasing', '-fwrapv', '-frounding-math', '-ffp-contract=off', '-fno-builtin', '-w']

def die(m, code=1):
    print('fnstat: ' + m, file=sys.stderr); sys.exit(code)

def usage():
    print(__doc__); sys.exit(2)

# ---------------------------------------------------------------- host side: symbols, sources, build
def symbols():
    """name -> (addr, is_func) from config/symbol_addrs.txt"""
    out = {}
    for line in open(os.path.join(ROOT, 'config', 'symbol_addrs.txt')):
        m = re.match(r'\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+);(.*)', line)
        if m: out[m.group(1)] = (int(m.group(2), 16), 'type:func' in m.group(3))
    return out

def port_types(t):
    """include/port.h PORT_TYPE(t) return types read as t, PORT_REGW(t) parameters as int (what the native build compiles)"""
    return re.sub(r'\bPORT_REGW\([\w ]*\)', 'int', re.sub(r'\bPORT_TYPE\((\w[\w \*]*)\)', r'\1', t))

def defining_unit(name, where='src'):
    """the <where>/*.c (src: matched code; nonmatching: a saved attempt) that defines function `name`, as 'dir/file.c', or None"""
    pat = re.compile(r'^[A-Za-z_][\w \t\*]*\b%s\s*\(([^;{]*)\)\s*(?:\{.*)?$' % re.escape(name), re.M)
    for f in sorted(os.listdir(os.path.join(ROOT, where))):
        if f.endswith('.c'):
            t = open(os.path.join(ROOT, where, f), errors='replace').read()
            if name in t and pat.search(port_types(t)): return where + '/' + f
    return None

PASSTHROUGH = os.path.join(ROOT, 'scripts', 'fnstat', 'passthrough.tsv')
def passthrough_patches():
    """scripts/fnstat/passthrough.tsv: unit, old text, new text, note. Matched C that leans on MIPS register pass-through (a function
    declared with fewer parameters than the argument registers its code reads, or a void call whose v0 the caller uses) gets the
    value through a real parameter or return in the harness's copy of the unit only; src/ is untouched"""
    out = {}
    if os.path.exists(PASSTHROUGH):
        for line in open(PASSTHROUGH):
            if not line.strip() or line.startswith('#'): continue
            c = line.rstrip('\n').split('\t')
            out.setdefault(c[0], []).append((c[1].replace('\\n', '\n'), c[2].replace('\\n', '\n')))
    return out

def patched(unit, t):
    for old, new in passthrough_patches().get(unit, []):
        if t.count(old) != 1: die('passthrough.tsv: %r occurs %d times in %s (expected once): update the row' % (old, t.count(old), unit))
        t = t.replace(old, new)
    return t

def signature(unit, name):
    t = port_types(patched(unit, open(os.path.join(ROOT, unit), errors='replace').read()))
    m = re.search(r'^([A-Za-z_][\w \t\*]*?)\s*\b%s\s*\(([^;{]*)\)\s*(?:\{.*)?$' % re.escape(name), t, re.M)
    ret = m.group(1).strip(); params = [p.strip() for p in m.group(2).split(',') if p.strip() and p.strip() != 'void']
    return ret, params

# ---------------------------------------------------------------- register pass-through census (MIPS code vs the C prototypes)
ARGREGS = list(range(4, 12))     # a0..a3 t0..t3: the integer argument registers, in order
# FPRs are numbered 32 + n (f0 = 32: float results; f12..f19 = 44..51: float arguments, counted apart from the integer ones
# as the EE ABI does), the FPU accumulator (madd/adda) 64
F0, FARGREGS, ACC = 32, list(range(44, 52)), 64
def regname(x):
    return 'v0' if x == 2 else ['a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3'][x - 4] if 4 <= x < 12 else 'f%d' % (x - 32) if 32 <= x < 64 else 'r%d' % x
def fpr_rw(w):
    """(FPRs read, FPRs written) of one COP1 instruction or FPU load/store (numbered 32 + n)"""
    op, rs, ft, fs, fd, fn = w >> 26, (w >> 21) & 31, 32 + ((w >> 16) & 31), 32 + ((w >> 11) & 31), 32 + ((w >> 6) & 31), w & 0x3F
    if op == 0x31: return set(), {ft}                                  # lwc1
    if op == 0x39: return {ft}, set()                                  # swc1
    if op != 0x11: return set(), set()
    if rs == 0: return {fs}, set()                                     # mfc1
    if rs == 4: return set(), {fs}                                     # mtc1
    if rs == 16:                                                       # .s
        if fn in (0, 1, 2, 3, 0x16, 0x28, 0x29): return {fs, ft}, {fd}
        if fn == 4: return {ft}, {fd}
        if fn in (5, 6, 7, 0x24): return {fs}, {fd}
        if fn in (0x18, 0x19, 0x1A): return {fs, ft}, {ACC}
        if fn in (0x1C, 0x1D): return {fs, ft, ACC}, {fd}
        if fn in (0x1E, 0x1F): return {fs, ft, ACC}, {ACC}
        if fn >= 0x30: return {fs, ft}, set()
    if rs == 20 and fn == 0x20: return {fs}, {fd}                      # cvt.s.w
    return set(), set()
def gpr_rw(w):
    """general registers plus FPRs (fpr_rw), see reg_rw"""
    r, wr, kind = _gpr_rw(w); fr, fw = fpr_rw(w)
    return r | fr, wr | fw, kind
def _gpr_rw(w):
    """(registers read, registers written, kind) of one EE instruction, for the pass-through census; kind: None, 'jal', 'j',
    'jr', 'jalr', 'branch' or 'unknown'"""
    op, rs, rt, rd, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 0x3F
    if w == 0: return set(), set(), None
    if op == 0:
        if fn in (0, 2, 3, 0x38, 0x3A, 0x3B, 0x3C, 0x3E, 0x3F): return {rt}, {rd}, None
        if fn in (4, 6, 7, 0x14, 0x16, 0x17): return {rs, rt}, {rd}, None
        if fn == 8: return {rs}, set(), 'jr'
        if fn == 9: return {rs}, {rd}, 'jalr'
        if fn in (0xA, 0xB): return {rs, rt, rd}, {rd}, None
        if fn in (0xC, 0xD, 0xF): return set(), set(), None
        if fn in (0x10, 0x12): return set(), {rd}, None
        if fn in (0x11, 0x13): return {rs}, set(), None
        if fn in (0x18, 0x19, 0x1A, 0x1B): return {rs, rt}, {rd}, None
        if 0x20 <= fn <= 0x2F: return {rs, rt}, {rd}, None
        return set(), set(), 'unknown'
    if op == 1: return {rs}, ({31} if rt in (0x10, 0x11, 0x12, 0x13) else set()), 'branch'
    if op == 2: return set(), set(), 'j'
    if op == 3: return set(), {31}, 'jal'
    if op in (4, 5, 0x14, 0x15): return {rs, rt}, set(), 'branch'
    if op in (6, 7, 0x16, 0x17): return {rs}, set(), 'branch'
    if op == 0xF: return set(), {rt}, None
    if 8 <= op <= 0xE or op in (0x18, 0x19): return {rs}, {rt}, None
    if op == 0x11 and rs == 8: return set(), set(), 'branch'               # bc1f/bc1t (and the likely forms)
    if op in (0x11, 0x12):
        if rs in (0, 1, 2): return set(), {rt}, None
        if rs in (4, 5, 6): return {rt}, set(), None
        return set(), set(), None
    if op == 0x1C: return {rs, rt}, {rd}, None
    if op in (0x1A, 0x1B, 0x22, 0x26): return {rs, rt}, {rt}, None
    if op in (0x1E, 0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x37): return {rs}, {rt}, None
    if op in (0x1F, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x3F): return {rs, rt}, set(), None
    if op in (0x31, 0x33, 0x35, 0x36, 0x39, 0x3D, 0x3E): return {rs}, set(), None
    return set(), set(), 'unknown'

class RegFlow:
    """linear scans of the original code (no control flow: a first approximation) for the pass-through census"""
    def __init__(self, syms, nparams=None):
        self.addrs = sorted(a for a, f in syms.values() if f); self.name = {a: n for n, (a, f) in syms.items() if f}
        self.elf = open(ELF, 'rb').read(); self.memo = {}
        self.nparams = nparams or {}     # name -> (integer, float) parameters its C declares: a callee passes on only those registers
    def variadic(self, a):
        """a prologue that stores a3..t3 to the stack (a va_list spill): what it reads tells nothing about its callers"""
        spilled = set()
        for pc, w in self.words(a)[:24]:
            if w >> 26 in (0x2B, 0x3F, 0x1F) and (w >> 21) & 31 == 29: spilled.add((w >> 16) & 31)
        return {7, 8, 9, 10, 11} <= spilled
    def passed_on(self, t, depth):
        """argument registers a call to t needs from its caller"""
        n = self.name.get(t)
        if n in self.nparams:
            ni, nf = self.nparams[n]
            return {x for x in self.entry_args(t, depth) if x < 4 + ni or 44 <= x < 44 + nf}
        if self.variadic(t): return set()
        # no C anywhere (library code, mostly GCC-built): its t0..t3 reads are va_list forwarding far more often than real
        # parameters, so only a0..a3 count (a real 5th+ argument to such a callee goes unreported)
        return {x for x in self.entry_args(t, depth) if x < 8 or 44 <= x < 48} if self.nparams else self.entry_args(t, depth)
    def words(self, a):
        i = __import__('bisect').bisect_right(self.addrs, a)
        end = self.addrs[i] if i < len(self.addrs) else a + 4
        n = min((end - a) // 4, 4096, (len(self.elf) - (a - 0xFFF00)) // 4) if a >= 0x100000 else 0   # (outside the file: nothing)
        return [(a + 4 * k, struct.unpack_from('<I', self.elf, a + 4 * k - 0xFFF00)[0]) for k in range(max(n, 0))]
    def entry_args(self, a, depth=0):
        """argument registers the function at a reads before writing them (a callee reached first counts, recursively)"""
        if a in self.memo: return self.memo[a]
        self.memo[a] = set()
        if depth > 6: return set()
        used, done, ws, k = set(), set(), self.words(a), 0
        def see(rr, ww):
            used.update(x for x in rr if (x in ARGREGS or x in FARGREGS) and x not in done); done.update(ww)
        while k < len(ws):
            pc, w = ws[k]; r, wr, kind = gpr_rw(w)
            if kind == 'unknown': break
            if kind is None: see(r, wr); k += 1; continue
            slot = gpr_rw(ws[k + 1][1]) if k + 1 < len(ws) else (set(), set(), None)
            if slot[2] == 'unknown': break
            if kind == 'branch': see(r, wr); see(slot[0], slot[1])           # the condition is read before the delay slot runs
            else: see(slot[0], slot[1]); see(r, wr)                          # a jump's delay slot runs before its target
            if kind in ('jal', 'j'):
                t = ((pc + 4) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
                if not (a <= t < a + 4 * len(ws)):
                    see(self.passed_on(t, depth + 1), set())
                    if kind == 'j': break
                    done.update(ARGREGS); done.update(FARGREGS)
            if kind in ('jr', 'jalr'): break
            if w >> 26 == 4 and (w >> 16) & 0x3FF == 0:                    # b (beq zero,zero): go on at its target
                t = pc + 4 + (((w & 0xFFFF) ^ 0x8000) - 0x8000) * 4
                if not (pc < t < a + 4 * len(ws)): break                     # (backward: a loop; the rest is reached from elsewhere)
                k = (t - a) // 4; continue
            k += 2
        self.memo[a] = used
        return used
    CLOBBERED = set(range(1, 16)) | {24, 25, 31} | set(range(32, 52)) | {ACC}   # caller-saved: at v0..t7 t8 t9 ra, f0..f19
    def live_args(self, a, ret_use=None, keep=()):
        """argument registers (a0..t3, f12..f19) live on entry to the function at a: backward liveness over its control flow
        graph (branch delay slots, likely branches, calls using the registers passed_on gives and clobbering the caller-saved
        ones, jr ending a path). Path-sensitive where entry_args is linear, but feasibility is not judged: a register read
        only on an impossible path still counts. ret_use (2 = v0, 32 = f0): each jr ra also reads that register (after its
        delay slot), and it is returned too when live on entry: a path that returns without setting the result, so the
        caller's value passes through (passthrough_census.py kind ret-passthrough). keep: other registers to report when live
        on entry (the census asks for v0/f0 without ret_use: read before set by the body itself)."""
        ws = self.words(a); n = len(ws)
        if not n: return set()
        at = {pc: i for i, (pc, _) in enumerate(ws)}
        U, D, S = [], [], [[] for _ in range(n)]
        for i, (pc, w) in enumerate(ws):
            r, wr, kind = gpr_rw(w); U.append(set(r)); D.append(set(wr))
            S[i] = [i + 1] if i + 1 < n else []
        for i, (pc, w) in enumerate(ws):
            kind = gpr_rw(w)[2]
            if i + 1 >= n or kind not in ('jal', 'jalr', 'jr', 'branch', 'j'): continue
            op = w >> 26
            if kind == 'jal':                         # the call happens after the delay slot: fold its effect into the slot
                t = ((pc + 4) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
                cu = self.passed_on(t, 0) if t in self.name else set()
                U[i + 1] |= cu - D[i + 1]; D[i + 1] |= self.CLOBBERED; D[i] = set()
                continue
            if kind == 'jalr':
                D[i + 1] |= self.CLOBBERED; continue
            if kind == 'jr':
                if ret_use is not None and w == 0x03E00008: U[i + 1] |= {ret_use} - D[i + 1]
                S[i + 1] = []; continue
            if kind == 'j': tgt = ((pc + 4) & 0xF0000000) | ((w & 0x03FFFFFF) << 2); uncond = True
            else:
                off = w & 0xFFFF; off -= 0x10000 if off & 0x8000 else 0
                tgt = pc + 4 + (off << 2); uncond = op == 4 and (w >> 16) & 0x3FF == 0
            likely = op in (0x14, 0x15, 0x16, 0x17) or op == 1 and (w >> 16) & 0x1F in (2, 3, 0x12, 0x13) or op == 0x11 and (w >> 17) & 1
            t = [at[tgt]] if tgt in at else []        # (a target outside the function ends the path)
            fall = [] if uncond or i + 2 >= n else [i + 2]
            S[i + 1] = t if likely else t + fall      # the slot leads to the target (and the fall-through)
            if likely: S[i] = [i + 1] + fall          # a likely branch not taken skips its slot
        L = [set() for _ in range(n)]
        changed = True
        while changed:
            changed = False
            for i in range(n - 1, -1, -1):
                out = set().union(*(L[j] for j in S[i])) if S[i] else set()
                v = U[i] | (out - D[i])
                if v != L[i]: L[i] = v; changed = True
        return {x for x in L[0] if x in ARGREGS or x in FARGREGS or x == ret_use or x in keep}

    def result_uses(self, a, kinds, own):
        """[(callee, reg)]: a call whose result register this function uses although the callee's C does not return it there:
        v0 (reg 2) after a callee whose C returns void or float, f0 (32) after one returning void or a non-float. kinds:
        {name: 'void' | 'int' | 'float'} (double counts as int: soft double, in v0); own: this function's kind (its jr ra
        returns v0 or f0). Read before written on the fall-through path; delay slots run first; a b/j ends the path."""
        out, ws = [], self.words(a)
        for k, (pc, w) in enumerate(ws):
            if gpr_rw(w)[2] != 'jal': continue
            callee = self.name.get(((pc + 4) & 0xF0000000) | ((w & 0x03FFFFFF) << 2))
            if callee not in kinds: continue
            for reg, ok in ((2, 'int'), (F0, 'float')):
                if kinds[callee] == ok: continue
                i = k + 2
                while i < len(ws):
                    r2, wr2, kind2 = gpr_rw(ws[i][1])
                    if reg in r2: out.append((callee, reg)); break
                    if kind2 == 'unknown' or reg in wr2 and kind2 is None: break
                    if kind2 is None: i += 1; continue
                    rd, wd, _ = gpr_rw(ws[i + 1][1]) if i + 1 < len(ws) else (set(), set(), None)
                    if reg in rd: out.append((callee, reg)); break
                    likely = ws[i][1] >> 26 in (0x14, 0x15, 0x16, 0x17) or ws[i][1] >> 26 == 1 and (ws[i][1] >> 16) & 0x1F in (2, 3, 0x12, 0x13)
                    if kind2 == 'jr':
                        if own == ok and reg not in wd: out.append((callee, reg))
                        break
                    uncond = kind2 == 'j' or ws[i][1] >> 26 == 4 and (ws[i][1] >> 16) & 0x3FF == 0
                    if kind2 in ('jal', 'jalr') or uncond or reg in wd and not likely: break
                    i += 2
        return sorted(set(out))
    def void_results(self, a, void_names, returns_value):
        """callees in void_names whose v0 this function uses after the call (result_uses, v0 only)"""
        return sorted({c for c, r in self.result_uses(a, {n: 'void' for n in void_names}, 'int' if returns_value else 'void') if r == 2})

def passthrough_census(syms, funcs):
    """funcs: {name: (ret, params)} as the harness compiles them (patches applied): the pass-through findings, as text lines"""
    rf, found = RegFlow(syms, {n: (sum(1 for p in params if not is_float(ptype(p))), sum(1 for p in params if is_float(ptype(p))))
                               for n, (_, params) in funcs.items()}), []
    voids = {n for n, (ret, _) in funcs.items() if ret == 'void'}
    for n, (ret, params) in sorted(funcs.items()):
        if n not in syms: continue
        nint, nflt = rf.nparams[n]
        extra = sorted(x for x in rf.entry_args(syms[n][0]) if 4 + nint <= x < 12 or x >= 44 + nflt)
        if extra: found.append('%s reads %s on entry but its C declares %d integer and %d float parameters' % (
            n, ','.join(regname(x) for x in extra), nint, nflt))
        for c in rf.void_results(syms[n][0], voids, ret != 'void'):
            found.append('%s uses the result of %s, which its C declares void' % (n, c))
    return found

def ptype(p):
    """parameter declaration -> its type (drop the trailing name)"""
    m = re.match(r'(.*?[\s\*])(\w+)$', p)
    return (m.group(1) if m else p).strip()

def is_float(t): return re.fullmatch(r'(const\s+)?float', t.strip()) is not None

def overlay(dirpath, units, extra=None):
    """copies of the src/*.h and the units (dir/file.c) with the gcc-unfriendly bits rewritten (quoted includes find the copies);
    extra: {unit: text appended to its copy} (the call wrapper goes into the target's unit, where its local types are visible)"""
    os.makedirs(dirpath, exist_ok=True)
    for f in ['src/' + x for x in os.listdir(os.path.join(ROOT, 'src')) if x.endswith('.h')] + list(units):
        t = open(os.path.join(ROOT, f), errors='replace').read()
        t = re.sub(r'typedef\s+int\s+(\w+)\s+__attribute__\(\(mode\(TI\)\)\);', r'typedef fnstat_u128 \1;', t)
        if f.endswith('.c'): t = wrap_softdouble(patched(f, t))
        open(os.path.join(dirpath, os.path.basename(f)), 'w').write(t + (extra or {}).get(f, ''))

def wrap_softdouble(t):
    """rename each soft-double function defined here to NAME__fnstat_sd (noinline) and append NAME as a wrapper that rounds to
    nearest around it in mx mode (rt.c fnstat_sd_enter/leave)"""
    for name in sorted(SOFTDOUBLE):
        m = re.search(r'^([A-Za-z_][\w \t\*]*?)\s*\b%s\s*\(([^;{]*)\)\s*(?:\{.*)?$' % re.escape(name), t, re.M)
        if not m: continue
        ret = m.group(1).strip(); params = [x.strip() for x in m.group(2).split(',') if x.strip() and x.strip() != 'void']
        names = [re.match(r'.*?(\w+)$', x).group(1) for x in params]
        t = t[:m.start()] + '__attribute__((noinline)) ' + t[m.start():m.end()].replace(name + '(', name + '__fnstat_sd(', 1).replace(name + ' (', name + '__fnstat_sd(', 1) + t[m.end():]
        call = '%s__fnstat_sd(%s)' % (name, ', '.join(names))
        body = ('%s; fnstat_sd_leave(m_);' % call) if ret == 'void' else ('%s r_ = %s; fnstat_sd_leave(m_); return r_;' % (ret, call))
        t += ('\n/* fnstat: soft-double wrapper (round to nearest inside in mx mode) */\nunsigned int fnstat_sd_enter(void); void fnstat_sd_leave(unsigned int);\n'
              '%s %s(%s) { unsigned int m_ = fnstat_sd_enter(); %s }\n' % (ret, name, ', '.join(params) or 'void', body))
    return t

def gcc(args, **kw):
    r = subprocess.run(['gcc'] + args, capture_output=True, text=True, **kw)
    if r.returncode: die('gcc failed:\n' + ' '.join(args) + '\n' + r.stderr[-3000:])
    return r

def undefined(obj):
    r = subprocess.run(['nm', '-u', obj], capture_output=True, text=True, check=True)
    return {l.split()[-1] for l in r.stdout.splitlines() if l.strip()}

def defined_data(obj):
    r = subprocess.run(['nm', obj], capture_output=True, text=True, check=True)
    return [l.split()[-1] for l in r.stdout.splitlines() if len(l.split()) == 3 and l.split()[1] in 'DdBbCG' and not l.split()[-1].startswith('.')]

def read_elf_words(addr, n):
    d = open(ELF, 'rb').read(); off = addr - 0xFFF00
    return list(struct.unpack_from('<%dI' % n, d, off))

def elf_image():
    """the ELF's PT_LOAD segments as a RAM image (bss zero), for selftest"""
    d = open(ELF, 'rb').read(); img = bytearray(IMG)
    phoff, phn = struct.unpack_from('<I', d, 0x1c)[0], struct.unpack_from('<H', d, 0x2c)[0]
    for i in range(phn):
        t, off, va, pa, fs, ms, fl, al = struct.unpack_from('<8I', d, phoff + 32 * i)
        if t == 1 and fs and RAM_LO <= va < RAM_HI: img[va - RAM_LO:va - RAM_LO + fs] = d[off:off + fs]
    return img

BRANCHY = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x10, 0x11, 0x14, 0x15, 0x16, 0x17}   # REGIMM, J, JAL, Bxx, COP0/1, B*L

def relocatable(w):
    op = w >> 26
    if op in BRANCHY: return False
    if op == 0 and (w & 0x3F) in (0x08, 0x09, 0x0C, 0x0D): return False        # jr jalr syscall break
    return True

def hook_source(name, faddr, w0, w1, cave):
    m = cave
    slots = ''.join((f"""	lw	$24, {M_FILT + 4 * k}($25)
	beq	$24, $0, tramp
	nop
""" if k else '') + f"""	addu	$24, $24, $4
	lw	$24, 0($24)
	bne	$24, $0, take
	nop
""" for k in range(NFILT))
    return f"""	.set noreorder
	.set noat
	.text
# fnstat hook for {name} (0x{faddr:X}); the function's first two words become `j hook; nop`.
hook:
	lui	$25, 0x{m >> 16:x}
	ori	$25, $25, 0x{m & 0xFFFF:x}
	lw	$24, {M_HITS}($25)
	addiu	$24, $24, 1
	sw	$24, {M_HITS}($25)
	lw	$24, {M_ARM}($25)
	beq	$24, $0, tramp
	nop
	lw	$24, {M_A0}($25)
	beq	$24, $0, filt
	nop
	bne	$24, $4, tramp
	nop
# the filter (capture --moving / --nonzero), tested here so that a rejected call never parks the EE: a0 must be a word-aligned
# RAM address, then the first non-zero word at a0+off takes the call
filt:
	lw	$24, {M_FILT}($25)
	beq	$24, $0, take
	nop
	andi	$1, $4, 3
	bne	$1, $0, tramp
	nop
	lui	$1, 0x{RAM_LO >> 16:x}
	sltu	$1, $4, $1
	bne	$1, $0, tramp
	nop
	lui	$1, 0x{(RAM_HI >> 16) - 1:x}
	sltu	$1, $4, $1
	beq	$1, $0, tramp
	nop
{slots}	beq	$0, $0, tramp
	nop
take:
	sw	$0, {M_ARM}($25)
	sw	$4, {M_ARGS + 0}($25)
	sw	$5, {M_ARGS + 4}($25)
	sw	$6, {M_ARGS + 8}($25)
	sw	$7, {M_ARGS + 12}($25)
	sw	$8, {M_ARGS + 16}($25)
	sw	$9, {M_ARGS + 20}($25)
	sw	$10, {M_ARGS + 24}($25)
	sw	$11, {M_ARGS + 28}($25)
	sw	$29, {M_ARGS + 32}($25)
	sw	$31, {M_ARGS + 36}($25)
	swc1	$f12, {M_ARGS + 40}($25)
	swc1	$f13, {M_ARGS + 44}($25)
	swc1	$f14, {M_ARGS + 48}($25)
	swc1	$f15, {M_ARGS + 52}($25)
	addiu	$24, $0, 1
	sw	$24, {M_STATE}($25)
wait1:
	lw	$24, {M_STATE}($25)
	addiu	$24, $24, -1
	beq	$24, $0, wait1
	nop
	jal	tramp
	nop
	lui	$25, 0x{m >> 16:x}
	ori	$25, $25, 0x{m & 0xFFFF:x}
	sw	$2, {M_V0}($25)
	swc1	$f0, {M_F0}($25)
	addiu	$24, $0, 3
	sw	$24, {M_STATE}($25)
wait3:
	lw	$24, {M_STATE}($25)
	addiu	$24, $24, -3
	beq	$24, $0, wait3
	nop
	lw	$31, {M_ARGS + 36}($25)
	jr	$31
	nop
tramp:
	.word	0x{w0:08x}
	j	0x{faddr + 8:x}
	.word	0x{w1:08x}
"""

def assemble(src, at, d):
    s, o, b = os.path.join(d, 'hook.s'), os.path.join(d, 'hook.o'), os.path.join(d, 'hook.elf')
    open(s, 'w').write(src)
    for cmd in (['mips64-linux-gnu-as', '-EL', '-march=r5900', '-mabi=32', '-o', o, s],
                ['mips64-linux-gnu-ld', '-EL', '-m', 'elf32ltsmip', '-Ttext', hex(at), '-e', 'hook', '-o', b, o]):
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode: die(' '.join(cmd) + '\n' + r.stderr)
    r = subprocess.run(['mips64-linux-gnu-objcopy', '-O', 'binary', '-j', '.text', b, os.path.join(d, 'hook.bin')], capture_output=True, text=True)
    if r.returncode: die(r.stderr)
    data = open(os.path.join(d, 'hook.bin'), 'rb').read()
    return list(struct.unpack('<%dI' % (len(data) // 4), data))

def sizes_of(ov, decl, exprs):
    """sizeof each C expression, compiled with the units' headers (None where it does not compile, e.g. an incomplete array)"""
    def run(items):
        src = '#include "symbols.h"\n%s\n' % decl + ''.join('int fnstat_sz%d = sizeof(%s);\n' % (i, e) for i, e in items)
        open(os.path.join(ov, 'sizes.c'), 'w').write(src)
        r = subprocess.run(['gcc'] + CFLAGS + ['-I' + os.path.join(ROOT, 'include'), '-include', os.path.join(RT, 'prelude.h'),
                            '-S', '-o', '-', os.path.join(ov, 'sizes.c')], capture_output=True, text=True)
        if r.returncode: return None
        return {int(k): int(v) for k, v in re.findall(r'fnstat_sz(\d+):\s*\n\s*\.long\s+(\d+)', r.stdout)}
    items = list(enumerate(exprs))
    got = run(items) if items else {}
    if got is None:
        got = {}
        for it in items: got.update(run([it]) or {})
    return [got.get(i) for i in range(len(exprs))]

def cop1_counts():
    """address -> COP1 instruction count of the original code (build/fp.tsv; empty if missing)"""
    p, out = os.path.join(ROOT, 'build', 'fp.tsv'), {}
    if os.path.exists(p):
        rows = [l.rstrip('\n').split('\t') for l in open(p)]
        k = rows[0].index('cop1')
        for r in rows[1:]: out[int(r[0], 16)] = int(r[k])
    return out

def cmd_build(name, cave=CAVE, stubs_forced=(), nonmatching=(), capture_only=False):
    syms = symbols()
    if name not in syms or not syms[name][1]: die('%s is not a function in config/symbol_addrs.txt' % name)
    faddr = syms[name][0]
    if capture_only:                                 # the hook alone: no C, no native side (library functions; mipsdiff.py validate
        d = os.path.join(OUT, name); os.makedirs(d, exist_ok=True)   # replays such captures in ee.py, docs/PORT.md VU0 macro mode)
        w0, w1 = read_elf_words(faddr, 2)
        if not (relocatable(w0) and relocatable(w1)): die('the first two instructions of %s cannot be relocated' % name)
        code = assemble(hook_source(name, faddr, w0, w1, cave), cave + 0x100, d)
        jw = (0x02 << 26) | (((cave + 0x100) >> 2) & 0x03FFFFFF)
        json.dump({'name': name, 'addr': faddr, 'cave': cave, 'code': code, 'entry_orig': [w0, w1], 'entry_hook': [jw, 0], 'hook_filter': NFILT,
                   'params': [], 'capture_only': True}, open(os.path.join(d, 'hook.json'), 'w'), indent=1)
        print('%s (0x%X): capture-only hook (no native side; check captures with scripts/mipsdiff/mipsdiff.py validate)' % (name, faddr))
        print('  hook: %d words at 0x%X, mailbox 0x%X; entry 0x%08X 0x%08X -> 0x%08X 0' % (len(code), cave + 0x100, cave, w0, w1, jw))
        return
    unit = defining_unit(name)
    if not unit: die('%s has no matched C in src/' % name)
    d = os.path.join(OUT, name); ov = os.path.join(d, 'src')
    if os.path.isdir(ov):
        for f in os.listdir(ov): os.unlink(os.path.join(ov, f))
    os.makedirs(d, exist_ok=True)
    # the call wrapper: the target with its declared parameter types; ints/pointers from a0..t3, floats from f12..f15
    ret, params = signature(unit, name)
    ia, fa, args = 0, 0, []
    for p in params:
        t = ptype(p)
        if is_float(t):
            args.append('fnstat_f_(a[%d])' % (10 + fa)); fa += 1
        else:
            args.append('(%s)a[%d]' % (t, ia)); ia += 1
        if ia > 8 or fa > 4: die('too many arguments for the prototype harness')
    decl = '%s %s(%s);' % (ret, name, ', '.join(params) or 'void')
    call = '%s(%s)' % (name, ', '.join(args))
    if ret == 'void': body = '%s; return 0;' % call
    elif is_float(ret): body = 'float r = %s; union { float f; unsigned int u; } x; x.f = r; return x.u;' % call
    else: body = 'return (unsigned int)%s;' % call
    wrapper = ('\n/* fnstat call wrapper (appended to this copy by fnstat.py build) */\n'
               'static float fnstat_f_(unsigned int v) { union { unsigned int u; float f; } x; x.u = v; return x.f; }\n'
               'unsigned int fnstat_call(const unsigned int *a) { %s }\n' % body)
    # the port layer (rt/ps2lib.c): library functions provided in C
    libobj = os.path.join(d, 'ps2lib.o')
    gcc(CFLAGS + ['-c', os.path.join(RT, 'ps2lib.c'), '-o', libobj])
    r = subprocess.run(['nm', '--defined-only', libobj], capture_output=True, text=True, check=True)
    lib = {l.split()[-1] for l in r.stdout.splitlines() if l.split()}
    units, stubs, data, todo, called, nm_used = [], set(), {}, [unit], set(), []   # nm_used: names, once each
    rt_names = {'memcpy', 'memmove', 'memset', 'memcmp', 'fnstat_sd_enter', 'fnstat_sd_leave'}
    funcaddr = {a: n for n, (a, f) in syms.items() if f}
    symorder = sorted(a for a, _ in syms.values())
    eimg, ptr_targets, scanned = None, [], set()
    while todo:
      while todo:
        u = todo.pop()
        if u in units: continue
        units.append(u); overlay(ov, units, {unit: wrapper})
        obj = os.path.join(d, os.path.basename(u)[:-2] + '.o')
        gcc(CFLAGS + ['-I' + os.path.join(ROOT, 'include'), '-include', os.path.join(RT, 'prelude.h'), '-c', os.path.join(ov, os.path.basename(u)), '-o', obj])
        for s in undefined(obj):
            if s in rt_names or s.startswith('__'): continue
            if s in lib: called.add(s); continue
            if s in syms and not syms[s][1]: data[s] = syms[s][0]; continue
            cu = None if s in stubs_forced else defining_unit(s)
            if not cu and (s in nonmatching or 'all' in nonmatching):
                cu = defining_unit(s, 'nonmatching')
                if cu and s not in nm_used: nm_used.append(s)
            if cu: todo.append(cu); called.add(s)
            elif s in syms or re.match(r'(FUN|func)_[0-9a-f]{8}$', s): stubs.add(s)
            else: die('undefined symbol %s is neither in symbol_addrs nor matched C' % s)
      # function-pointer tables among the data the units use: a leading run of function addresses (zeros allowed) in the ELF's
      # copy of the symbol. Their targets are compiled in too, and the harness redirects a call to their PS2 address (rt.c)
      eimg = eimg or elf_image()
      for s in sorted(set(data) - scanned):
        scanned.add(s); a = data[s]
        nxt = next((x for x in symorder if x > a), a + 4)
        if not (RAM_LO <= a < RAM_HI): continue
        for off in range(0, min(nxt - a, 0x400) // 4 * 4, 4):
            w = struct.unpack_from('<I', eimg, a - RAM_LO + off)[0]
            if w == 0: continue
            if not (RAM_LO <= w < DATA_LO and w % 4 == 0): break
            if w not in funcaddr: continue      # code with no symbol (e.g. an empty splat func_): the harness handles it at run time
            f = funcaddr[w]
            if f in called or f in lib or f == name: continue
            cu = None if f in stubs_forced else defining_unit(f)
            if not cu and (f in nonmatching or 'all' in nonmatching):
                cu = defining_unit(f, 'nonmatching')
                if cu and f not in nm_used: nm_used.append(f)
            if cu: todo.append(cu); called.add(f); ptr_targets.append('%s (in %s)' % (f, s))
            else: stubs.add(f)
    objs = [os.path.join(d, os.path.basename(u)[:-2] + '.o') for u in units] + [libobj]
    defined = set()
    for o in objs:
        r = subprocess.run(['nm', '--defined-only', o], capture_output=True, text=True, check=True)
        defined |= {l.split()[-1] for l in r.stdout.splitlines() if l.split()}
    stubs -= defined
    # the pass-through census over the code compiled into the harness (its C as compiled, passthrough.tsv applied)
    funcs = {}
    for f in [name] + sorted(called - lib):
        u = next((x for x in (defining_unit(f), defining_unit(f, 'nonmatching')) if x in units), None)
        if u:
            try: funcs[f] = signature(u, f)
            except AttributeError: pass
    pthru = passthrough_census(syms, funcs)
    for s in list(data):
        if s in defined: del data[s]
    hostdata = [s for o in objs for s in defined_data(o)]
    # the function's data, for compare: objects behind pointer arguments (sizeof the pointee) and the data symbols it references
    ptrs, untyped, ia = [], [], 0
    for p in params:
        t = ptype(p)
        if is_float(t): continue
        if t.endswith('*') and not re.fullmatch(r'(const\s+)?(unsigned\s+|signed\s+)?(void|char)\s*\*', t):
            ptrs.append((ia, t))
        else: untyped.append({'reg': ia, 'type': t})   # char *, void *, int: compared as a window if it holds a data address
        ia += 1
    order = sorted(syms[s][0] for s in syms)
    def gap(a):
        nxt = [x for x in order if x > a][:1]
        return min(nxt[0] - a, 0x100) if nxt else 4
    sz = sizes_of(ov, '', ['*(%s)0' % t for _, t in ptrs] + list(sorted(data)))
    scope_args = [{'reg': r, 'type': t, 'size': z} for (r, t), z in zip(ptrs, sz[:len(ptrs)]) if z]
    untyped += [{'reg': r, 'type': t} for (r, t), z in zip(ptrs, sz[:len(ptrs)]) if not z]
    scope_data = [{'sym': s, 'addr': data[s], 'size': z or gap(data[s]), 'sized': bool(z)} for s, z in zip(sorted(data), sz[len(ptrs):])]
    call = '%s(%s)' % (name, ', '.join(args))
    if ret == 'void': body = '%s; return 0;' % call
    elif is_float(ret): body = 'float r = %s; union { float f; u32 u; } x; x.f = r; return x.u;' % call
    else: body = 'return (u32)%s;' % call
    native = sorted(f for f in (defined | stubs) if f in syms and syms[f][1])   # PS2 address -> native code, for indirect calls
    open(os.path.join(ov, 'stubs.c'), 'w').write(
        'void fnstat_stub_called(const char *);\n' +
        ''.join('int %s() { fnstat_stub_called("%s"); return 0; }\n' % (s, s) for s in sorted(stubs)) +
        ''.join('extern void %s(void);\n' % f for f in native if f not in stubs) +
        'const unsigned int fnstat_ptrmap[] = {\n' + ''.join('  0x%X, (unsigned int)%s,\n' % (syms[f][0], f) for f in native) + '  0, 0 };\n')
    harness = os.path.join(d, 'harness')
    gcc(CFLAGS + ['-nostdlib', '-static', '-no-pie', '-o', harness, os.path.join(RT, 'rt.c'), os.path.join(ov, 'stubs.c')] + objs + ['-lgcc'] +
        ['-Wl,--defsym,%s=0x%X' % (s, a) for s, a in sorted(data.items())] + ['-Wl,-Ttext-segment=0x40000000'])
    cop1 = cop1_counts()
    # the hook
    w0, w1 = read_elf_words(faddr, 2)
    if not (relocatable(w0) and relocatable(w1)): die('the first two instructions of %s cannot be relocated' % name)
    code = assemble(hook_source(name, faddr, w0, w1, cave), cave + 0x100, d)
    jw = (0x02 << 26) | (((cave + 0x100) >> 2) & 0x03FFFFFF)
    meta = {'name': name, 'addr': faddr, 'cave': cave, 'code': code, 'entry_orig': [w0, w1], 'entry_hook': [jw, 0], 'hook_filter': NFILT,
            'ret': ret, 'params': params, 'units': units, 'stubs': sorted(stubs), 'data': len(data), 'hostdata': hostdata,
            'scope_args': scope_args, 'scope_untyped': untyped, 'scope_data': scope_data, 'nonmatching': nm_used, 'provided': sorted(called & lib),
            'float_fns': [f for f in [name] + sorted(called) if f in syms and cop1.get(syms[f][0], 0)],
            'softdouble_fns': [f for f in [name] + sorted(called) if f in SOFTDOUBLE], 'passthrough': pthru,
            'pointer_targets': ptr_targets}
    json.dump(meta, open(os.path.join(d, 'hook.json'), 'w'), indent=1)
    print('%s (0x%X): harness %s' % (name, faddr, os.path.relpath(harness, ROOT)))
    print('  units: %s' % ', '.join(units))
    print('  %d data symbols bound to their PS2 addresses; stubs: %s; port layer: %s%s' % (len(data), ', '.join(sorted(stubs)) or 'none',
          ', '.join(meta['provided']) or 'none', '; NONMATCHING callees: ' + ', '.join(nm_used) if nm_used else ''))
    print('  float (EE FPU) in: %s; soft double in: %s' % (', '.join(meta['float_fns']) or 'none', ', '.join(meta['softdouble_fns']) or 'none'))
    print('  compared data: %s; %d data symbols, %d bytes' % (', '.join('a%d %s (0x%X bytes)' % (x['reg'], x['type'], x['size']) for x in scope_args) or 'no pointer arguments',
                                                          len(scope_data), sum(x['size'] for x in scope_data)))
    if hostdata: print('  WARNING: the units define data in the host image (not at its PS2 address): %s' % ', '.join(hostdata))
    if ptr_targets: print('  compiled in as function-pointer targets: %s' % ', '.join(ptr_targets))
    for x in pthru: print('  PASS-THROUGH: %s (the native build gets garbage there: add a row to scripts/fnstat/passthrough.tsv)' % x)
    print('  hook: %d words at 0x%X, mailbox 0x%X; entry 0x%08X 0x%08X -> 0x%08X 0' % (len(code), cave + 0x100, cave, w0, w1, jw))

# ---------------------------------------------------------------- PINE side (stdlib only)
def pine(args):
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); sys.dont_write_bytecode = True   # no __pycache__ in scripts/
    import pine as P
    slot = int(opt(args, '--slot', '28011'))
    return P.Pine(slot=slot, path=opt(args, '--socket', None))

class session:
    """the PINE connection for one command: the caller's (batch.py passes its own, kept open) or a new one, closed at the end.
    PCSX2 serves one client at a time: a second connection opened while one is open gets no answer until the first closes
    (2026-12-13, checked on the running game), so a process must never hold two."""
    def __init__(self, args, p=None): self.args, self.p, self.own = args, p, p is None
    def __enter__(self):
        if self.own: self.p = pine(self.args)
        return self.p
    def __exit__(self, *e):
        if self.own: self.p.close()

def opt(args, k, dflt):
    return args[args.index(k) + 1] if k in args else dflt

def load_meta(name):
    p = os.path.join(OUT, name, 'hook.json')
    if not os.path.exists(p): die('no %s: run `fnstat.py build %s` on the host first' % (os.path.relpath(p, ROOT), name))
    return json.load(open(p))

def cmd_install(name, args, p=None):
    with session(args, p) as p: return install(name, args, p)

def install(name, args, p):
    m = load_meta(name)
    print('PCSX2: %s (status %d)' % (p.title(), p.status()))
    a, cave, code = m['addr'], m['cave'], m['code']
    entry = [p.read32(a), p.read32(a + 4)]
    if entry == m['entry_hook']: print('already installed'); return
    if entry != m['entry_orig']: die('0x%X holds %08X %08X, not the ELF code %08X %08X: wrong game or patched' % (a, *entry, *m['entry_orig']))
    cur = [p.read32(cave + 4 * i) for i in range(0x40 + len(code))]
    ours = cur[0] == MAGIC                   # an earlier fnstat hook (any function) left the cave: ours to reuse
    if any(cur[:0x40]) and not ours: die('mailbox 0x%X is in use (not zero); pick another with build --cave' % cave)
    if any(cur[0x40:]) and not ours: die('hook area 0x%X is in use (not zero)' % (cave + 0x100))
    if ours and cur[M_STATE // 4] in (1, 3): die('the EE is parked in an fnstat hook: finish or abort that capture first')
    for i in range(1, 0x40): p.write32(cave + 4 * i, 0)
    p.write32(cave, MAGIC)
    for i, w in enumerate(code): p.write32(cave + 0x100 + 4 * i, w)
    write_entry(p, a, m['entry_hook'])
    print('installed: 0x%X -> hook at 0x%X' % (a, cave + 0x100))

def cmd_pnach(name):
    """the hook as a PCSX2 patch file, for when a hook written over PINE does not take (build/fnstat/NAME/fnstat.pnach; copy it into
    the PCSX2 patches folder as <serial>_<crc>.pnach or append it to the game's file, then capture as usual)"""
    m = load_meta(name); cave = m['cave']
    lines = ['[fnstat %s]' % name, '// fnstat hook for %s (0x%X): code at 0x%X, mailbox 0x%X (scripts/fnstat/fnstat.py)' % (name, m['addr'], cave + 0x100, cave),
             'patch=0,EE,%08X,word,%08X' % (cave, MAGIC)]
    lines += ['patch=1,EE,%08X,word,%08X' % (cave + 0x100 + 4 * i, w) for i, w in enumerate(m['code'])]
    lines += ['patch=1,EE,%08X,word,%08X' % (m['addr'] + 4, m['entry_hook'][1]), 'patch=1,EE,%08X,word,%08X' % (m['addr'], m['entry_hook'][0])]
    p = os.path.join(OUT, name, 'fnstat.pnach'); open(p, 'w').write('\n'.join(lines) + '\n')
    print('wrote %s (%d patch lines)' % (os.path.relpath(p, ROOT), len(lines) - 2))

def write_entry(p, a, words):
    """both entry words in one 64-bit store when aligned, so a call never runs half of an old and half of a new entry"""
    if a % 8 == 0: p.write64(a, words[0] | words[1] << 32)
    else: p.write32(a + 4, words[1]); p.write32(a, words[0])

def cmd_uninstall(name, args, p=None):
    with session(args, p) as p: return uninstall(name, args, p)

def uninstall(name, args, p):
    m = load_meta(name); a = m['addr']
    if p.read32(m['cave'] + M_STATE) in (1, 3): die('the EE is parked in the hook: finish or abort the capture first')
    p.write32(m['cave'] + M_ARM, 0); write_entry(p, a, m['entry_orig'])
    print('restored 0x%X' % a)

def read_image(p, tag):
    t0 = time.time()
    def prog(done, total):
        print('\r  %s %3d%%' % (tag, 100 * done // total), end='', flush=True)
    img = p.read(RAM_LO, RAM_HI - RAM_LO, prog if sys.stdout.isatty() else None) + p.read(SPR_LO, SPR_SZ)
    print('\r  %s %.1f s' % (tag, time.time() - t0))
    return img

REGNAMES = ['a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 'sp', 'ra', 'f12', 'f13', 'f14', 'f15']
MOVING_OFFS = (0x18, 0x1C, 0x28, 0x2C)       # Actor velX, velY, stepX, stepY
MOVING = ' or '.join('s32(a0+0x%x)' % o for o in MOVING_OFFS)

STOP = {'asked': False}
def checkpoint():
    """raise KeyboardInterrupt here if Ctrl-C was pressed: never in the middle of a PINE request and its reply"""
    if STOP['asked']: STOP['asked'] = False; raise KeyboardInterrupt

class soft_sigint:
    """while active, the first Ctrl-C only sets a flag that checkpoint() turns into KeyboardInterrupt (a second one interrupts at
    once); a KeyboardInterrupt inside a PINE exchange could lose its reply and leave the next request reading it"""
    def __enter__(self):
        import signal, threading
        self.old = None
        if threading.current_thread() is threading.main_thread() and signal.getsignal(signal.SIGINT) is signal.default_int_handler:
            def h(sig, frm):
                if STOP['asked']: raise KeyboardInterrupt
                STOP['asked'] = True
            self.old = signal.signal(signal.SIGINT, h)
        return self
    def __exit__(self, *e):
        import signal
        if self.old is not None: signal.signal(signal.SIGINT, self.old); STOP['asked'] = False

def take_call(p, cave, deadline):
    """arm the hook and wait until the EE is parked at an entry (state 1): its registers, or None at the deadline"""
    p.write32(cave + M_ARM, 1)
    while p.read32(cave + M_STATE) != 1:
        if time.time() > deadline:
            p.write32(cave + M_ARM, 0)
            if p.read32(cave + M_STATE) != 1: return None      # (a call may have landed just as we disarmed)
            break
        if STOP['asked']: p.write32(cave + M_ARM, 0); checkpoint()
        time.sleep(0.001)
    return [p.read32(cave + M_ARGS + 4 * i) for i in range(NARGS)]

def wait_done(p, cave):
    """after state 2 is written: wait (WAIT_DONE s at most) for the call to reach its end (state 3)"""
    t = time.time() + WAIT_DONE
    while p.read32(cave + M_STATE) != 3:
        if time.time() > t: die('the released call did not reach its end within %d s (mailbox state %d): is the EE still running?' % (WAIT_DONE, p.read32(cave + M_STATE)))
        time.sleep(0.0005)

def let_go(p, cave):
    """run the parked call to its end and release the EE: (v0, f0)"""
    p.write32(cave + M_STATE, 2)
    wait_done(p, cave)
    v = p.read32(cave + M_V0), p.read32(cave + M_F0)
    p.write32(cave + M_STATE, 0)
    return v

def unpark(p, cave):
    """disarm, and run a parked call (state 1) on and release it (state 3), so the EE is left running whatever state the hook is in"""
    p.write32(cave + M_ARM, 0)
    for _ in range(400):
        st = p.read32(cave + M_STATE)
        if st == 1: p.write32(cave + M_STATE, 2)
        elif st == 3: p.write32(cave + M_STATE, 0)
        elif st == 0: return True
        time.sleep(0.005)
    return False

def env_for(p, regs):
    """names for --when: the registers (f12..f15 as floats) and memory readers u8 s8 u16 s16 u32 s32 f32 (EE addresses)"""
    def word(a): return p.read32(a & ~3)
    def u8(a): return (word(a) >> (8 * (a & 3))) & 0xFF
    def u16(a): return (word(a) >> (8 * (a & 2))) & 0xFFFF
    def sx(v, b): return v - (1 << b) if v >> (b - 1) else v
    e = {'u8': u8, 's8': lambda a: sx(u8(a), 8), 'u16': u16, 's16': lambda a: sx(u16(a), 16), 'u32': word,
         's32': lambda a: sx(word(a), 32), 'f32': lambda a: struct.unpack('<f', struct.pack('<I', word(a)))[0]}
    for i, n in enumerate(REGNAMES):
        e[n] = struct.unpack('<f', struct.pack('<I', regs[i]))[0] if n[0] == 'f' else regs[i]
    return e

def is_actor_target(m):
    return any(x['reg'] == 0 and re.fullmatch(r'Actor\s*\*', x['type']) for x in m.get('scope_args', []))

def cmd_survey(m, p, n, deadline):
    cave, seen, k = m['cave'], {}, 0
    actor = is_actor_target(m)
    while k < n and time.time() <= deadline:
        regs = take_call(p, cave, deadline)
        if regs is None: break
        try: checkpoint()
        except KeyboardInterrupt: unpark(p, cave); raise
        e = env_for(p, regs)
        row = seen.setdefault(regs[0], {'calls': 0, 'moving': 0})
        row['calls'] += 1
        if actor:
            row['pos'] = (e['s16'](regs[0]), e['s16'](regs[0] + 2)); row['vel'] = (e['s32'](regs[0] + 0x18), e['s32'](regs[0] + 0x1c))
            row['moving'] += bool(eval(MOVING, {'__builtins__': {}}, e))
        let_go(p, cave); k += 1
        checkpoint()
    print('%d calls, %d distinct a0:' % (k, len(seen)))
    for a0, r in sorted(seen.items(), key=lambda x: -x[1]['calls']):
        extra = '  pos %5d,%5d  vel %08X,%08X  moving in %d' % (*r['pos'], r['vel'][0] & 0xFFFFFFFF, r['vel'][1] & 0xFFFFFFFF, r['moving']) if actor else ''
        print('  a0=%08X  %4d calls%s' % (a0, r['calls'], extra))

def filter_offsets(m, args):
    """the hook-side filter for this capture: --moving (Actor velX/velY/stepX/stepY) and --nonzero OFF,... ([] = none)"""
    if '--moving' in args and not is_actor_target(m): die('--moving needs a function whose first argument is an Actor *; use --nonzero or --when')
    offs = list(MOVING_OFFS) if '--moving' in args else []
    offs += [int(x, 0) for x in opt(args, '--nonzero', '').split(',') if x]
    if not offs: return []
    ints = [ptype(x) for x in m.get('params', []) if not is_float(ptype(x))]
    if not (ints and ints[0].endswith('*')): die('--moving/--nonzero need a function whose first argument is a pointer; use --when')
    offs = list(dict.fromkeys(offs))
    if len(offs) > NFILT or any(o <= 0 or o % 4 or o >= 0x10000 for o in offs):
        die('--nonzero: at most %d offsets (with --moving\'s 4 counted), each > 0, < 0x10000 and word aligned' % NFILT)
    return offs

def cmd_capture(name, args, p=None):
    with soft_sigint(), session(args, p) as p: return capture(name, args, p)

def capture(name, args, p):
    m = load_meta(name); cave = m['cave']
    if p.read32(m['addr']) != m['entry_hook'][0]: die('hook not installed (fnstat.py install %s)' % name)
    if p.read32(cave + M_STATE) != 0: die('mailbox state is %d, not idle' % p.read32(cave + M_STATE))
    p.write32(cave + M_A0, int(opt(args, '--a0', '0'), 0))
    offs = [] if '--survey' in args else filter_offsets(m, args)
    if offs and not m.get('hook_filter'):
        print('note: this hook predates the hook-side filter (rebuild: fnstat.py build %s); filtering here instead, each rejected call parks the EE' % name)
    hookside = offs if m.get('hook_filter') else []
    for k in range(NFILT): p.write32(cave + M_FILT + 4 * k, hookside[k] if k < len(hookside) else 0)
    t0 = time.time(); deadline = t0 + float(opt(args, '--timeout', '60'))
    hits0 = p.read32(cave + M_HITS)
    def seen(): return 'hook entered %d times' % ((p.read32(cave + M_HITS) - hits0) & 0xFFFFFFFF)
    tried = 0
    try:
        if '--survey' in args: return cmd_survey(m, p, int(opt(args, '--survey', '200')), deadline)
        when = opt(args, '--when', None)
        if offs:            # (checked here as well: the reads are cheap once a call is parked, and an old hook does not filter)
            w = ' or '.join('u32(a0+0x%x)' % o for o in offs)
            when = '(%s) and (%s)' % (w, when) if when else w
        cond = compile(when, '--when', 'eval') if when else None
        tried, maxcalls, last = 0, int(opt(args, '--max-calls', '20000')), t0
        while True:
            # (the deadline is checked here too: take_call only checks it while it waits, and a function called every frame
            # always has a call waiting, so a search whose calls were all rejected never timed out; 2026-12-13)
            regs = take_call(p, cave, deadline) if time.time() <= deadline else None
            if regs is None:
                die('no matching call within %s s (%d calls looked at, %s%s%s)' % (opt(args, '--timeout', '60'), tried, seen(),
                    '; filter in the hook: a0+' + ',a0+'.join('0x%x' % o for o in hookside) + ' non-zero' if hookside else '',
                    '; --when ' + when if when else ''))
            tried += 1
            checkpoint()
            if cond is None or eval(cond, {'__builtins__': {}}, env_for(p, regs)): break
            let_go(p, cave)
            if tried >= maxcalls: die('%d calls, none matching --when %s' % (tried, when))
            if time.time() - last >= 5:
                last = time.time(); print('  looking: %d calls looked at, %s, %d s left' % (tried, seen(), deadline - last), flush=True)
            time.sleep(random.random() / 60)   # re-arm at a random point of the frame: the call order inside a frame is fixed, so
                                               # re-arming at once would see the same (first) call of every frame
    except KeyboardInterrupt:
        print('interrupted: %d calls looked at, %s' % (tried, seen())); unpark(p, cave); raise
    except BaseException:
        unpark(p, cave); raise
    if when: print('call %d matched %s%s' % (tried, '--when ' + when, ' (filter in the hook)' if hookside else ''))
    d = os.path.join(OUT, name, time.strftime('%Y%m%d-%H%M%S')); os.makedirs(d)
    print('call caught: a0=%08X a1=%08X a2=%08X a3=%08X sp=%08X ra=%08X -> %s' % (*regs[:4], regs[8], regs[9], os.path.relpath(d, ROOT)))
    noise = '--no-noise' not in args
    try:
        before = read_image(p, 'before')
        before2 = read_image(p, 'before (2nd read)') if noise else before
        p.write32(cave + M_STATE, 2)
        wait_done(p, cave)
        v0, f0 = p.read32(cave + M_V0), p.read32(cave + M_F0)
        after = read_image(p, 'after')
        after2 = read_image(p, 'after (2nd read)') if noise else after
    finally:
        unpark(p, cave)
    for f, b in (('before.bin', before), ('after.bin', after)): open(os.path.join(d, f), 'wb').write(b)
    if noise:
        open(os.path.join(d, 'noise.bin'), 'wb').write(noise_mask(before, before2, after, after2))
    open(os.path.join(d, 'args.bin'), 'wb').write(struct.pack('<%dI' % NARGS, *regs))
    json.dump({'name': name, 'regs': regs, 'v0': v0, 'f0': f0, 'title': p.title(), 'time': time.time(), 'noise': noise, 'when': when,
               'hook_filter': hookside, 'calls_looked_at': tried},
              open(os.path.join(d, 'capture.json'), 'w'), indent=1)
    print('released; compare on the host: python3 -I scripts/fnstat/fnstat.py compare %s' % os.path.relpath(d, ROOT))

def crash_site(harness, err):
    """' (in FUNC+0xOFF)' for a CRASH line's eip, from the harness's symbols"""
    m = re.search(r'eip=([0-9a-f]{8})', err)
    if not m: return ''
    eip = int(m.group(1), 16); best = None
    for l in subprocess.run(['nm', '-n', harness], capture_output=True, text=True).stdout.splitlines():
        c = l.split()
        if len(c) == 3 and c[1] in 'tT' and int(c[0], 16) <= eip: best = (c[2], eip - int(c[0], 16))
    return ' (in %s+0x%x)' % best if best else ''

def noise_mask(*imgs):
    """1 where any two reads of the same moment differ (interrupt handlers writing while the EE is parked)"""
    out = bytearray(len(imgs[0]))
    for a, b in ((imgs[0], imgs[1]), (imgs[2], imgs[3])):
        if a is b: continue
        for i in diff_offsets(a, b): out[i] = 1
    return bytes(out)

def diff_offsets(a, b, chunk=4096):
    for o in range(0, len(a), chunk):
        if a[o:o + chunk] != b[o:o + chunk]:
            for i in range(o, min(o + chunk, len(a))):
                if a[i] != b[i]: yield i

# ---------------------------------------------------------------- host side: compare
def addr_of(off): return RAM_LO + off if off < RAM_HI - RAM_LO else SPR_LO + off - (RAM_HI - RAM_LO)

def actor_members():
    out = []
    for l in open(os.path.join(ROOT, 'include', 'actor.h')):
        m = re.match(r'\s*([\w ]+?)\s+\**(\w+)(\[[^\]]*\])?;\s*/\* 0x([0-9A-Fa-f]+)', l)
        if m: out.append((int(m.group(4), 16), m.group(2)))
    return sorted(out)

def describe(a, regs, meta, datasyms, members):
    actorish = re.match(r'(actor|com)_', meta['name']) is not None
    wins = [dict(x, size=WINDOW, guess=True) for x in meta.get('scope_untyped', []) if DATA_LO <= regs[x['reg']] < RAM_HI]
    for x in meta.get('scope_args', []) + wins:
        base = regs[x['reg']]
        if base <= a < base + x['size']:
            o = a - base
            if x.get('guess') and x['reg'] == 0 and actorish and members:
                mb = [y for y in members if y[0] <= o][-1:]
                return '%s+0x%03X (Actor.%s%s?)' % (REGNAMES[x['reg']], o, mb[0][1] if mb else '?', '+%d' % (o - mb[0][0]) if mb and o != mb[0][0] else '')
            if re.fullmatch(r'Actor\s*\*', x['type']) and members:
                mb = [y for y in members if y[0] <= o][-1:]
                return '%s+0x%03X (Actor.%s%s)' % (REGNAMES[x['reg']], o, mb[0][1] if mb else '?', '+%d' % (o - mb[0][0]) if mb and o != mb[0][0] else '')
            return '%s+0x%X' % (REGNAMES[x['reg']], o)
    best = None
    for s, x in datasyms:
        if x <= a: best = (s, x)
        else: break
    if not best or a - best[1] >= 0x1000: return ''
    return best[0] if a == best[1] else '%s+0x%X' % (best[0], a - best[1])

def ranges(offs):
    out = []
    for o in offs:
        if out and o <= out[-1][1] + 4: out[-1][1] = o
        else: out.append([o, o])
    return out

def cmd_compare(d):
    d = os.path.abspath(d); cap = json.load(open(os.path.join(d, 'capture.json'))); name = cap['name']
    meta = load_meta(name); harness = os.path.join(OUT, name, 'harness'); regs = cap['regs']
    if meta.get('capture_only'): die('%s was built --capture-only (no native side): check the capture with scripts/mipsdiff/mipsdiff.py validate' % name)
    before = open(os.path.join(d, 'before.bin'), 'rb').read(); ps2 = open(os.path.join(d, 'after.bin'), 'rb').read()
    noise = open(os.path.join(d, 'noise.bin'), 'rb').read() if os.path.exists(os.path.join(d, 'noise.bin')) else bytes(IMG)
    syms = symbols(); datasyms = sorted(((s, a) for s, (a, f) in syms.items() if not f), key=lambda x: x[1]); members = actor_members()
    sp = regs[8]
    def off_of(a):
        if RAM_LO <= a < RAM_HI: return a - RAM_LO
        if SPR_LO <= a < SPR_LO + SPR_SZ: return RAM_HI - RAM_LO + a - SPR_LO
        return None
    # the function's data: objects behind its pointer arguments and the data symbols it references; native writes join below
    scope = bytearray(IMG); desc = []
    for x in meta.get('scope_args', []):
        o = off_of(regs[x['reg']])
        if o is not None:
            scope[o:o + x['size']] = b'\1' * len(scope[o:o + x['size']])
            desc.append('%s %s at %08X (0x%X bytes)' % (REGNAMES[x['reg']], x['type'], regs[x['reg']], x['size']))
    for x in meta.get('scope_data', []):
        o = off_of(x['addr'])
        if o is not None: scope[o:o + x['size']] = b'\1' * len(scope[o:o + x['size']])
    for x in meta.get('scope_untyped', []):
        v = regs[x['reg']]
        if DATA_LO <= v < RAM_HI:
            o = off_of(v); scope[o:o + WINDOW] = b'\1' * len(scope[o:o + WINDOW])
            desc.append('%s (%s) window at %08X (0x%X bytes)' % (REGNAMES[x['reg']], x['type'], v, WINDOW))
    if meta.get('scope_data'): desc.append('%d data symbols' % len(meta['scope_data']))
    def masked(o):
        a = addr_of(o)
        return noise[o] or meta['cave'] <= a < meta['cave'] + 0x1000 or sp - 0x4000 <= a < sp
    natives, rc = {}, 0
    for mode in MODES:
        outp = os.path.join(d, 'native_%s.bin' % mode)
        r = subprocess.run([harness, os.path.join(d, 'before.bin'), os.path.join(d, 'args.bin'), outp, mode], capture_output=True, text=True)
        if r.returncode: natives[mode] = 'harness exit %d: %s%s' % (r.returncode, r.stderr.strip(), crash_site(harness, r.stderr)); continue
        nat = open(outp, 'rb').read(); natives[mode] = (nat[:IMG], struct.unpack('<I', nat[IMG:IMG + 4])[0])
        for o in diff_offsets(before, natives[mode][0]): scope[o] = 1
    ps2all = [o for o in diff_offsets(before, ps2) if not masked(o)]
    ps2w = [o for o in ps2all if scope[o]]; bg = [o for o in ps2all if not scope[o]]
    noisy_in = sum(1 for o in range(IMG) if noise[o] and scope[o]) if any(noise) else 0
    print('%s: call a0=%08X a1=%08X a2=%08X sp=%08X ra=%08X (%s)%s' % (name, regs[0], regs[1], regs[2], sp, regs[9], os.path.relpath(d, ROOT),
                                                                    '\n  picked by --when ' + cap['when'] if cap.get('when') else ''))
    print('compared: %s, plus every byte the native run wrote%s' % ('; '.join(desc) or 'no pointer arguments or data symbols',
                                                                 '; %d noisy bytes in it excluded' % noisy_in if noisy_in else ''))
    print('PCSX2 wrote %d bytes there:' % len(ps2w))
    for lo, hi in ranges(ps2w)[:40]:
        print('  %08X..%08X %-32s %s -> %s' % (addr_of(lo), addr_of(hi), describe(addr_of(lo), regs, meta, datasyms, members),
                                                before[lo:hi + 1][:16].hex(), ps2[lo:hi + 1][:16].hex()))
    bgr = ranges(bg)
    print('PCSX2 also wrote %d bytes in %d ranges elsewhere (background: interrupts, other EE threads, IOP DMA; not compared)%s'
          % (len(bg), len(bgr), ', largest:' if bgr else ''))
    for lo, hi in sorted(bgr, key=lambda r: r[0] - r[1])[:3]:
        print('  %08X..%08X %-32s %d-byte span' % (addr_of(lo), addr_of(hi), describe(addr_of(lo), regs, meta, datasyms, members), hi - lo + 1))
    verdict, res = None, {'name': name, 'float_fns': meta.get('float_fns', []), 'softdouble_fns': meta.get('softdouble_fns', []),
                          'nonmatching': meta.get('nonmatching', []), 'when': cap.get('when'), 'a0': regs[0], 'ps2_wrote': len(ps2w), 'background': len(bg)}
    for mode in MODES:
        if isinstance(natives[mode], str):
            print('native %s: %s' % (mode, natives[mode])); rc = 1
            verdict = verdict or ('STUB CALLED ' + natives[mode].split('STUB CALLED:')[1].strip() if 'STUB CALLED' in natives[mode] else 'HARNESS FAILED')
            res[mode] = {'error': natives[mode]}; continue
        nat, nv0 = natives[mode]
        wrote = sum(1 for _ in diff_offsets(before, nat))
        bad = [o for o in diff_offsets(nat, ps2) if scope[o] and not masked(o)]
        retok, retbad = '', False
        if meta['ret'] != 'void':
            want = cap['f0'] if is_float(meta['ret']) else cap['v0']
            retbad = nv0 != want
            retok = '; return %08X, PCSX2 %08X: %s' % (nv0, want, 'DIFFERENT' if retbad else 'same')
        res[mode] = {'wrote': wrote, 'differ': len(bad), 'ret': nv0, 'ret_bad': retbad}
        print('native %s: wrote %d bytes; %s%s' % (mode, wrote, 'all equal to PCSX2' if not bad else '%d bytes differ from PCSX2' % len(bad), retok))
        for lo, hi in ranges(bad)[:20]:
            print('  %08X..%08X %-32s PCSX2 %s native %s' % (addr_of(lo), addr_of(hi), describe(addr_of(lo), regs, meta, datasyms, members),
                                                         ps2[lo:hi + 1][:16].hex(), nat[lo:hi + 1][:16].hex()))
        if mode == VERDICT:
            if bad or retbad: verdict, rc = 'DIFFERENT (%s: %d bytes%s)' % (VERDICT, len(bad), ', return value' if retbad else ''), 1
            elif not wrote and not ps2w and meta['ret'] == 'void':
                verdict, rc = 'NOTHING TESTED: the call changed nothing (pick a call with capture --moving / --when)', 4
            else: verdict = 'MATCH (%s: native wrote %d bytes, all equal to PCSX2%s)' % (VERDICT, wrote, ', return value same' if meta['ret'] != 'void' else '')
    if not any(isinstance(natives[m], str) for m in natives):
        res['rz_rn_same'] = natives['rz'] == natives['rn']
        res['mx_is'] = 'rz' if natives['mx'] == natives['rz'] else 'rn' if natives['mx'] == natives['rn'] else 'neither'
        if not res['rz_rn_same']:
            dd = list(diff_offsets(natives['rz'][0], natives['rn'][0]))
            print('rz and rn runs differ: %d bytes%s' % (len(dd), ', return value' if natives['rz'][1] != natives['rn'][1] else ''))
            for lo, hi in ranges(dd)[:10]:
                print('  %08X..%08X %-32s rz %s rn %s' % (addr_of(lo), addr_of(hi), describe(addr_of(lo), regs, meta, datasyms, members),
                                                       natives['rz'][0][lo:hi + 1][:16].hex(), natives['rn'][0][lo:hi + 1][:16].hex()))
    res['verdict'], res['rc'] = verdict, rc
    json.dump(res, open(os.path.join(d, 'result.json'), 'w'), indent=1)
    print('RESULT: %s' % verdict)
    return rc

# ---------------------------------------------------------------- selftest: fake PINE server
def cmd_selftest():
    import socket, threading, io, contextlib
    name = 'actor_stepMoveVector'
    cmd_build(name)
    meta = load_meta(name); cave = meta['cave']; harness = os.path.join(OUT, name, 'harness')
    d = os.path.join(OUT, 'selftest'); os.makedirs(d, exist_ok=True)
    img = elf_image()
    still, actor = 0x01E00000, 0x01E01000     # above the ELF's bss: scratch Actors for the test (one at rest, one moving)
    def put(off, fmt, v): struct.pack_into(fmt, img, actor - RAM_LO + off, v)
    put(0x000, '<h', 120); put(0x002, '<h', -40); put(0x018, '<i', 0x18000); put(0x01C, '<i', -0x9000); put(0x020, '<i', 0x800)
    put(0x024, '<i', 0x1000); put(0x028, '<i', 3); put(0x030, '<B', 2); put(0x031, '<B', 1); put(0x048, '<i', 0x4000)
    mem = {}                                 # the fake EE: low memory (mailbox) as a dict, the rest from img
    def rd(a, n):
        if RAM_LO <= a < RAM_HI: return bytes(img[a - RAM_LO:a - RAM_LO + n])
        if SPR_LO <= a < SPR_LO + SPR_SZ: o = RAM_HI - RAM_LO + a - SPR_LO; return bytes(img[o:o + n])
        return b''.join(struct.pack('<I', mem.get(a + i, 0)) for i in range(0, n, 4))[:n]
    def wr(a, v):
        if RAM_LO <= a < RAM_HI: struct.pack_into('<I', img, a - RAM_LO, v)
        else: mem[a] = v
    sock = os.path.join(d, 'pine.sock')
    if os.path.exists(sock): os.unlink(sock)
    srv = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM); srv.bind(sock); srv.listen(1)
    plant = actor + 0x01C                    # the "emulator" result differs from native here, to test the report
    st = {'calls': 0, 'plant': False, 'parked': [], 'ee': None}
    jback = (0x02 << 26) | (((meta['addr'] + 8) >> 2) & 0x03FFFFFF)      # the trampoline: entry word 0, then `j entry+8`
    tramp = next(cave + 0x100 + 4 * i for i in range(len(meta['code']) - 1)
                 if meta['code'][i] == meta['entry_orig'][0] and meta['code'][i + 1] == jback)
    CALLER = 0x00161500
    def body():
        """the function itself, at the hook's trampoline: the native harness for a parked call (state 2), nothing for the rest"""
        if mem.get(cave + M_STATE) != 2: return
        pre = os.path.join(d, 'ee_before.bin'); post = os.path.join(d, 'ee_after.bin'); ab = os.path.join(d, 'ee_args.bin')
        open(pre, 'wb').write(img); open(ab, 'wb').write(struct.pack('<%dI' % NARGS, *[mem.get(cave + M_ARGS + 4 * i, 0) for i in range(NARGS)]))
        subprocess.run([harness, pre, ab, post, 'rz'], check=True)
        img[:] = open(post, 'rb').read()[:IMG]
        if st['plant']: struct.pack_into('<i', img, plant - RAM_LO, struct.unpack_from('<i', img, plant - RAM_LO)[0] + 1)
        img[0x36E71A - RAM_LO] ^= 1; img[0x924680 - RAM_LO:0x924690 - RAM_LO] = os.urandom(16)   # background activity
    def ee_step(budget=400):
        """the fake EE: calls one after another (a0 alternating between the resting and the moving Actor), each entering at the
        function's entry and running the hook's real words (a MIPS interpreter for the instructions the hook uses), so the filter
        and the mailbox protocol are the assembled ones. A request lets it run `budget` instructions."""
        for _ in range(budget):
            e = st['ee']
            if e is None:
                r = [0] * 32; r[4] = (still, actor)[st['calls'] % 2]; r[6] = 0x41; r[29] = 0x01FFF000; r[31] = CALLER
                st['calls'] += 1; e = st['ee'] = {'r': r, 'pc': meta['addr'], 'npc': meta['addr'] + 4}
            r, pc = e['r'], e['pc']
            if pc == CALLER: st['ee'] = None; continue
            if pc == tramp or (pc == meta['addr'] and rd(pc, 4) != struct.pack('<I', meta['entry_hook'][0])):
                body(); r[2] = 0; e['pc'], e['npc'] = r[31], r[31] + 4; continue
            w = struct.unpack('<I', rd(pc, 4))[0]
            op, rs, rt, rdg, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 0xFFFF
            simm = imm - 0x10000 if imm & 0x8000 else imm
            nxt, target = e['npc'], e['npc'] + 4
            was = mem.get(cave + M_STATE)
            if op == 0 and w & 0x3F == 0x00 and w == 0: pass                                       # nop
            elif op == 0 and w & 0x3F == 0x21: r[rdg] = (r[rs] + r[rt]) & 0xFFFFFFFF                # addu
            elif op == 0 and w & 0x3F == 0x2B: r[rdg] = int(r[rs] < r[rt])                          # sltu
            elif op == 0 and w & 0x3F == 0x08: target = r[rs]                                      # jr
            elif op == 0x0F: r[rt] = imm << 16                                                     # lui
            elif op == 0x0D: r[rt] = r[rs] | imm                                                   # ori
            elif op == 0x0C: r[rt] = r[rs] & imm                                                   # andi
            elif op == 0x09: r[rt] = (r[rs] + simm) & 0xFFFFFFFF                                   # addiu
            elif op == 0x23: r[rt] = struct.unpack('<I', rd((r[rs] + simm) & 0xFFFFFFFF, 4))[0]    # lw
            elif op == 0x2B: wr((r[rs] + simm) & 0xFFFFFFFF, r[rt])                                # sw
            elif op == 0x39: wr((r[rs] + simm) & 0xFFFFFFFF, 0)                                    # swc1 (no FPU: 0)
            elif op in (0x04, 0x05):                                                               # beq bne
                if (r[rs] == r[rt]) == (op == 0x04): target = (pc + 4 + (simm << 2)) & 0xFFFFFFFF
            elif op in (0x02, 0x03):                                                               # j jal
                target = ((pc + 4) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
                if op == 0x03: r[31] = pc + 8
            else: raise RuntimeError('fake EE: instruction %08X at 0x%X not modelled' % (w, pc))
            r[0] = 0
            e['pc'], e['npc'] = nxt, target
            if mem.get(cave + M_STATE) == 1 and was != 1: st['parked'].append(r[4])
    lock = threading.Lock()
    def accept():
        while True:
            c, _ = srv.accept()     # one client at a time, like PCSX2: the next connection waits until this one closes
            try: serve(c)
            except OSError: pass
            finally: c.close()
    def serve(c):
        while True:
            hdr = c.recv(4, socket.MSG_WAITALL)
            if len(hdr) < 4: return
            n = struct.unpack('<I', hdr)[0]; body = b''
            while len(body) < n - 4: body += c.recv(n - 4 - len(body))
            out, i = bytearray(), 0
            while i < len(body):
                op = body[i]
                if op == 3 and RAM_LO <= struct.unpack_from('<I', body, i + 1)[0] < RAM_HI:
                    j = i                    # a run of Read64 inside RAM: one slice per contiguous run
                    while j < len(body) and body[j] == 3: j += 5
                    addrs = struct.unpack_from('<' + 'xI' * ((j - i) // 5), body, i)
                    k = 0
                    while k < len(addrs):
                        m = k
                        while m + 1 < len(addrs) and addrs[m + 1] == addrs[m] + 8 and addrs[m + 1] < RAM_HI: m += 1
                        out += rd(addrs[k], 8 * (m - k + 1)); k = m + 1
                    i = j
                elif op in (0, 1, 2, 3):
                    a = struct.unpack_from('<I', body, i + 1)[0]; out += rd(a, 1 << op); i += 5
                elif op in (4, 5, 6, 7):
                    a = struct.unpack_from('<I', body, i + 1)[0]; sz = 1 << (op - 4)
                    v = int.from_bytes(body[i + 5:i + 5 + sz], 'little'); i += 5 + sz
                    if op == 6: wr(a, v)
                    if op == 7: wr(a, v & 0xFFFFFFFF); wr(a + 4, v >> 32)
                elif op == 0x0B: t = b'fake PCSX2\0'; out += struct.pack('<I', len(t)) + t; i += 1
                elif op == 0x0F: out += struct.pack('<I', 0); i += 1
                else: out = None; break
            with lock: ee_step()
            c.sendall(struct.pack('<IB', 5 + len(out or b''), 0 if out is not None else 0xFF) + bytes(out or b''))
    threading.Thread(target=accept, daemon=True).start()
    # install writes into img (the function entry) and mem (the cave)
    a = ['--socket', sock]
    cmd_install(name, a)
    import pine as P
    A = P.Pine(path=sock); A.title(); B = P.Pine(path=sock); B.s.settimeout(1)
    try: B.title(); served = True
    except ConnectionError: served = False
    A.close(); B.close()
    checks0 = [('fake PINE: 2nd connection unserved (as PCSX2)', not served)]
    def run(f, *x):
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf): rc = f(*x)
        print(buf.getvalue()); return rc, buf.getvalue()
    def last_capture():
        caps = sorted(x for x in os.listdir(os.path.join(OUT, name)) if re.match(r'\d{8}-\d{6}$', x))
        return os.path.join(OUT, name, caps[-1])
    checks = checks0
    _, out = run(cmd_capture, name, a + ['--survey', '4'])
    checks.append(('survey lists both actors', 'a0=01E00000' in out and 'a0=01E01000' in out and '2 distinct a0' in out))
    st['plant'] = True; time.sleep(1.1)                     # (capture directories are named by the second)
    k = len(st['parked'])
    _, out = run(cmd_capture, name, a + ['--no-noise', '--moving'])
    checks.append(('--moving: the hook skips the resting actor', 'call 1 matched' in out and '(filter in the hook)' in out
                   and st['parked'][k:] == [actor] and st['calls'] > 2))
    rc, out = run(cmd_compare, last_capture())
    checks.append(('planted difference found', rc == 1 and 'RESULT: DIFFERENT (rz: 1 bytes)' in out and 'a0+0x01C (Actor.velY)' in out))
    checks.append(('background reported, not compared', 'elsewhere (background' in out and '00924680..0092468F' in out))
    st['plant'] = False; time.sleep(1.1)
    run(cmd_capture, name, a + ['--no-noise', '--moving'])
    rc, out = run(cmd_compare, last_capture())
    checks.append(('clean call matches', rc == 0 and 'RESULT: MATCH (rz: native wrote' in out))
    time.sleep(1.1)
    run(cmd_capture, name, a + ['--no-noise', '--a0', hex(still)])
    rc, out = run(cmd_compare, last_capture())
    checks.append(('a resting actor is NOTHING TESTED', rc == 4 and 'NOTHING TESTED' in out))
    def dies(*x):
        t = time.time(); buf = io.StringIO()
        try:
            with contextlib.redirect_stdout(buf), contextlib.redirect_stderr(buf): f = x[0](*x[1:])
            code = 0
        except SystemExit as e: code = e.code
        print(buf.getvalue()); return code, buf.getvalue(), time.time() - t
    # the 2026-12-13 hang: calls keep arriving, none qualifies; the search must still end at --timeout
    k = len(st['parked'])
    code, out, t = dies(cmd_capture, name, a + ['--no-noise', '--when', 'a0 == 0x1234', '--timeout', '3'])
    checks.append(('--when never true: timeout with calls arriving', code == 1 and t < 8 and 'no matching call within 3 s' in out
                   and len(st['parked']) - k > 1 and rd(cave + M_STATE, 4) == bytes(4)))
    k, n0 = len(st['parked']), st['calls']
    code, out, t = dies(cmd_capture, name, a + ['--no-noise', '--nonzero', '0x100', '--timeout', '2'])
    checks.append(('--nonzero never true: no call parked', code == 1 and t < 6 and '0 calls looked at' in out
                   and len(st['parked']) == k and st['calls'] - n0 > 10 and rd(cave + M_STATE, 4) == bytes(4)))
    time.sleep(1.1)
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); sys.dont_write_bytecode = True
    import batch as B
    tf = os.path.join(d, 'targets.tsv')
    open(tf, 'w').write('actor_stepMoveVector\tmovement\t2\t--moving\t\tselftest row\n')
    rc, out = run(B.cmd_run, tf, a + ['--timeout', '20'])
    restored = rd(meta['addr'], 8) == struct.pack('<2I', *meta['entry_orig'])
    bdir = os.path.join(ROOT, out.split('results in ')[1].split()[0]) if 'results in ' in out else ''
    caps = [l.split('\t')[1] for l in open(os.path.join(bdir, 'captures.tsv'))] if bdir else []
    dropped = caps and not any(os.path.exists(os.path.join(c, f)) for c in caps for f in ('before.bin', 'after.bin', 'native_mx.bin'))
    checks.append(('batch: 2 captures MATCH, entry restored', rc == 0 and 'MATCH x2' in out and restored and dropped))
    time.sleep(1.1)
    rc, out = run(B.cmd_run, tf, a + ['--timeout', '20', '--no-compare'])
    bdir = os.path.join(ROOT, out.split('results in ')[1].split()[0])
    kept = all(os.path.exists(os.path.join(l.split('\t')[1], 'before.bin')) for l in open(os.path.join(bdir, 'captures.tsv')))
    rc2, out2 = run(B.report, bdir)
    checks.append(('batch --no-compare, then report', rc == 0 and kept and 'MATCH x2' in out2))
    time.sleep(1.1)
    open(tf, 'w').write('actor_stepMoveVector\tmovement\t2\t--when "a0 == 0x1234"\t\tnever true\n')
    t = time.time(); rc, out = run(B.cmd_run, tf, a + ['--timeout', '3'])
    restored = rd(meta['addr'], 8) == struct.pack('<2I', *meta['entry_orig'])
    checks.append(('batch: NO CALL at --timeout, next target', rc == 0 and time.time() - t < 10 and 'NO CALL (no matching call within 3 s' in out and restored))
    time.sleep(1.1)
    import signal
    threading.Timer(2.0, os.kill, (os.getpid(), signal.SIGINT)).start()
    t = time.time(); rc, out = run(B.cmd_run, tf, a + ['--timeout', '60'])
    restored = rd(meta['addr'], 8) == struct.pack('<2I', *meta['entry_orig'])
    checks.append(('batch: Ctrl-C shows the search, restores', rc == 130 and time.time() - t < 10 and '| interrupted: ' in out and 'calls looked at' in out
                   and restored and rd(cave + M_STATE, 4) == bytes(4) and rd(cave + M_ARM, 4) == bytes(4)))
    for c, ok in checks: print('  %-40s %s' % (c, 'ok' if ok else 'FAIL'))
    ok = all(ok for _, ok in checks)
    print('SELFTEST %s' % ('PASS' if ok else 'FAIL')); return 0 if ok else 1

def main(argv):
    if len(argv) < 2: usage()
    c = argv[1]
    if c == 'build' and len(argv) >= 3:
        cmd_build(argv[2], int(opt(argv, '--cave', hex(CAVE)), 0), tuple(x for x in opt(argv, '--stub', '').split(',') if x),
                  tuple(x for x in opt(argv, '--nonmatching', '').split(',') if x), '--capture-only' in argv); return 0
    if c == 'install' and len(argv) >= 3: cmd_install(argv[2], argv); return 0
    if c == 'pnach' and len(argv) == 3: cmd_pnach(argv[2]); return 0
    if c == 'uninstall' and len(argv) >= 3: cmd_uninstall(argv[2], argv); return 0
    if c == 'capture' and len(argv) >= 3: cmd_capture(argv[2], argv); return 0
    if c == 'compare' and len(argv) == 3: return cmd_compare(argv[2])
    if c == 'selftest' and len(argv) == 2: return cmd_selftest()
    usage()

if __name__ == '__main__':
    sys.exit(main(sys.argv))
