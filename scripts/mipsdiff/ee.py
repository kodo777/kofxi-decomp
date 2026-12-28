"""R5900 (EE) interpreter for scripts/mipsdiff (docs/PORT.md 'Verifying attempts'): runs one function call on a RAM image.

The original MIPS and a non-matching attempt compiled with CodeWarrior run in this same interpreter, so a modelling error in it
affects both alike; it is validated against PCSX2 captures (mipsdiff.py validate). Scope: what game code uses. Anything outside it
raises Unsupported (the function is then not verifiable here); a hardware register, COP0 or syscall raises Hardware (the function
stays on fnstat, decision of 2026-12-19).

Memory: EE RAM 0x00000000-0x01FFFFFF (KSEG0/1 and the 0x20/0x30 uncached mirrors fold onto it), the scratchpad 0x70000000 (16 KB),
and an extra region at 0x02000000 where mipsdiff links the attempt. Floats: IEEE single with round toward zero, denormal operands
read as zero, tiny results flushed to zero, overflow saturated to +-Fmax. The EE FPU has no NaN or infinity: exponent 255 is an
ordinary number (0x7F800000 = 2^128, 0xFFFFFFFF = -(2-2^-23)*2^128), so Fmax is 0x7FFFFFFF, not IEEE's 0x7F7FFFFF (the EE's
documented behaviour; PCSX2 clamps to 0x7F7FFFFF instead because x86 would make such values NaN/Inf).
"""
from fractions import Fraction
import math, struct

M64 = (1 << 64) - 1
M32 = 0xFFFFFFFF
RAM_SIZE = 0x02000000
EXT_BASE, EXT_SIZE = 0x02000000, 0x00100000
SPR_BASE, SPR_SIZE = 0x70000000, 0x4000
RETURN = 0x7FFFFFF0          # ra of the call: reaching it ends the run
FLT_MAX = 0x7FFFFFFF           # EE Fmax: exponent 255 is an ordinary exponent
OVF = Fraction(2) ** 129        # magnitudes from here on saturate to +-FLT_MAX

# VU0 edge cases (EE.vu_edge counts them per run; mipsdiff reports them with the check). Tags: COP1-assumed = documented for the
# EE FPU (COP1), assumed for VU; PCSX2-reference = only PCSX2's VU interpreter decides (it is the behaviour reference, decision of
# 2026-12-23); open = no source, the model's choice. docs/PORT.md 'VU0 macro mode' lists the same rules.
# Gate (user, 2026-12-23): what the VU0 model has been validated against. None: nothing yet, so no function that runs a COP2
# instruction is recorded as verified (mipsdiff records it as pending). 'pcsx2': fnstat captures replayed by mipsdiff.py validate
# (PCSX2's VU interpreter path). 'hardware': the real-PS2 harness (docs/PORT.md, later item). A verified row of a COP2 user records
# the level it was verified at (method +vu0-pcsx2 / +vu0-hardware), so rows can be upgraded when the level rises.
VU0_LEVELS = (None, 'pcsx2', 'hardware')
VU0_VALIDATED = 'hardware'  # 2026-12-28: the real-hardware harness run (SCPH-50000; docs/PORT.md 'Real-hardware float test harness');
                            # before it: 'pcsx2', 30 fnstat captures at the main menu (2026-12-23)
# The VU_EDGE rules the hardware run confirmed (status 'hardware'); a check whose original meets any other rule is recorded pending
# "depends on unvalidated VU0 rule X", not verified. The rules the run corrected were changed to the hardware behaviour first.
VU0_VALIDATED_RULES = {'exp255_in', 'denormal_in', 'overflow', 'exp255_out', 'rz_ne_rn', 'addsub_align',
                       'madd_fused', 'zero_sign', 'sqrt_negative', 'op_vftoi', 'op_vopm', 'hw_table', 'hw_roll'}
VU_EDGE = {
    # status: 'hardware' confirmed by the hardware run as modelled; 'hardware-corrected' the run disagreed and the model now does what
    # the hardware did (confirmed after the change); 'open' not settled (the reason in the text); counts: docs/PORT.md
    'exp255_in':     ('hardware', 'operand with exponent 255 read as an ordinary number (PCSX2 clamps it to +-0x7F7FFFFF)'),
    'denormal_in':   ('hardware', 'denormal operand read as zero, its sign kept'),
    'overflow':      ('hardware', 'result >= 2^129 saturated to +-0x7FFFFFFF (PCSX2: +-0x7F7FFFFF); MADD/MSUB whose product overflows: the result is that saturated product, whatever ACC holds (hardware-corrected)'),
    'exp255_out':    ('hardware', 'result in [2^128, 2^129) kept with exponent 255 (PCSX2 clamps it to +-0x7F7FFFFF)'),
    'denormal_out':  ('open',     'nonzero result below 2^-126 flushed to signed zero; hardware: so for every VADD/VSUB/VMUL edge record, but one VMSUB underflow (1.5*0x00800001 from ACC 0x00800000) gave 0x80000002 (docs/PORT.md)'),
    'rz_ne_rn':      ('hardware-corrected', 'inexact result where round toward zero and IEEE round-to-nearest differ in the last bit; add/sub round toward zero the guard-bit sum of addq, not the exact sum'),
    'addsub_align':  ('hardware-corrected', 'add/sub whose smaller operand loses bits in alignment: one guard bit kept, the rest dropped, then round toward zero (addq; 100000/100000 sweep lanes)'),
    'madd_fused':    ('hardware', 'MADD/MSUB where one rounding would differ from the two used (product rounded first, then the addq sum)'),
    'zero_sign':     ('hardware', 'exact zero sum: +0, -0 only for -0 + -0 (IEEE under round toward zero)'),
    'sqrt_negative': ('hardware', 'VSQRT of a negative-signed operand gives sqrt(|x|) and sets I (status bit 4) and IS (bit 10), -0 included (hardware run v2: 1229 of 1229)'),
    'op_vdiv':       ('open',     'VDIV Q = fs.fsf / ft.ftf rounded toward zero; hardware: that or one higher (47 of 784 edge records one higher), like the FPU divider: model not known'),
    'div_zero':      ('open',     'VDIV by a zero (or denormal) divisor gives +-0x7FFFFFFF, sign of fs xor ft; the hardware run is consistent (read back through the lossy 1.0*Q multiply as 0x7FFFFFFE) but cannot prove it; D/I flags as modelled'),
    'vu_flags':      ('open',     'MAC/status flags read or written by cfc2/ctc2 (vi16 status, vi17 MAC, vi18 clip): set at once by each FMAC result (Z: magnitude 0, -0 included; S: sign bit; U: flushed to zero; O: saturated; fields outside the dest mask cleared), sticky bits 6-11 OR-ed in, for MADD/MSUB also the product\'s own Z/S/U/O; I/D (bits 4, 5) set by VDIV/VSQRT (a negative-signed VSQRT operand: I) and kept by FMAC ops; ctc2 vi16 writes the sticky bits only; FTOI leaves the flags. Hardware run v2: a read right after the op equals one four vnops later in every record, and this model agrees with all 980 v2 flag records and every status of the Q groups; still open: an O bit the hardware sets for an exponent-255 lane of ACC-destination ops (VMULA/VMADDA/VMSUBA edge records, 20 records)'),
    'op_vftoi':      ('hardware', 'VFTOI0/4/12/15: fs * 2^(0/4/12/15) truncated toward zero, saturated to +-0x7FFFFFFF/0x80000000; the flags are left as they were'),
    'op_vmfir':      ('open',     'VMFIR from vi0: the dest fields get 0 (VI0 reads 0; VI1-15 not modelled) (not in the hardware run)'),
    'op_vopm':       ('hardware', 'VOPMULA/VOPMSUB (outer product: x = fs.y*ft.z, y = fs.z*ft.x, z = fs.x*ft.y; OPMSUB rounds the product first like MSUB): every hardware difference is a mul_low product'),
    'hw_roll':       ('hardware', 'FPU mul.s of a roll, an integer n (fs) times a rand_unitFloat value (ft) or the reverse, listed in the console roll check\'s exceptions (config/eefloat_rolls.txt): the console\'s product'),
    'hw_table':      ('hardware', 'FPU div.s / mul.s with operands in the float table (config/eefloat_table.txt, scripts/mipsdiff/eetable.py): the result the hardware gave for exactly these operands'),
    'div_round':     ('open',     'inexact FPU div.s / rsqrt.s quotient: the hardware gives the quotient rounded toward zero or one higher, depending on both operands (v2 sweep: 11160 of 30000 one higher; round to nearest would agree with 84%; exact quotients stay exact); model not known, here round toward zero'),
    'sqrt_round':    ('open',     'inexact sqrt.s / rsqrt.s / VSQRT root: the hardware gives the root rounded toward zero or one higher, one higher only when the fraction is above 1/2 (v2 sweep: 2357 of 9987); model not known, here round toward zero'),
    'fcr31_flags':   ('open',     'cfc1 of FCR31: the FPU cause/sticky flags (U, O, D, I) are not modelled (reads give C and the bits 24 and 0 only); the hardware sets them (v1 FPU edge records)'),
    'mul_low':       ('open',     'a product whose exact bits below the result lsb are under 2^-8 ulp (ft not a power of two): the hardware multiplier (Booth recoding, truncated reduction; not commutative) gives round toward zero or one lower, here round toward zero'),
}


def _rolls():
    """the console's roll exceptions (eetable.rolls(): config/eefloat_rolls.txt with its exception list; EEFLOAT_ROLLS overrides)"""
    import eetable
    return eetable.rolls()


def _table():
    """the float table (eetable.table(): config/eefloat_table.txt once a hardware table run exists; EEFLOAT_TABLE overrides)"""
    import eetable
    return eetable.table()


class Unsupported(Exception): pass
class Hardware(Exception): pass
class Fault(Exception): pass

MMIO_LO, MMIO_HI = 0x10002000, 0x10020000           # EE registers logged in MMIO-log mode (the timers below 0x10002000 are clocks)
CLOCK_LO, CLOCK_HI = 0x10000000, 0x10002000         # the timers (T0-T3): clock inputs in clock-input mode (mmio['clock'])
COUNT_KEY = 9                                        # the key of COP0 Count (register 9) in the MMIO-log read sequences
def phys(a):
    a &= M32; t = a >> 28
    if t in (2, 3): return a & 0x0FFFFFFF
    if t >= 8: return a & 0x1FFFFFFF
    return a
class Timeout(Exception): pass


def s32(x):
    x &= M32
    return x | 0xFFFFFFFF00000000 if x & 0x80000000 else x
def i32(x):
    x &= M32
    return x - (1 << 32) if x & 0x80000000 else x
def i64(x):
    x &= M64
    return x - (1 << 64) if x & (1 << 63) else x
def sx16(x): return x - 0x10000 if x & 0x8000 else x


# ---- floats ---------------------------------------------------------------------------------------------------------------
def f2q(b):
    """EE float bits -> exact Fraction (denormals as zero; exponent 255 ordinary)"""
    e = (b >> 23) & 0xFF
    if e == 0: return Fraction(0)
    m = (b & 0x7FFFFF) | 0x800000; e -= 150
    q = Fraction(m << e) if e >= 0 else Fraction(m, 1 << -e)
    return -q if b >> 31 else q

def addq(a, b, sub=False):
    """a +- b as the PS2's adder computes it, before rounding (FPU add/sub/adda/suba/madd/msub and the VU0 FMAC adder): the
    smaller operand is aligned to the larger one's exponent keeping ONE guard bit, the bits below it dropped (no sticky bit), then
    added exactly; the caller rounds toward zero. Fitted to the real-hardware harness run of 2026-12-28 (SCPH-50000,
    docs/PORT.md 'Real-hardware float test harness'): all 100000 VADD/VSUB sweep lanes and all FPU add.s/sub.s records; an
    exact sum rounded toward zero (the model until then, PCSX2's) matched 73%. Denormals read as zero, exponent 255 ordinary."""
    if sub: b ^= 0x80000000
    ea, eb = (a >> 23) & 0xFF, (b >> 23) & 0xFF
    if not ea: return f2q(b)
    if not eb: return f2q(a)
    ma, mb = (a & 0x7FFFFF) | 0x800000, (b & 0x7FFFFF) | 0x800000
    if (eb, mb) > (ea, ma): a, b, ea, eb, ma, mb = b, a, eb, ea, mb, ma
    small = (mb << 1) >> (ea - eb)
    t = (-(ma << 1) if a >> 31 else ma << 1) + (-small if b >> 31 else small)
    e = ea - 151
    return Fraction(t << e) if e >= 0 else Fraction(t, 1 << -e)

def fadd(a, b, sub=False):
    """FPU add.s/sub.s (and the add of adda/suba/madd/msub): the hardware adder (addq), rounded toward zero; an exact zero is -0
    only when both operands are (signed) zeros of negative sign after the subtraction's sign flip (hardware run 2026-12-28:
    -0 + -0 = -0, also for negative denormals read as -0)"""
    q = addq(a, b, sub)
    if q == 0:
        bb = b ^ 0x80000000 if sub else b
        za, zb = not (a >> 23) & 0xFF, not (bb >> 23) & 0xFF
        return 0x80000000 if za and zb and a >> 31 and bb >> 31 else 0
    return q2f(q)

def fkey(b):
    """FPU min.s/max.s order: the raw bits as a sign-magnitude integer (hardware run 2026-12-28: a denormal beats 0, +0 beats -0)"""
    return (b & 0x7FFFFFFF) if not b >> 31 else -(b & 0x7FFFFFFF) - 1

def q2f(q, neg_zero=False):
    """exact value -> float32 bits, rounded toward zero, flushed to zero below FLT_MIN, saturated at FLT_MAX"""
    if q == 0: return 0x80000000 if neg_zero else 0
    sign = 0x80000000 if q < 0 else 0
    v = -q if q < 0 else q
    n, d = v.numerator, v.denominator
    e = n.bit_length() - d.bit_length()
    if (n << -e if e < 0 else n) < (d << e if e > 0 else d): e -= 1     # now 2^e <= v < 2^(e+1)
    if e > 128: return sign | FLT_MAX
    if e < -126: return sign
    sh = 23 - e
    m = (n << sh) // d if sh >= 0 else n // (d << -sh)
    return sign | ((e + 127) << 23) | (m & 0x7FFFFF)

def fsqrt(b):
    q = abs(f2q(b))                     # the EE takes the square root of |x|
    if q == 0: return 0
    n, d = q.numerator, q.denominator
    # floor(sqrt(q) * 2^s) / 2^s with s chosen so the root keeps >= 40 significant bits before q2f rounds it toward zero (the
    # floor of a floor is the floor, so this is the exact truncation). A fixed s = 60 (until 2026-12-28) lost the low bits of
    # roots below ~2^-36 and gave 0 below 2^-60 (sqrt(2^-126) = 2^-63 came out 0): found by the hwfloat PCSX2 run.
    s = max(0, 40 - (n.bit_length() - d.bit_length()) // 2)
    r = math.isqrt((n << (2 * s)) // d)
    return q2f(Fraction(r, 1 << s))


# ---- the machine ----------------------------------------------------------------------------------------------------------
class EE:
    def __init__(self, ram, spr=None, ext=None):
        self.ram = ram                                  # bytearray(RAM_SIZE)
        self.spr = spr if spr is not None else bytearray(SPR_SIZE)
        self.ext = ext if ext is not None else bytearray(EXT_SIZE)
        self.gpr = [0] * 32; self.gprh = [0] * 32       # low and high 64 bits of the 128-bit registers
        self.lo = self.hi = self.lo1 = self.hi1 = 0
        self.sa = 0
        self.status = 0x70030C13      # COP0 Status as user code sees it: EIE (bit 16) and IE set
        self.fpr = [0] * 32; self.acc = 0; self.fcc = 0
        self.cache = {}
        self.cover = None                               # (lo, hi, dict) : conditional branches in [lo, hi) -> {taken: count}
        self.reads = None                               # set of byte addresses read (inputs), when recording
        self.steps = 0; self.max_steps = 5_000_000
        self.models = {}                                # pc -> (name, fn(ee)): library functions modelled, not run
        self.undo = None                                # list of (buffer, offset, old bytes, address) when journaling writes
        self.fn_range = None; self.fn_reads = None      # bytes read by instructions in [lo, hi) (the function itself)
        self.cur_pc = 0
        self.models_used = set()
        self.syscalls = {}                              # number -> (name, fn(ee)): kernel calls modelled
        self.code_ranges = [(0x100000, 0x358400), (EXT_BASE, EXT_BASE + EXT_SIZE)]   # where a jump may land
        self.sema_next = 1; self.poll_fail = 0; self.poll_n = 0
        self.libmap = None; self.lib_entry = 0           # bytearray per code word: 1 = library code
        self.stack_win = None; self.stack_written = set(); self.uninit = 0; self.uninit_pc = 0   # uninitialised stack reads (see mipsdiff)
        self.ccover = None
        self.cmplog = None; self.prov = {}                # comparison log (see _cmplog_step)
        # MMIO-log mode (mipsdiff): None, or {'log': [(address, bytes, value)], 'base': {byte address: value}, 'seq': {address:
        # [values]}, 'n': {address: reads so far}, 'stack': (lo, hi)}. EE register accesses (MMIO_LO..MMIO_HI) made outside library
        # code are not performed: a write is appended to 'log' (in order), the k-th read of an address returns seq[address][k],
        # then the 'base' bytes (0 where unset: a DMA channel reads idle). Library code still raises Hardware (made opaque).
        # With 'clock' set (clock-input mode: attempt-vs-original checks of game code), the timers (CLOCK_LO..CLOCK_HI) and COP0
        # Count (key COUNT_KEY) are read and written the same way: per-read value sequences, varied by the checker.
        self.mmio = None
        # VU0 macro mode (COP2): 32 VF registers as [x, y, z, w] float bits (VF0 reads (0, 0, 0, 1.0), writes are dropped), the
        # accumulator, Q and whether a VSQRT's Q is still pending (no VWAITQ yet); vu_edge counts the edge cases met (VU_EDGE)
        self.vf = [[0, 0, 0, 0] for _ in range(32)]; self.vf[0] = [0, 0, 0, 0x3F800000]
        self.vacc = [0, 0, 0, 0]; self.vq = 0; self.vq_pending = False
        self.vu_edge = {}; self.vu_ops = 0
        self.vstatus = 0; self._vpst = 0; self.vmac = 0; self.vclip = 0; self._vro = None   # VU0 flags (rule vu_flags); _vro: last rounding's U/O

    # memory
    def _where(self, a, n):
        a &= M32
        t = a >> 28
        if t in (2, 3): a &= 0x0FFFFFFF
        elif t >= 8: a &= 0x1FFFFFFF
        if a + n <= RAM_SIZE:
            if a < 0x80000: raise Fault('kernel memory 0x%X' % a)
            return self.ram, a
        if EXT_BASE <= a and a + n <= EXT_BASE + EXT_SIZE: return self.ext, a - EXT_BASE
        if SPR_BASE <= a and a + n <= SPR_BASE + SPR_SIZE: return self.spr, a - SPR_BASE
        if 0x10000000 <= a < 0x10010000 or 0x11000000 <= a < 0x11010000 or 0x12000000 <= a < 0x12002000:
            raise Hardware('hardware register 0x%08X' % a)     # EE registers, VU memory, GS privileged
        raise Fault('bad address 0x%08X' % a)

    def _is_mmio(self, a):
        if self.mmio is None or self.lib_entry: return False
        p = phys(a)
        return MMIO_LO <= p < MMIO_HI or (self.mmio.get('clock') and CLOCK_LO <= p < CLOCK_HI)

    def _count_read(self):
        """COP0 Count in clock-input mode: the k-th read returns seq[COUNT_KEY][k], then 0, like an EE register read"""
        mm = self.mmio; k = mm['n'].get(COUNT_KEY, 0); mm['n'][COUNT_KEY] = k + 1
        sq_ = mm['seq'].get(COUNT_KEY)
        return sq_[k] & M32 if sq_ and k < len(sq_) else 0

    def rd(self, a, n):
        if a & (n - 1) and n > 1: raise Fault('unaligned %d-byte read at 0x%08X' % (n, a & M32))
        if self._is_mmio(a):
            p = phys(a); mm = self.mmio; k = mm['n'].get(p, 0); mm['n'][p] = k + 1
            if self.reads is not None: self.reads.update(range(a & M32, (a & M32) + n))
            if self.fn_reads is not None and self.fn_range[0] <= self.cur_pc < self.fn_range[1]: self.fn_reads.update(range(a & M32, (a & M32) + n))
            sq_ = mm['seq'].get(p)
            if sq_ and k < len(sq_): return sq_[k] & ((1 << (8 * n)) - 1)
            return sum(mm['base'].get(p + i, 0) << (8 * i) for i in range(n))
        m, o = self._where(a, n)
        if self.reads is not None:
            base = (a & M32); self.reads.update(range(base, base + n))
        if self.stack_win is not None:
            b0 = a & M32
            if self.stack_win[0] <= b0 < self.stack_win[1] and not all(x in self.stack_written for x in range(b0, b0 + n)):
                if not self.uninit: self.uninit = b0; self.uninit_pc = self.cur_pc
        if self.fn_reads is not None and self.fn_range[0] <= self.cur_pc < self.fn_range[1]:
            base = (a & M32); self.fn_reads.update(range(base, base + n))
        return int.from_bytes(m[o:o + n], 'little')

    def wr(self, a, n, v):
        if a & (n - 1) and n > 1: raise Fault('unaligned %d-byte write at 0x%08X' % (n, a & M32))
        if self._is_mmio(a):
            v &= (1 << (8 * n)) - 1; lo_, hi_ = self.mmio['stack']
            # a stack address written to a register (a packet on the stack) is 'stack': the two frames differ in layout
            self.mmio['log'].append((phys(a), n, 'stack' if n == 4 and lo_ <= v < hi_ else v)); return
        m, o = self._where(a, n)
        if self.undo is not None: self.undo.append((m, o, bytes(m[o:o + n]), a & M32))
        if self.stack_win is not None: self.stack_written.update(range(a & M32, (a & M32) + n))
        m[o:o + n] = (v & ((1 << (8 * n)) - 1)).to_bytes(n, 'little')

    # registers
    def g(self, r): return self.gpr[r]
    def s(self, r, v):
        if r: self.gpr[r] = v & M64

    def call(self, pc, args=(), fargs=(), sp=0x01FF0000):
        self.gpr[29] = sp; self.gpr[31] = RETURN
        for r, v in zip((4, 5, 6, 7, 8, 9, 10, 11), args): self.gpr[r] = v & M64
        for r, v in zip((12, 13, 14, 15, 16, 17, 18, 19), fargs): self.fpr[r] = v & M32
        self.run(pc)

    def run(self, pc):
        cache = self.cache; dec = self.decode
        models = self.models
        while pc != RETURN:
            if pc in models:
                name, fm = models[pc]; self.models_used.add(name); fm(self)
                pc = self.gpr[31] & M32
                if self.libmap is not None and not (0x100000 <= pc < 0x358400 and self.libmap[(pc - 0x100000) >> 2]): self.lib_entry = 0
                continue
            f = cache.get(pc)
            if f is None:
                if pc & 3 or not any(lo <= pc < hi for lo, hi in self.code_ranges): raise Fault('jump to 0x%X (not code)' % pc)
                f = cache[pc] = dec(pc)
            self.cur_pc = pc
            if self.cmplog is not None and self._cmp_here(pc):
                t = self._cmplog_step(pc, f)
            else:
                t = f()
            self.steps += 1
            if t is None: pc += 4; continue
            if self.steps > self.max_steps: raise Timeout('more than %d instructions' % self.max_steps)
            kind, tgt = t
            if self.cover is not None and kind != 'j':
                if self.cover[0] <= pc < self.cover[1]:
                    c = self.cover[2].setdefault(pc, [0, 0]); c[1 if tgt is not None else 0] += 1
                elif self.ccover is not None and self._cmp_here(pc):   # game-code callees: their directions steer the hints
                    c = self.ccover.setdefault(pc, [0, 0]); c[1 if tgt is not None else 0] += 1
            if tgt is None:                              # branch not taken
                pc += 8 if kind == 'l' else 4            # likely: the delay slot is skipped; otherwise it runs next
                continue
            d = cache.get(pc + 4)
            if d is None: d = cache[pc + 4] = dec(pc + 4)
            self.cur_pc = pc + 4
            if (self._cmplog_step(pc + 4, d) if self.cmplog is not None and self._cmp_here(pc + 4) else d()) is not None: raise Unsupported('branch in a delay slot at 0x%X' % (pc + 4))
            self.steps += 1
            if self.libmap is not None and kind == 'j':  # the library entry point the run is under (opaque calls, mipsdiff)
                t2 = tgt & M32
                new_lib = 0x100000 <= t2 < 0x358400 and self.libmap[(t2 - 0x100000) >> 2]
                if not new_lib: self.lib_entry = 0
                elif not self.lib_entry: self.lib_entry = t2
            pc = tgt & M32

    LOADW = {32: 1, 33: 2, 35: 4, 36: 1, 37: 2, 39: 4, 55: 8}
    def _cmp_here(self, pc):
        """comparison logging here: the function under test, and (with a library map) the game code it calls"""
        if self.cover is not None and self.cover[0] <= pc < self.cover[1]: return True
        return self.libmap is not None and 0x100000 <= pc < 0x358400 and not self.libmap[(pc - 0x100000) >> 2]

    def _cmplog_step(self, pc, f):
        """runs one instruction of the function under test (or a game callee), remembering which address each register was
        loaded from (prov: address, width, value, threshold, switch-range flag, additive offset) and, at a conditional branch
        on such a register, logging (pc, address, width, wanted memory value) in self.cmplog, or (pc, address, width, bound,
        'range', offset) for a switch bound check (every case value below the bound)"""
        m, o = self._where(pc, 4); w = int.from_bytes(m[o:o + 4], 'little')
        op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31
        if op in self.LOADW:
            addr = (self.gpr[rs] + sx16(w & 0xFFFF)) & M32
            t = f()
            if rt: self.prov[rt] = (addr, self.LOADW[op], self.gpr[rt], None, False, 0)
            return t
        g = self.gpr; prov = self.prov
        def valid(r): p = prov.get(r); return p if p and p[2] == g[r] else None
        if op in (10, 11):                              # slti/sltiu on a loaded value: the flag carries (address, threshold)
            p = valid(rs); imm = sx16(w & 0xFFFF)
            t = f()
            if p and rt: prov[rt] = (p[0], p[1], g[rt], imm & M64, op == 11, p[5])   # sltiu: a switch bound check
            return t
        if op == 0 and (w & 63) in (37, 33, 45, 42, 43):  # or/addu/daddu with zero (a move); slt/sltu between registers
            fn_ = w & 63; rd = (w >> 11) & 31
            pa, pb = valid(rs), valid(rt); va, vb = g[rs], g[rt]
            t = f()
            if rd:
                if fn_ in (42, 43):
                    if pa: prov[rd] = (pa[0], pa[1], g[rd], vb & M64, False, pa[5])
                    elif pb: prov[rd] = (pb[0], pb[1], g[rd], va & M64, False, pb[5])
                elif rt == 0 and pa: prov[rd] = (pa[0], pa[1], g[rd]) + tuple(pa[3:])
                elif rs == 0 and pb: prov[rd] = (pb[0], pb[1], g[rd]) + tuple(pb[3:])
            return t
        if op in (12, 9, 25):                           # andi (a zero-extension), addiu/daddiu: the value keeps its source,
            p = valid(rs); imm = sx16(w & 0xFFFF)       # an add moves the offset (memory value = register value - offset)
            t = f()
            if p and rt and p[3] is None: prov[rt] = (p[0], p[1], g[rt], None, False, p[5] + (imm if op != 12 else 0))
            return t
        if op in (4, 5, 20, 21):
            for a_, b_ in ((rs, rt), (rt, rs)):
                p = valid(a_)
                if not p: continue
                if p[3] is not None and p[4]: self.cmplog.append((pc, p[0], p[1], p[3], 'range', p[5]))
                elif p[3] is not None: self.cmplog.append((pc, p[0], p[1], (p[3] - p[5]) & M64))
                else: self.cmplog.append((pc, p[0], p[1], (g[b_] - p[5]) & M64))
        elif op in (6, 7, 22, 23) or (op == 1 and rt in (0, 1, 2, 3)):
            p = valid(rs)
            if p: self.cmplog.append((pc, p[0], p[1], (-p[5]) & M64 if p[3] is None else 0))
        return f()

    # decoding: each instruction becomes a closure; branches return (kind, target or None); kind 'b' ordinary, 'l' likely, 'j' jump
    def decode(self, pc):
        w = self.rd_code(pc)
        op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; rd = (w >> 11) & 31; sa = (w >> 6) & 31; fn = w & 63
        imm = w & 0xFFFF; simm = sx16(imm)
        G = self.gpr; S = self.s
        try:
            if op == 0: return self.special(pc, w, rs, rt, rd, sa, fn)
            if op == 1: return self.regimm(pc, rs, rt, simm)
            if op in (2, 3):
                tgt = (pc + 4) & 0xF0000000 | (w & 0x3FFFFFF) << 2
                if op == 2: return lambda: ('j', tgt)
                def jal():
                    G[31] = pc + 8; return ('j', tgt)
                return jal
            if 4 <= op <= 7 or 20 <= op <= 23:
                kind = 'l' if op >= 20 else 'b'; o = op & 3; tgt = pc + 4 + (simm << 2)
                if o == 0: return lambda: (kind, tgt if G[rs] == G[rt] else None)
                if o == 1: return lambda: (kind, tgt if G[rs] != G[rt] else None)
                if o == 2: return lambda: (kind, tgt if i64(G[rs]) <= 0 else None)
                return lambda: (kind, tgt if i64(G[rs]) > 0 else None)
            if op == 8 or op == 9:
                def addiu(): S(rt, s32(G[rs] + simm))
                return addiu                             # addi's overflow trap: never taken by game code (CW emits addiu)
            if op == 10: return lambda: S(rt, 1 if i64(G[rs]) < simm else 0)
            if op == 11: return lambda: S(rt, 1 if G[rs] < (simm & M64) else 0)
            if op == 12: return lambda: S(rt, G[rs] & imm)
            if op == 13: return lambda: S(rt, G[rs] | imm)
            if op == 14: return lambda: S(rt, G[rs] ^ imm)
            if op == 15: return lambda: S(rt, s32(imm << 16))
            if op == 16: return self.cop0(pc, w, rs, rt, rd, fn)
            if op == 17: return self.cop1(pc, w, rs, rt, rd, sa, fn, simm)
            if op == 18: return self._vu(self.cop2(pc, w))
            if op == 24 or op == 25: return lambda: S(rt, G[rs] + simm)
            if op == 28: return self.mmi(pc, w, rs, rt, rd, sa, fn)
            return self.loadstore(pc, w, op, rs, rt, simm)
        except (Unsupported, Hardware) as e:
            err = e
            def bad(): raise err
            return bad

    def rd_code(self, pc):
        m, o = self._where(pc, 4)
        return int.from_bytes(m[o:o + 4], 'little')

    def special(self, pc, w, rs, rt, rd, sa, fn):
        G = self.gpr; S = self.s
        if fn == 0: return lambda: S(rd, s32(G[rt] << sa))
        if fn == 2: return lambda: S(rd, s32((G[rt] & M32) >> sa))
        if fn == 3: return lambda: S(rd, s32(i32(G[rt]) >> sa))
        if fn == 4: return lambda: S(rd, s32(G[rt] << (G[rs] & 31)))
        if fn == 6: return lambda: S(rd, s32((G[rt] & M32) >> (G[rs] & 31)))
        if fn == 7: return lambda: S(rd, s32(i32(G[rt]) >> (G[rs] & 31)))
        if fn == 8: return lambda: ('j', G[rs])
        if fn == 9:
            def jalr():
                t = G[rs]; S(rd, pc + 8); return ('j', t)
            return jalr
        if fn == 10:
            def movz():
                if G[rt] == 0: S(rd, G[rs])
            return movz
        if fn == 11:
            def movn():
                if G[rt] != 0: S(rd, G[rs])
            return movn
        if fn == 12:
            def syscall():
                n = self.gpr[3] & M32
                if n in self.syscalls:
                    name, f = self.syscalls[n]; self.models_used.add(name); f(self); return None
                raise Hardware('syscall %d at 0x%X' % (n, pc))
            return syscall
        if fn == 13:                                    # break: a trap (division-by-zero checks): the run faults
            def brk(): raise Fault('break at 0x%X' % pc)
            return brk
        if fn == 15: return lambda: None
        if fn == 16: return lambda: S(rd, self.hi)
        if fn == 17:
            def mthi(): self.hi = G[rs]
            return mthi
        if fn == 18: return lambda: S(rd, self.lo)
        if fn == 19:
            def mtlo(): self.lo = G[rs]
            return mtlo
        if fn == 20: return lambda: S(rd, G[rt] << (G[rs] & 63))
        if fn == 22: return lambda: S(rd, G[rt] >> (G[rs] & 63))
        if fn == 23: return lambda: S(rd, i64(G[rt]) >> (G[rs] & 63))
        if fn in (24, 25):
            sign = fn == 24
            def mult():
                a, b = (i32(G[rs]), i32(G[rt])) if sign else (G[rs] & M32, G[rt] & M32)
                p = a * b; self.lo = s32(p); self.hi = s32(p >> 32); S(rd, self.lo)
            return mult
        if fn in (26, 27):
            sign = fn == 26
            def div():
                self.lo, self.hi = divide(G[rs], G[rt], sign)
            return div
        if fn in (32, 33): return lambda: S(rd, s32(G[rs] + G[rt]))
        if fn in (34, 35): return lambda: S(rd, s32(G[rs] - G[rt]))
        if fn == 36: return lambda: S(rd, G[rs] & G[rt])
        if fn == 37: return lambda: S(rd, G[rs] | G[rt])
        if fn == 38: return lambda: S(rd, G[rs] ^ G[rt])
        if fn == 39: return lambda: S(rd, ~(G[rs] | G[rt]))
        if fn == 40: return lambda: S(rd, self.sa)
        if fn == 41:
            def mtsa(): self.sa = G[rs] & 0xF
            return mtsa
        if fn == 42: return lambda: S(rd, 1 if i64(G[rs]) < i64(G[rt]) else 0)
        if fn == 43: return lambda: S(rd, 1 if G[rs] < G[rt] else 0)
        if fn in (44, 45): return lambda: S(rd, G[rs] + G[rt])
        if fn in (46, 47): return lambda: S(rd, G[rs] - G[rt])
        if fn == 56: return lambda: S(rd, G[rt] << sa)
        if fn == 58: return lambda: S(rd, G[rt] >> sa)
        if fn == 59: return lambda: S(rd, i64(G[rt]) >> sa)
        if fn == 60: return lambda: S(rd, G[rt] << (sa + 32))
        if fn == 62: return lambda: S(rd, G[rt] >> (sa + 32))
        if fn == 63: return lambda: S(rd, i64(G[rt]) >> (sa + 32))
        raise Unsupported('SPECIAL function %d (0x%08X) at 0x%X' % (fn, w, pc))

    def regimm(self, pc, rs, rt, simm):
        G = self.gpr; tgt = pc + 4 + (simm << 2)
        kind = 'l' if rt in (2, 3, 18, 19) else 'b'
        if rt in (0, 2): return lambda: (kind, tgt if i64(G[rs]) < 0 else None)
        if rt in (1, 3): return lambda: (kind, tgt if i64(G[rs]) >= 0 else None)
        if rt in (16, 17, 18, 19):
            lt = rt in (16, 18)
            def bal():
                c = i64(G[rs]) < 0 if lt else i64(G[rs]) >= 0
                G[31] = pc + 8
                return (kind, tgt if c else None)
            return bal
        raise Unsupported('REGIMM %d at 0x%X' % (rt, pc))

    def loadstore(self, pc, w, op, rs, rt, simm):
        G = self.gpr; S = self.s; R = self.rd; W = self.wr; F = self.fpr
        def ea(): return (G[rs] + simm) & M32
        if op == 32: return lambda: S(rt, (lambda v: v - 0x100 if v & 0x80 else v)(R(ea(), 1)))
        if op == 33: return lambda: S(rt, (lambda v: v - 0x10000 if v & 0x8000 else v)(R(ea(), 2)))
        if op == 35: return lambda: S(rt, s32(R(ea(), 4)))
        if op == 36: return lambda: S(rt, R(ea(), 1))
        if op == 37: return lambda: S(rt, R(ea(), 2))
        if op == 39: return lambda: S(rt, R(ea(), 4))
        if op == 55: return lambda: S(rt, R(ea(), 8))
        if op == 40: return lambda: W(ea(), 1, G[rt])
        if op == 41: return lambda: W(ea(), 2, G[rt])
        if op == 43: return lambda: W(ea(), 4, G[rt])
        if op == 63: return lambda: W(ea(), 8, G[rt])
        if op == 30:
            def lq():
                a = ea() & ~15; v = R(a, 16)
                if rt: G[rt] = v & M64; self.gprh[rt] = v >> 64
            return lq
        if op == 31:
            def sq():
                a = ea() & ~15; W(a, 16, G[rt] | self.gprh[rt] << 64)
            return sq
        if op == 49:
            def lwc1(): F[rt] = R(ea(), 4)
            return lwc1
        if op == 57: return lambda: W(ea(), 4, F[rt])
        if op in (47, 51): return lambda: None         # cache, pref
        if op in (34, 38, 42, 46, 26, 27, 44, 45):     # unaligned pieces: lwl lwr swl swr ldl ldr sdl sdr
            return self.unaligned(op, rt, ea)
        if op == 54:                                    # lqc2: 16 bytes, the low 4 address bits ignored (as lq)
            def lqc2():
                v = R(ea() & ~15, 16)
                if rt: self.vf[rt] = [(v >> (32 * i)) & M32 for i in range(4)]
            return self._vu(lqc2)
        if op == 62:
            def sqc2():
                W(ea() & ~15, 16, sum(x << (32 * i) for i, x in enumerate(self.vf[rt])))
            return self._vu(sqc2)
        raise Unsupported('opcode %d (0x%08X) at 0x%X' % (op, w, pc))

    def unaligned(self, op, rt, ea):
        G = self.gpr; S = self.s
        n = 8 if op in (26, 27, 44, 45) else 4
        left = op in (34, 42, 26, 44)
        def f():
            a = ea(); base = a & ~(n - 1); k = a & (n - 1)
            mem = self.rd(base, n); r = G[rt] & ((1 << (8 * n)) - 1)
            mask = (1 << (8 * n)) - 1
            if op in (34, 26):                           # lwl/ldl: high bytes of the register from memory up to a
                sh = 8 * (n - 1 - k); v = (r & ((1 << sh) - 1)) | ((mem << sh) & mask)
            elif op in (38, 27):                         # lwr/ldr: low bytes from memory from a
                sh = 8 * k; v = (r & ~(mask >> sh) & mask) | (mem >> sh)
            elif op in (42, 44):                         # swl/sdl
                sh = 8 * (n - 1 - k); v = (mem & ~(mask >> sh) & mask) | (r >> sh)
                self.wr(base, n, v); return
            else:                                        # swr/sdr
                sh = 8 * k; v = (mem & ((1 << sh) - 1)) | ((r << sh) & mask)
                self.wr(base, n, v); return
            if n == 4:
                if op == 38 and k != 0: S(rt, (G[rt] & ~M32) | (v & M32))   # lwr with k > 0 keeps the upper word
                else: S(rt, s32(v))
            else: S(rt, v)
        return f

    def mmi(self, pc, w, rs, rt, rd, sa, fn):
        G = self.gpr; H = self.gprh; S = self.s
        def q(r): return G[r] | H[r] << 64
        def setq(r, v):
            if r: G[r] = v & M64; H[r] = (v >> 64) & M64
        def lanes(v, bits): m = (1 << bits) - 1; return [(v >> (i * bits)) & m for i in range(128 // bits)]
        def pack(ls, bits): m = (1 << bits) - 1; return sum((x & m) << (i * bits) for i, x in enumerate(ls))
        if fn in (0, 1, 32, 33):                        # madd maddu madd1 maddu1
            sign = fn in (0, 32); p1 = fn >= 32
            def madd():
                a, b = (i32(G[rs]), i32(G[rt])) if sign else (G[rs] & M32, G[rt] & M32)
                lo, hi = (self.lo1, self.hi1) if p1 else (self.lo, self.hi)
                acc = ((hi & M32) << 32 | (lo & M32)) + a * b
                lo, hi = s32(acc), s32(acc >> 32)
                if p1: self.lo1, self.hi1 = lo, hi
                else: self.lo, self.hi = lo, hi
                S(rd, lo)
            return madd
        if fn == 16: return lambda: S(rd, self.hi1)
        if fn == 18: return lambda: S(rd, self.lo1)
        if fn == 17:
            def mthi1(): self.hi1 = G[rs]
            return mthi1
        if fn == 19:
            def mtlo1(): self.lo1 = G[rs]
            return mtlo1
        if fn in (24, 25):
            sign = fn == 24
            def mult1():
                a, b = (i32(G[rs]), i32(G[rt])) if sign else (G[rs] & M32, G[rt] & M32)
                p = a * b; self.lo1 = s32(p); self.hi1 = s32(p >> 32); S(rd, self.lo1)
            return mult1
        if fn in (26, 27):
            sign = fn == 26
            def div1(): self.lo1, self.hi1 = divide(G[rs], G[rt], sign)
            return div1
        if fn == 4:
            def plzcw():
                r = []
                for x in (G[rs] & M32, G[rs] >> 32):
                    b = x >> 31; n = 0
                    for i in range(30, -1, -1):
                        if (x >> i) & 1 != b: break
                        n += 1
                    r.append(n)
                S(rd, r[0] | r[1] << 32)
            return plzcw
        if fn in (52, 54, 55, 60, 62, 63):              # psllh psrlh psrah psllw psrlw psraw
            bits = 16 if fn < 60 else 32; kind = fn & 3
            def pshift():
                ls = lanes(q(rt), bits); m = (1 << bits) - 1
                if kind == 0: ls = [(x << sa) & m for x in ls]
                elif kind == 2: ls = [x >> sa for x in ls]
                else: ls = [((x - (1 << bits) if x >> (bits - 1) else x) >> sa) & m for x in ls]
                setq(rd, pack(ls, bits))
            return pshift
        sub = (w >> 6) & 31
        if fn == 48 and sub in (0, 1, 3):              # pmfhl.lw / .uw / .lh
            def pmfhl():
                lo, hi = lanes(self.lo | self.lo1 << 64, 32), lanes(self.hi | self.hi1 << 64, 32)
                if sub == 0: setq(rd, pack([lo[0], hi[0], lo[2], hi[2]], 32))
                elif sub == 1: setq(rd, pack([lo[1], hi[1], lo[3], hi[3]], 32))
                else:
                    l16, h16 = lanes(self.lo | self.lo1 << 64, 16), lanes(self.hi | self.hi1 << 64, 16)
                    setq(rd, pack([l16[0], l16[2], h16[0], h16[2], l16[4], l16[6], h16[4], h16[6]], 16))
            return pmfhl
        def lanewise(bits, f):
            def g(): setq(rd, pack([f(a, b) for a, b in zip(lanes(q(rs), bits), lanes(q(rt), bits))], bits))
            return g
        if fn == 8:                                     # MMI0
            if sub == 0: return lanewise(32, lambda a, b: a + b)
            if sub == 1: return lanewise(32, lambda a, b: a - b)
            if sub == 4: return lanewise(16, lambda a, b: a + b)
            if sub == 5: return lanewise(16, lambda a, b: a - b)
            if sub == 8: return lanewise(8, lambda a, b: a + b)
            if sub == 9: return lanewise(8, lambda a, b: a - b)
            if sub == 18:                               # pextlw
                return lambda: setq(rd, (G[rt] & M32) | (G[rs] & M32) << 32 | (G[rt] >> 32) << 64 | (G[rs] >> 32) << 96)
            if sub == 19:                               # ppacw
                return lambda: setq(rd, (G[rt] & M32) | (H[rt] & M32) << 32 | (G[rs] & M32) << 64 | (H[rs] & M32) << 96)
            if sub == 22:                               # pextlh
                def pextlh():
                    a, b = lanes(G[rs], 16)[:4], lanes(G[rt], 16)[:4]
                    setq(rd, pack([x for p in zip(b, a) for x in p], 16))
                return pextlh
            if sub == 26:                               # pextlb
                def pextlb():
                    a, b = lanes(G[rs], 8)[:8], lanes(G[rt], 8)[:8]
                    setq(rd, pack([x for p in zip(b, a) for x in p], 8))
                return pextlb
            if sub == 23:                               # ppach
                return lambda: setq(rd, pack(lanes(q(rt), 16)[0::2] + lanes(q(rs), 16)[0::2], 16))
            if sub == 27:                               # ppacb
                return lambda: setq(rd, pack(lanes(q(rt), 8)[0::2] + lanes(q(rs), 8)[0::2], 8))
        if fn == 40:                                    # MMI1
            if sub == 18:                               # pextuw
                return lambda: setq(rd, (H[rt] & M32) | (H[rs] & M32) << 32 | (H[rt] >> 32) << 64 | (H[rs] >> 32) << 96)
            if sub == 16: return lanewise(32, lambda a, b: min(a + b, M32))
            if sub == 20: return lanewise(16, lambda a, b: min(a + b, 0xFFFF))          # padduh (unsigned saturating)
            if sub == 24: return lanewise(8, lambda a, b: min(a + b, 0xFF))              # paddub
        if fn == 9:                                     # MMI2
            if sub == 8: return lambda: setq(rd, self.hi | self.hi1 << 64)
            if sub == 9: return lambda: setq(rd, self.lo | self.lo1 << 64)
            if sub == 14: return lambda: setq(rd, G[rt] | G[rs] << 64)      # pcpyld
            if sub == 18: return lambda: setq(rd, q(rs) & q(rt))
            if sub == 19: return lambda: setq(rd, q(rs) ^ q(rt))
            if sub == 30:                               # pexew
                def pexew():
                    l = lanes(q(rt), 32); setq(rd, pack([l[2], l[1], l[0], l[3]], 32))
                return pexew
        if fn == 41:                                    # MMI3
            if sub == 8:
                def pmthi(): self.hi = G[rs]; self.hi1 = H[rs]
                return pmthi
            if sub == 9:
                def pmtlo(): self.lo = G[rs]; self.lo1 = H[rs]
                return pmtlo
            if sub == 14: return lambda: setq(rd, H[rs] | H[rt] << 64)      # pcpyud: rd.lo = rs.hi, rd.hi = rt.hi
            if sub == 18: return lambda: setq(rd, q(rs) | q(rt))
            if sub == 19: return lambda: setq(rd, ~(q(rs) | q(rt)))
            if sub == 27:                               # pcpyh
                def pcpyh():
                    a, b = G[rt] & 0xFFFF, H[rt] & 0xFFFF
                    setq(rd, pack([a] * 4 + [b] * 4, 16))
                return pcpyh
            if sub == 30:                               # pexcw
                def pexcw():
                    l = lanes(q(rt), 32); setq(rd, pack([l[0], l[2], l[1], l[3]], 32))
                return pexcw
        raise Unsupported('MMI function %d/%d (0x%08X) at 0x%X' % (fn, sub, w, pc))

    def cop1(self, pc, w, rs, rt, rd, sa, fn, simm):
        G = self.gpr; S = self.s; F = self.fpr
        ft, fs, fd = rt, rd, sa
        if rs == 0: return lambda: S(rt, s32(F[fs]))
        if rs == 4:
            def mtc1(): F[fs] = G[rt] & M32
            return mtc1
        # cfc1: FCR31 bits 24 and 0 read as 1 whatever ctc1 wrote (hardware run 2026-12-28); its flag bits are not modelled
        if rs == 2: return lambda: (self._edge('fcr31_flags') if fs == 31 else None, S(rt, s32(self.fcc << 23 | 0x01000001) if fs == 31 else (0x2E30 if fs == 0 else 0)))[1]
        if rs == 6:
            def ctc1():
                if fs == 31: self.fcc = (G[rt] >> 23) & 1
            return ctc1
        if rs == 8:
            tgt = pc + 4 + (simm << 2); kind = 'l' if rt & 2 else 'b'; want = rt & 1
            return lambda: (kind, tgt if self.fcc == want else None)
        if rs == 20 and fn == 32: return self.fop(lambda: q2f(Fraction(i32(F[fs]))), fd)   # cvt.s.w
        if rs != 16: raise Unsupported('COP1 0x%08X at 0x%X' % (w, pc))
        Q = lambda r: f2q(F[r])
        if fn == 0: return self.fop(lambda: fadd(F[fs], F[ft]), fd)
        if fn == 1: return self.fop(lambda: fadd(F[fs], F[ft], True), fd)
        if fn == 2:
            def fmul():
                t = _table()
                r = t.lookup_mul(F[fs], F[ft]) if t else None
                if r is not None: self._edge('hw_table'); return r
                rl = _rolls()
                r = rl.lookup(F[fs], F[ft]) if rl else None
                if r is not None: self._edge('hw_roll'); return r
                self._mulchk(F[fs], F[ft]); return q2f(Q(fs) * Q(ft), (F[fs] ^ F[ft]) >> 31)
            return self.fop(fmul, fd)
        if fn == 3:
            def fdiv():
                t = _table()
                r = t.lookup_div(F[fs], F[ft]) if t else None
                if r is not None: self._edge('hw_table'); return r
                a, b = Q(fs), Q(ft); neg = (F[fs] ^ F[ft]) >> 31
                if b == 0: return (0x80000000 if neg else 0) | FLT_MAX   # x/0 and 0/0: +-FLT_MAX (sign of the xor)
                return self._divchk(a / b, q2f(a / b, neg))
            return self.fop(fdiv, fd)
        if fn == 4: return self.fop(lambda: self._sqrtchk(F[ft], fsqrt(F[ft])), fd)
        if fn == 5: return self.fop(lambda: F[fs] & 0x7FFFFFFF, fd)
        if fn == 6: return self.fop(lambda: F[fs], fd)
        if fn == 7: return self.fop(lambda: F[fs] ^ 0x80000000, fd)
        if fn == 22:                                    # rsqrt.s fd = fs / sqrt(ft)
            def rsqrt():
                r = f2q(self._sqrtchk(F[ft], fsqrt(F[ft])))
                if r == 0: return ((F[fs] >> 31) << 31) | FLT_MAX
                return self._divchk(Q(fs) / r, q2f(Q(fs) / r, F[fs] >> 31))
            return self.fop(rsqrt, fd)
        if fn in (24, 25, 26, 28, 29, 30, 31):           # adda suba mula madd msub madda msuba
            def accop():
                a, b = Q(fs), Q(ft)
                if fn not in (24, 25): self._mulchk(F[fs], F[ft])
                if fn == 24: self.acc = fadd(F[fs], F[ft]); return None
                if fn == 25: self.acc = fadd(F[fs], F[ft], True); return None
                if fn == 26: self.acc = q2f(a * b, (F[fs] ^ F[ft]) >> 31); return None
                p = q2f(a * b, (F[fs] ^ F[ft]) >> 31)
                # a product that overflows saturates the result with its own sign, whatever ACC holds (hardware run 2026-12-28)
                if (p & 0x7FFFFFFF) == FLT_MAX and abs(a * b) >= OVF: r = p if fn in (28, 30) else p ^ 0x80000000
                else: r = fadd(self.acc, p, fn not in (28, 30))
                if fn in (30, 31): self.acc = r; return None
                return r
            def g():
                r = accop()
                if r is not None: F[fd] = r
            return g
        if fn == 36:                                    # cvt.w.s: truncate, saturate
            def cvtw():
                v = Q(fs); n = math.trunc(v)
                return (0x7FFFFFFF if n > 0x7FFFFFFF else 0x80000000 if n < -0x80000000 else n & M32)
            return self.fop(cvtw, fd)
        if fn == 40: return self.fop(lambda: F[fs] if fkey(F[fs]) >= fkey(F[ft]) else F[ft], fd)   # max.s: raw-bit order (fkey)
        if fn == 41: return self.fop(lambda: F[fs] if fkey(F[fs]) <= fkey(F[ft]) else F[ft], fd)   # min.s
        if fn in (48, 50, 52, 54):
            def cmp():
                a, b = Q(fs), Q(ft)
                self.fcc = int(False if fn == 48 else a == b if fn == 50 else a < b if fn == 52 else a <= b)
            return cmp
        raise Unsupported('COP1.S function %d (0x%08X) at 0x%X' % (fn, w, pc))

    def fop(self, f, fd):
        F = self.fpr
        def g(): F[fd] = f()
        return g

    def cop0(self, pc, w, rs, rt, rd, fn):
        """only the interrupt guard is modelled: Status (12) read/write and DI/EI, which change no data in a single-threaded run.
        Count (9, the clock) and every other COP0 register or operation is hardware."""
        if rs == 0 and rd == 12: return lambda: self.s(rt, s32(self.status))
        if rs == 0 and rd == 9:                       # MFC0 Count: an input in clock-input mode (game code only), else hardware
            def count():
                if self.mmio is None or not self.mmio.get('clock') or self.lib_entry:
                    raise Hardware('COP0 instruction 0x%08X at 0x%X' % (w, pc))
                self.s(rt, s32(self._count_read()))
            return count
        if rs == 4 and rd == 12:
            def mtc0():
                self.status = self.gpr[rt] & M32
            return mtc0
        if rs == 16 and fn in (0x38, 0x39):
            def eidi():
                self.status = self.status | 0x10000 if fn == 0x38 else self.status & ~0x10000
            return eidi
        raise Hardware('COP0 instruction 0x%08X at 0x%X' % (w, pc))

    # ---- VU0 macro mode (COP2) --------------------------------------------------------------------------------------------
    # Scope: what the 9 libvu0 functions of the menu backdrop and their callee 0x103D18 use (docs/PORT.md 'VU0 macro mode'):
    # lqc2/sqc2, qmtc2/qmfc2, VADD/VSUB/VMUL/VMADD/VMSUB in their plain, broadcast (bc) and Q forms and the accumulator (A)
    # forms, VMOVE, VMR32, VSQRT, VWAITQ, VNOP. Everything else (I forms, DIV/RSQRT, FTOI/ITOF, MAX/MINI, ABS, CLIP, integer
    # ops, cfc2/ctc2 and the MAC/status/clip flags, VCALLMS, bc2) raises Unsupported. Every rule carries its source in VU_EDGE.
    def _edge(self, k): self.vu_edge[k] = self.vu_edge.get(k, 0) + 1

    def _vu(self, f):
        def g():
            self.vu_ops += 1; return f()
        return g

    def _vin(self, b):
        """operand bits -> exact value: exponent 255 ordinary, denormal as zero (the EE FPU's documented rules, assumed for VU)"""
        e = (b >> 23) & 0xFF
        if e == 0xFF: self._edge('exp255_in')
        elif e == 0 and b & 0x7FFFFF: self._edge('denormal_in')
        return f2q(b)

    def _vround(self, q, neg):
        """exact value -> bits: round toward zero, overflow saturated at +-0x7FFFFFFF, tiny results flushed to signed zero"""
        self._vro = None
        if q == 0: return 0x80000000 if neg else 0
        sign = 0x80000000 if q < 0 else 0
        v = -q if q < 0 else q
        n, d = v.numerator, v.denominator
        e = n.bit_length() - d.bit_length()
        if (n << -e if e < 0 else n) < (d << e if e > 0 else d): e -= 1
        if e > 128: self._edge('overflow'); self._vro = 'o'; return sign | FLT_MAX
        if e < -126: self._edge('denormal_out'); self._vro = 'u'; return sign
        if e == 128: self._edge('exp255_out')
        sh = 23 - e
        num, den = (n << sh, d) if sh >= 0 else (n, d << -sh)
        m, r = divmod(num, den)
        if r and (2 * r > den or (2 * r == den and m & 1)): self._edge('rz_ne_rn')   # IEEE round-to-nearest would go up
        return sign | ((e + 127) << 23) | (m & 0x7FFFFF)

    def _vadd(self, a, b, sub):
        qa, qb = self._vin(a), self._vin(b)
        sb = (b >> 31) ^ sub
        if qa and qb:
            ea, eb = (a >> 23) & 0xFF, (b >> 23) & 0xFF
            gap = abs(ea - eb); small = ((b if eb < ea else a) & 0x7FFFFF) | 0x800000
            if gap and small & ((1 << min(gap, 24)) - 1): self._edge('addsub_align')
        r = addq(a, b, sub)                              # the hardware adder (one guard bit): addq
        if r == 0:
            self._edge('zero_sign')
            return self._vround(r, bool(qa == 0 and qb == 0 and a >> 31 and sb))   # IEEE under round toward zero: -0 only for -0 + -0
        return self._vround(r, False)

    def _mulchk(self, a, b):
        """count mul_low: a product the hardware multiplier may give one lower than round toward zero (hardware run 2026-12-28:
        only where the exact product's bits below the result lsb are under 2^-8.5 ulp; never with ft exactly a power of two)"""
        ea, eb = (a >> 23) & 0xFF, (b >> 23) & 0xFF
        if not ea or not eb: return
        mb = (b & 0x7FFFFF) | 0x800000
        if mb == 0x800000: return
        p = ((a & 0x7FFFFF) | 0x800000) * mb; low = p.bit_length() - 24
        if (p & ((1 << low) - 1)) < 1 << (low - 8): self._edge('mul_low')

    def _divchk(self, q, r):
        """count div_round: an inexact quotient (FPU div.s, rsqrt.s): the hardware divider gives round toward zero or one higher"""
        if abs(f2q(r)) != abs(q) and r & 0x7F800000 and (r & 0x7FFFFFFF) != FLT_MAX: self._edge('div_round')
        return r

    def _sqrtchk(self, x, r):
        """count sqrt_round: an inexact root (sqrt.s, rsqrt.s, VSQRT): the hardware gives round toward zero or one higher"""
        if r & 0x7FFFFFFF and f2q(r) ** 2 != abs(f2q(x)): self._edge('sqrt_round')
        return r

    def _vmul(self, a, b):
        self._mulchk(a, b)
        return self._vround(self._vin(a) * self._vin(b), bool((a ^ b) >> 31))

    def _vmadd(self, acc, a, b, sub):
        """ACC +- fs*ft in two roundings: the product is rounded first (PCSX2's interpreter: one float expression, product
        rounded to float before the add; the hardware's order is undocumented)"""
        self._mulchk(a, b)
        pe = self._vin(a) * self._vin(b); neg = bool((a ^ b) >> 31)
        p = self._vround(pe, neg)
        # the product's own Z/S/U/O go into the sticky bits (hardware run v2: a zero product sets ZS under a nonzero result);
        # S is the sign the product is added with (MSUB: negated)
        self._vpst |= (0 if p & 0x7FFFFFFF else 1) | (2 if (p >> 31) ^ sub else 0) | {'u': 4, 'o': 8}.get(self._vro, 0)
        if abs(pe) >= OVF:        # an overflowing product saturates the result with its own sign, whatever ACC holds (hardware run 2026-12-28)
            self._vin(acc); self._vro = 'o'; return p ^ (0x80000000 if sub else 0)
        r = self._vadd(acc, p, sub)
        qa = f2q(acc); fused = q2f(qa - pe if sub else qa + pe)
        if pe and (fused & 0x7FFFFFFF or r & 0x7FFFFFFF) and fused != r: self._edge('madd_fused')
        return r

    def _vflags(self, out, uo):
        """MAC and status after an FMAC op: out[i] the result bits of field i (x y z w) or None outside the dest mask, uo[i] its
        rounding's 'u'/'o'/None. MAC nibbles Z S U O, bit 3 = x .. bit 0 = w; status bits 0-3 Z S U O, sticky 6-9 OR-ed in."""
        mac = 0
        for i, r in enumerate(out):
            if r is None: continue
            b = 3 - i
            if not r & 0x7FFFFFFF: mac |= 1 << b
            if r >> 31: mac |= 1 << (4 + b)
            if uo[i] == 'u': mac |= 1 << (8 + b)
            if uo[i] == 'o': mac |= 1 << (12 + b)
        st = sum(1 << k for k in range(4) if (mac >> (4 * k)) & 15)
        self.vmac = mac; self.vstatus = (self.vstatus & 0xFF0) | st | st << 6

    def cop2(self, pc, w):
        G = self.gpr; H = self.gprh; VF = self.vf
        fmt = (w >> 21) & 31
        if not (w >> 25) & 1:
            rt, rd = (w >> 16) & 31, (w >> 11) & 31
            if fmt == 5:                                # qmtc2 (the interlock bit is timing only)
                def qmtc2():
                    if rd: v = G[rt] & M64 | (H[rt] & M64) << 64; VF[rd] = [(v >> (32 * i)) & M32 for i in range(4)]
                return qmtc2
            if fmt == 1:                                # qmfc2
                def qmfc2():
                    if rt: v = sum(x << (32 * i) for i, x in enumerate(VF[rd])); G[rt] = v & M64; H[rt] = v >> 64
                return qmfc2
            if fmt in (2, 6) and rd in (16, 17, 18):     # cfc2 / ctc2 of the status, MAC or clip flag (rule vu_flags)
                if fmt == 2:
                    def cfc2():
                        self._edge('vu_flags')
                        if rt: G[rt] = s32((self.vstatus, self.vmac, self.vclip)[rd - 16]); H[rt] = H[rt]
                    return cfc2
                def ctc2():
                    self._edge('vu_flags'); v = G[rt] & M32
                    if rd == 16: self.vstatus = (self.vstatus & 0x3F) | (v & 0xFC0)   # only the sticky bits are writable
                    elif rd == 18: self.vclip = v & 0xFFFFFF
                    else: raise Unsupported('ctc2 to the MAC flag (vi17) at 0x%X: read-only' % pc)
                return ctc2
            if fmt == 2 and rd == 22:                   # cfc2 of vi22: the Q register's bits (the hwfloat harness reads Q this way, exactly)
                def cfc2q():
                    if rt: G[rt] = s32(self.vq); H[rt] = H[rt]
                return cfc2q
            raise Unsupported('COP2 move/branch 0x%08X at 0x%X (bc2, VI registers 0-15: not modelled)' % (w, pc))
        dest = [(w >> (24 - i)) & 1 for i in range(4)]       # x y z w
        ft, fs, fd, fn = (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 63
        if fn < 0x3C: idx, acc_dst = fn, False
        else: idx, acc_dst = ((w >> 6) & 31) << 2 | (fn & 3), True
        if acc_dst:
            if idx == 0x2F: return lambda: None                                       # vnop
            if idx in (0x30, 0x31):                                                   # vmove, vmr32: raw bits (PCSX2-reference: no conversion)
                def move():
                    src = VF[fs] if idx == 0x30 else VF[fs][1:] + VF[fs][:1]
                    if ft: VF[ft] = [s_ if m else o for s_, o, m in zip(src, VF[ft], dest)]
                return move
            if idx == 0x39:                                                           # vsqrt Q, ft.ftf
                ftf = (w >> 23) & 3
                def vsqrt():
                    x = VF[ft][ftf]; self._vin(x)
                    self.vstatus &= ~0x30
                    if x >> 31: self._edge('sqrt_negative'); self.vstatus |= 0x410     # I (bit 4) and IS (bit 10), -0 included
                    self.vq = self._sqrtchk(x, fsqrt(x)); self.vq_pending = True
                return vsqrt
            if idx == 0x3B:
                def vwaitq(): self.vq_pending = False
                return vwaitq
            if idx == 0x38:                                                           # vdiv Q, fs.fsf, ft.ftf
                fsf, ftf = (w >> 21) & 3, (w >> 23) & 3
                def vdiv():
                    a, b = VF[fs][fsf], VF[ft][ftf]; self._edge('op_vdiv')
                    qa, qb = self._vin(a), self._vin(b); sign = (a ^ b) & 0x80000000
                    self.vstatus &= ~0x30
                    if qb == 0:
                        self._edge('div_zero'); self.vq = sign | FLT_MAX
                        self.vstatus |= 0x410 if qa == 0 else 0x820          # 0/0: I (bit 4, sticky 10); else D (bit 5, sticky 11)
                    else: self.vq = self._vround(Fraction(qa) / Fraction(qb), bool(sign))
                    self.vq_pending = True
                return vdiv
            if 0x14 <= idx <= 0x17:                                                   # vftoi0/4/12/15 ft, fs (no flags)
                sh = (0, 4, 12, 15)[idx - 0x14]
                def vftoi():
                    self._edge('op_vftoi'); a = VF[fs]; out = []
                    for i in range(4):
                        if not dest[i]: out.append(VF[ft][i]); continue
                        q = self._vin(a[i]) * (1 << sh)
                        n = int(q) if q >= 0 else -int(-q)                    # toward zero
                        out.append((0x7FFFFFFF if n > 0x7FFFFFFF else -0x80000000 if n < -0x80000000 else n) & M32)
                    if ft: VF[ft] = out
                return vftoi
            if idx == 0x3D:                                                           # vmfir ft, is
                if fs != 0: raise Unsupported('VMFIR from vi%d at 0x%X: VI registers not modelled' % (fs, pc))
                def vmfir():
                    self._edge('op_vmfir')
                    if ft: VF[ft] = [0 if m else o for o, m in zip(VF[ft], dest)]
                return vmfir
            if idx == 0x2E:                                                           # vopmula.xyz ACC, fs, ft
                def vopmula():
                    a, b = VF[fs], VF[ft]; self._edge('op_vopm'); out = [None] * 4; uo = [None] * 4
                    for i in range(3):
                        if dest[i]: self.vacc[i] = out[i] = self._vmul(a[(i + 1) % 3], b[(i + 2) % 3]); uo[i] = self._vro
                    self._vflags(out, uo)
                return vopmula
        if not acc_dst and idx == 0x2E:                                              # vopmsub.xyz fd, fs, ft
            def vopmsub():
                a, b = VF[fs], VF[ft]; self._edge('op_vopm'); out = [None] * 4; uo = [None] * 4
                for i in range(3):
                    if dest[i]: out[i] = self._vmadd(self.vacc[i], a[(i + 1) % 3], b[(i + 2) % 3], True); uo[i] = self._vro
                self._vflags(out, uo)
                if fd: VF[fd] = [o if o is not None else x for o, x in zip(out, VF[fd])]
            return vopmsub
        fam = {0: 'add', 1: 'sub', 2: 'madd', 3: 'msub', 6: 'mul'}
        if idx < 0x1C and idx >> 2 in fam: kind, src = fam[idx >> 2], ('bc', idx & 3)
        elif idx in (0x1C, 0x20, 0x21, 0x24, 0x25): kind, src = {0x1C: 'mul', 0x20: 'add', 0x21: 'madd', 0x24: 'sub', 0x25: 'msub'}[idx], ('q', 0)
        elif idx in (0x28, 0x29, 0x2A, 0x2C, 0x2D): kind, src = {0x28: 'add', 0x29: 'madd', 0x2A: 'mul', 0x2C: 'sub', 0x2D: 'msub'}[idx], ('v', 0)
        else: raise Unsupported('COP2 (VU0 macro) %s 0x%02X (0x%08X) at 0x%X: not modelled' % ('special2' if acc_dst else 'special1', idx, w, pc))
        def fmac():
            a = VF[fs]
            if src[0] == 'q':
                if self.vq_pending: raise Unsupported('Q read before VWAITQ at 0x%X (the value depends on timing)' % pc)
                b = [self.vq] * 4
            elif src[0] == 'bc': b = [VF[ft][src[1]]] * 4
            else: b = VF[ft]
            out = []; uo = []; self._vpst = 0
            for i in range(4):
                if not dest[i]: out.append(None); uo.append(None); continue
                if kind == 'mul': out.append(self._vmul(a[i], b[i]))
                elif kind in ('add', 'sub'): out.append(self._vadd(a[i], b[i], kind == 'sub'))
                else: out.append(self._vmadd(self.vacc[i], a[i], b[i], kind == 'msub'))
                uo.append(self._vro)
            self._vflags(out, uo); self.vstatus |= self._vpst << 6
            if acc_dst: self.vacc = [o if o is not None else x for o, x in zip(out, self.vacc)]
            elif fd: VF[fd] = [o if o is not None else x for o, x in zip(out, VF[fd])]
        return fmac


def divide(a, b, sign):
    if sign:
        x, y = i32(a), i32(b)
        if y == 0: return (s32(1 if x < 0 else -1), s32(x))
        if x == -0x80000000 and y == -1: return (s32(x), 0)
        qt = abs(x) // abs(y) * (1 if (x < 0) == (y < 0) else -1)
        return (s32(qt), s32(x - qt * y))
    x, y = a & M32, b & M32
    if y == 0: return (s32(M32), s32(x))
    return (s32(x // y), s32(x % y))
