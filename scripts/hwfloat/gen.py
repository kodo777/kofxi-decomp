#!/usr/bin/env python3
"""Real-hardware float harness, step 1: the case list, the stubs and the game code (docs/PORT.md 'Real-hardware float test harness').

    python3 -I scripts/hwfloat/gen.py OUTDIR            writes OUTDIR/stubs.S, OUTDIR/cases.json (gen pass 1)
    python3 -I scripts/hwfloat/gen.py OUTDIR --pack     after build.sh assembled the stubs: writes OUTDIR/cases.bin and OUTDIR/game.bin
    python3 -I scripts/hwfloat/gen.py OUTDIR --hash     the address scan, then print the case-list hash (stub sources + cases)
    ... [--suite v2|table|roll]                          table: the float-table suite (scripts/mipsdiff/eetable.py's groups;
                                                         build.sh --suite table writes build/hwfloat/table/); roll: the roll
                                                         check (troll_stub, build/hwfloat/roll/)

Every case is a MIPS stub `void stub(u8 *in, u8 *out)` run at STUB_BASE + its offset, with its input block copied to IN_BASE and the
output block (OUT_BASE, prefilled with 0xCD) recorded. The PS2 side does nothing else: no float maths of its own, so the hardware,
PCSX2 and ee.py (compare.py) run the same bytes on the same inputs. Stubs that call game code (the 9 libvu0 functions, the soft
double helpers) need the game's bytes at their original addresses: game.bin holds the ranges below, copied from orig/SLPS_256.60
(sha1 checked) at build time; nothing from the game is committed.

The address scan (scan()) checks every copied range: each j/jal must land inside a copied range, and each lui must be explained
(an address pair whose target is copied, or a constant with its reason). Anything else stops the build.
"""
import hashlib, json, os, random, re, struct, subprocess, sys

ELF = 'orig/SLPS_256.60'
ELF_SHA1 = '5b40279f'                      # prefix, checked against README/CLAUDE.md's
STUB_BASE, IN_BASE, OUT_BASE = 0x01800000, 0x01810000, 0x01820000
IN_MAX = OUT_MAX = 0x10000
OBJDUMP = 'tools/ps2dev/ee/bin/mips64r5900el-ps2-elf-objdump'

# game ranges copied to their original addresses (end exclusive)
RANGES = [
    (0x103418, 0x104070, 'libvu0: MulMatrix .. RotMatrixY, sin/cos helper 0x103D18'),
    (0x116EA0, 0x116F08, 'DI/EI helpers called by every libvu0 function'),
    (0x1215E8, 0x123140, 'soft double (gcc fp-bit shape): fptodp 0x1224C0, dpdiv 0x122C28, dptofp 0x123048 and their pack/unpack'),
    (0x3584A0, 0x3584B0, 'sin/cos polynomial coefficients loaded by 0x103D18 (lqc2 0(t0), one quadword)'),
    (0x3DB630, 0x3DB730, 'count-leading-zeros byte table of the soft double (lbu after lui 0x3E / addiu -18896)'),
    (0x3DB730, 0x3DB750, "fp-bit's NaN result record (__thenan_df shape: class, sign, exp, 64-bit fraction; all zero) returned by\n"
                         "     0x122730 / 0x122CC8 (lui 0x3E / addiu v0 -18640)"),
]
# lui values in the copied code that are not addresses, with why (address scan)
LUI_CONST = {
    0x3FC9: 'float pi/2 (lui/ori 0x3FC90FDB, mtc1)',
    0x0001: 'Status EIE bit 0x10000 (DI/EI helpers)',
    0x007F: 'soft-double mask', 0x807F: 'soft-double mask', 0x7FFF: 'soft-double mask', 0x3FFF: 'soft-double mask',
    0x4000: 'soft-double constant', 0x8000: 'soft-double sign bit', 0x00FF: 'soft-double mask', 0xFF80: 'soft-double mask',
}

# lui sites whose register is overwritten before any use (dead), checked by hand 2026-12-28
LUI_DEAD = {0x122A68: 'lui t7 then lw t7, 4(a0): dead', 0x122A9C: 'lui t7 then lw t7, 4(a0): dead'}

def die(m): sys.stderr.write('gen.py: %s\n' % m); sys.exit(2)

def elf_image():
    e = open(ELF, 'rb').read()
    h = hashlib.sha1(e).hexdigest()
    if not h.startswith(ELF_SHA1): die('%s sha1 %s, expected %s...' % (ELF, h, ELF_SHA1))
    phoff, phnum = struct.unpack_from('<I', e, 28)[0], struct.unpack_from('<H', e, 44)[0]
    segs = [struct.unpack_from('<8I', e, phoff + 32 * i) for i in range(phnum)]
    def read(a, n):
        for t, off, va, pa, fs, ms, fl, al in segs:
            if t == 1 and va <= a and a + n <= va + fs: return e[off + a - va: off + a - va + n]
        die('0x%X+%d not in a loaded segment' % (a, n))
    return h, read

# ---------------------------------------------------------------- address scan
def scan():
    covered = lambda a: any(lo <= a < hi for lo, hi, _ in RANGES)
    bad, notes = [], []
    for lo, hi, _ in RANGES:
        if lo >= 0x358400: continue                 # data ranges
        out = subprocess.run([OBJDUMP, '-d', '-M', 'no-aliases', '--start-address=0x%x' % lo, '--stop-address=0x%x' % hi, ELF],
                             capture_output=True, text=True, check=True).stdout
        ins = []
        for l in out.splitlines():
            m = re.match(r'\s+([0-9a-f]+):\s+[0-9a-f]{8}\s+(\S+)\s*(.*)', l)
            if m: ins.append((int(m.group(1), 16), m.group(2), m.group(3)))
        for i, (pc, op, args) in enumerate(ins):
            if op in ('j', 'jal'):
                t = int(args.split()[-1], 16)
                if not covered(t): bad.append('0x%X %s 0x%X: target not copied' % (pc, op, t))
            elif op == 'lui':
                reg, imm = [x.strip() for x in args.split(',')]; imm = int(imm, 16)
                lo16 = None
                for pc2, op2, a2 in ins[i + 1:i + 6]:      # the pairing addiu/ori/load on the same register
                    m = re.match(r'(\w+),(\w+),(-?\w+)$', a2.replace(' ', ''))
                    if op2 in ('addiu', 'ori') and m and m.group(2) == reg:
                        v = int(m.group(3), 0); lo16 = (imm << 16) + v if op2 == 'addiu' else (imm << 16) | v; break
                if pc in LUI_DEAD: notes.append('0x%X lui 0x%X: %s' % (pc, imm, LUI_DEAD[pc])); continue
                if imm in LUI_CONST: notes.append('0x%X lui 0x%X: %s' % (pc, imm, LUI_CONST[imm])); continue
                if lo16 is not None and covered(lo16): notes.append('0x%X lui 0x%X: address 0x%X (copied)' % (pc, imm, lo16)); continue
                bad.append('0x%X lui 0x%X (pair %s): unexplained' % (pc, imm, hex(lo16) if lo16 is not None else '-'))
    return bad, notes

# ---------------------------------------------------------------- values
F = lambda x: struct.unpack('<I', struct.pack('<f', x))[0]
EDGE = [0x00000000, 0x80000000, F(1.0), F(-1.0), F(1.5), F(3.0), F(1 / 3), F(-0.1), F(1e-30), F(1e30),
        0x00000001, 0x807FFFFF,               # denormals
        0x00800000, 0x80800000, 0x00800001,   # smallest normals
        0x7F7FFFFF, 0xFF7FFFFF, 0x7F000000,   # IEEE max, 2^127
        0x7F800000, 0xFF800000, 0x7FFFFFFF, 0xFFFFFFFF, 0x7FC00000,   # exponent 255 (IEEE Inf/NaN patterns)
        0x3F800001, 0x33800000, 0x4B000000, 0x4B7FFFFF, 0xCB000001]   # 1+ulp, 2^-24, 2^23, 2^24-1, -(2^23+1)
INTS = [0, 1, -1, 2**31 - 1, -2**31, 0x00FFFFFF, 0x01000001, -0x01000001, 12345678, -7, 0x7FFFFF80, 16, 4096, 32768]

def rnd_float(r, lo=-20, hi=20):
    """random normal float with exponent in [lo, hi], random sign and mantissa"""
    return (r.getrandbits(1) << 31) | ((127 + r.randint(lo, hi)) << 23) | r.getrandbits(23)

def vec(*l): return struct.pack('<4I', *[x & 0xFFFFFFFF for x in l])
def chunks(l, n): return [l[i:i + n] for i in range(0, len(l), n)]

# ---------------------------------------------------------------- stubs
PRO_CALL = '''	addiu $29, $29, -64
	sd $31, 0($29)
	sq $16, 16($29)
	sq $17, 32($29)
	sq $18, 48($29)
	move $16, $4
	move $17, $5
'''
EPI_CALL = '''	ld $31, 0($29)
	lq $16, 16($29)
	lq $17, 32($29)
	lq $18, 48($29)
	jr $31
	addiu $29, $29, 64
'''
VFLAGS = '''	cfc2 $8, $vi16
	sw $8, {o}($5)
	cfc2 $8, $vi17
	sw $8, {o4}($5)
'''

def vu_bin_stub(name, op, fd='vf3', mode='3op'):
    """in: n, then n records of (fs, ft, acc-or-dest init) 48 bytes; out per record: fd 16 bytes, status, MAC (24 -> 32 bytes)"""
    body = {
        '3op':  '\t%s.xyzw $vf3xyzw, $vf1xyzw, $vf2xyzw\n' % op,
        'acc':  '\tvmulaw.xyzw $ACCxyzw, $vf4xyzw, $vf0w\n\t%s.xyzw $vf3xyzw, $vf1xyzw, $vf2xyzw\n' % op,       # ACC = init * 1.0
        'opm':  '\tvopmula.xyz $ACCxyz, $vf1xyz, $vf2xyz\n\tvopmsub.xyz $vf3xyz, $vf2xyz, $vf1xyz\n',
        'accr': '\tvmulaw.xyzw $ACCxyzw, $vf4xyzw, $vf0w\n\t%s.xyzw $ACCxyzw, $vf1xyzw, $vf2xyzw\n\tvmaddx.xyzw $vf3xyzw, $vf0xyzw, $vf0x\n' % op,  # ACC read as ACC + 0
        '1op':  '\t%s.xyzw $vf3xyzw, $vf1xyzw\n' % op,
    }[mode]
    return '''{name}:
	.set noreorder
	lw $9, 0($4)
	addiu $4, $4, 16
1:	lqc2 $vf1, 0($4)
	lqc2 $vf2, 16($4)
	lqc2 $vf4, 32($4)
	lqc2 $vf3, 32($4)
	ctc2 $0, $vi16
{body}	sqc2 $vf3, 0($5)
''' .format(name=name, body=body) + VFLAGS.format(o=16, o4=20) + '''	addiu $9, $9, -1
	addiu $4, $4, 48
	bnez $9, 1b
	addiu $5, $5, 32
	jr $31
	nop
'''

def vu_q_stub(name, op):
    """in: n, records (fs, ft); out per record: Q read as VF0.w (1.0) * Q in w (xyz: ft), status, MAC; Q op on fs.x and ft.y (vsqrt/vrsqrt: ft.y)"""
    ins = {'vdiv': '\tvdiv $Q, $vf1x, $vf2y\n', 'vsqrt': '\tvsqrt $Q, $vf2y\n', 'vrsqrt': '\tvrsqrt $Q, $vf1x, $vf2y\n'}[op]
    return '''{name}:
	.set noreorder
	lw $9, 0($4)
	addiu $4, $4, 16
1:	lqc2 $vf1, 0($4)
	lqc2 $vf2, 16($4)
	lqc2 $vf3, 16($4)
	ctc2 $0, $vi16
{ins}	vwaitq
	vmulq.w $vf3w, $vf0w, $Q
	sqc2 $vf3, 0($5)
'''.format(name=name, ins=ins) + VFLAGS.format(o=16, o4=20) + '''	addiu $9, $9, -1
	addiu $4, $4, 32
	bnez $9, 1b
	addiu $5, $5, 32
	jr $31
	nop
'''

def vu_sweep_stub(name, op, madd=False):
    """in: n, then n records (fs, ft[, acc]); out: n results (16 bytes each), final status at the end"""
    rec = 48 if madd else 32
    pre = '\tvmulaw.xyzw $ACCxyzw, $vf4xyzw, $vf0w\n' if madd else ''
    return '''{name}:
	.set noreorder
	lw $9, 0($4)
	addiu $4, $4, 16
	ctc2 $0, $vi16
1:	lqc2 $vf1, 0($4)
	lqc2 $vf2, 16($4)
	lqc2 $vf4, {acc}($4)
{pre}	{op}.xyzw $vf3xyzw, $vf1xyzw, $vf2xyzw
	sqc2 $vf3, 0($5)
	addiu $9, $9, -1
	addiu $4, $4, {rec}
	bnez $9, 1b
	addiu $5, $5, 16
	cfc2 $8, $vi16
	sw $8, 0($5)
	jr $31
	nop
'''.format(name=name, op=op, pre=pre, rec=rec, acc=32 if madd else 16)

FPU_BODY = {
    'add.s': 'add.s $f0, $f1, $f2', 'sub.s': 'sub.s $f0, $f1, $f2', 'mul.s': 'mul.s $f0, $f1, $f2', 'div.s': 'div.s $f0, $f1, $f2',
    'min.s': 'min.s $f0, $f1, $f2', 'max.s': 'max.s $f0, $f1, $f2', 'sqrt.s': 'sqrt.s $f0, $f2', 'rsqrt.s': 'rsqrt.s $f0, $f1, $f2',
    'madd.s': 'mula.s $f3, $f4\n\tmadd.s $f0, $f1, $f2', 'msub.s': 'mula.s $f3, $f4\n\tmsub.s $f0, $f1, $f2',
    'cvt.w.s': 'cvt.w.s $f0, $f1', 'cvt.s.w': 'cvt.s.w $f0, $f1',
}
def fpu_stub(name, op):
    """in: n, records (fs, ft, acc init, 1.0) 16 bytes; out per record: fd, fcsr (8 bytes). madd/msub: ACC = acc init * 1.0 (mula.s)"""
    return '''{name}:
	.set noreorder
	lw $9, 0($4)
	addiu $4, $4, 16
1:	lwc1 $f1, 0($4)
	lwc1 $f2, 4($4)
	lwc1 $f3, 8($4)
	lwc1 $f4, 12($4)
	ctc1 $0, $31
	{body}
	swc1 $f0, 0($5)
	cfc1 $8, $31
	sw $8, 4($5)
	addiu $9, $9, -1
	addiu $4, $4, 16
	bnez $9, 1b
	addiu $5, $5, 8
	jr $31
	nop
'''.format(name=name, body=FPU_BODY[op])

# libvu0 calls: record = args; the out record holds the destination block (and nothing the function does not write)
VU0FN = {   # addr: (name, kind) kind: mm (m0, m1, m2) / vv (v0, v1, v2) / mt (m0, m1, tv) / v1 (v0, v1) / m1 (m0, m1) / m0 (m0) / rot
    0x103418: ('MulMatrix', 'mm'), 0x1038A8: ('AddVector', 'vv'), 0x103A48: ('TransMatrix', 'mt'), 0x103AC8: ('CopyVector', 'v1'),
    0x103B18: ('CopyMatrix', 'm1'), 0x103CC0: ('UnitMatrix', 'm0'), 0x103D90: ('RotMatrixZ', 'rot'), 0x103E80: ('RotMatrixX', 'rot'),
    0x103F78: ('RotMatrixY', 'rot')}
FN_IN = {'mm': 128, 'vv': 32, 'mt': 80, 'v1': 16, 'm1': 64, 'm0': 0, 'rot': 80}     # bytes of arguments per record (rot: angle in a quadword, m1)
FN_OUT = {'mm': 64, 'vv': 16, 'mt': 64, 'v1': 16, 'm1': 64, 'm0': 64, 'rot': 64}
def fn_stub(name, addr, kind):
    """in: n, records of FN_IN[kind] bytes; out: records of FN_OUT[kind] + 16 (status, MAC); dest written at out"""
    rin, rout = FN_IN[kind], FN_OUT[kind] + 16
    call = {
        'mm': 'move $4, $17\n\taddiu $5, $16, 0\n\taddiu $6, $16, 64',
        'vv': 'move $4, $17\n\taddiu $5, $16, 0\n\taddiu $6, $16, 16',
        'mt': 'move $4, $17\n\taddiu $5, $16, 0\n\taddiu $6, $16, 64',
        'v1': 'move $4, $17\n\taddiu $5, $16, 0',
        'm1': 'move $4, $17\n\taddiu $5, $16, 0',
        'm0': 'move $4, $17',
        'rot': 'lwc1 $f12, 0($16)\n\tmove $4, $17\n\taddiu $5, $16, 16',
    }[kind]
    return '{name}:\n\t.set noreorder\n'.format(name=name) + PRO_CALL + '''	lw $18, 0($16)
	addiu $16, $16, 16
1:	ctc2 $0, $vi16
	{call}
	jal 0x{addr:x}
	nop
	cfc2 $8, $vi16
	sw $8, {o}($17)
	cfc2 $8, $vi17
	sw $8, {o4}($17)
	addiu $18, $18, -1
	addiu $16, $16, {rin}
	bnez $18, 1b
	addiu $17, $17, {rout}
'''.format(call=call, addr=addr, o=FN_OUT[kind], o4=FN_OUT[kind] + 4, rin=max(rin, 16) if kind == 'm0' else rin, rout=rout) + EPI_CALL

def softdouble_stub(name):
    """rand_unitFloat's float path after the RNG (0x19F134..0x19F15C): x -> cvt.s.w -> fptodp -> dpdiv(., 1e6) -> dptofp.
    in: n, records (x, pad) 16 bytes; out per record: fptodp result (8), dpdiv result (8), float (4), pad -> 32 bytes"""
    return '{name}:\n\t.set noreorder\n'.format(name=name) + PRO_CALL + '''	lw $18, 0($16)
	addiu $16, $16, 16
1:	lw $2, 0($16)
	mtc1 $2, $f0
	jal 0x1224c0
	cvt.s.w $f12, $f0
	sd $2, 0($17)
	lui $3, 0x412e
	daddu $4, $2, $0
	ori $2, $3, 0x8480
	jal 0x122c28
	dsll32 $5, $2, 0
	sd $2, 8($17)
	jal 0x123048
	daddu $4, $2, $0
	swc1 $f0, 16($17)
	addiu $18, $18, -1
	addiu $16, $16, 16
	bnez $18, 1b
	addiu $17, $17, 32
''' + EPI_CALL

# ---------------------------------------------------------------- harness v2 stubs (2026-12-28, after the SCPH-50000 run)
VNOP4 = '\tvnop\n\tvnop\n\tvnop\n\tvnop\n'

def vu_bin2_stub(name, op, mode='3op'):
    """v2 flags: as vu_bin_stub, but status/MAC read twice: right after the op (16, 20: as v1, the pipeline included) and after
    four vnops (24, 28: the op's own flags). in: n, records (fs, ft, acc init) 48 bytes; out per record 32 bytes"""
    body = {'3op': '\t%s.xyzw $vf3xyzw, $vf1xyzw, $vf2xyzw\n' % op,
            'acc': '\tvmulaw.xyzw $ACCxyzw, $vf4xyzw, $vf0w\n\t%s.xyzw $vf3xyzw, $vf1xyzw, $vf2xyzw\n' % op}[mode]
    return """{name}:
	.set noreorder
	lw $9, 0($4)
	addiu $4, $4, 16
1:	lqc2 $vf1, 0($4)
	lqc2 $vf2, 16($4)
	lqc2 $vf4, 32($4)
	lqc2 $vf3, 32($4)
	ctc2 $0, $vi16
{body}	sqc2 $vf3, 0($5)
	cfc2 $8, $vi16
	sw $8, 16($5)
	cfc2 $8, $vi17
	sw $8, 20($5)
{vnop}	cfc2 $8, $vi16
	sw $8, 24($5)
	cfc2 $8, $vi17
	sw $8, 28($5)
	addiu $9, $9, -1
	addiu $4, $4, 48
	bnez $9, 1b
	addiu $5, $5, 32
	jr $31
	nop
""".format(name=name, body=body, vnop=VNOP4)

def vu_q2_stub(name, op):
    """v2 Q readout: Q's bits with cfc2 of vi22 (exact: v1 read 1.0 * Q, and the multiplier is not exact for 1.0 * x), status
    right after vwaitq and after four vnops, MAC after them, then VADDq.x from VF0.x = 0 (0 + Q is exact) into vf3 (ft otherwise).
    in: n, records (fs, ft) 32 bytes, op on fs.x and ft.y; out per record: Q, status, status (delayed), MAC (delayed), vf3"""
    ins = {'vdiv': '\tvdiv $Q, $vf1x, $vf2y\n', 'vsqrt': '\tvsqrt $Q, $vf2y\n', 'vrsqrt': '\tvrsqrt $Q, $vf1x, $vf2y\n'}[op]
    return """{name}:
	.set noreorder
	lw $9, 0($4)
	addiu $4, $4, 16
1:	lqc2 $vf1, 0($4)
	lqc2 $vf2, 16($4)
	lqc2 $vf3, 16($4)
	ctc2 $0, $vi16
{ins}	vwaitq
	cfc2 $8, $vi22
	sw $8, 0($5)
	cfc2 $8, $vi16
	sw $8, 4($5)
{vnop}	cfc2 $8, $vi16
	sw $8, 8($5)
	cfc2 $8, $vi17
	sw $8, 12($5)
	vaddq.x $vf3x, $vf0x, $Q
	sqc2 $vf3, 16($5)
	addiu $9, $9, -1
	addiu $4, $4, 32
	bnez $9, 1b
	addiu $5, $5, 32
	jr $31
	nop
""".format(name=name, ins=ins, vnop=VNOP4)

DMG_MIS = 11       # mismatch words kept per damage row
def dmg_stub(name):
    """actor_calcAttackDamage's float sequence (0x18C428..0x18C450, operand order as the original): q = (float)tsum / 100,
    f = (float)c / 100 (c < 0: the constant 1.0), fq = f * q, gfq = g * fq, then for s1 = 1..399 v = (int)((float)s1 * gfq),
    checked on the console against the exact floor of s1 * gfq (integer multiply and shift of gfq's mantissa).
    in: n, records (tsum, c, g bits, 0) 16 bytes; out per record 64 bytes: q, f, fq, gfq, mismatch count, then up to 11
    mismatches (s1 << 16 | v & 0xFFFF). gfq <= 0 (sign set or exponent 0): no check (count 0)"""
    zero = ''.join('\tsw $0, %d($5)\n' % (20 + 4 * i) for i in range(DMG_MIS))
    return """{name}:
	.set noreorder
	lw $9, 0($4)
	addiu $4, $4, 16
	lui $10, 0x42c8
	mtc1 $10, $f10
	lui $10, 0x3f80
	mtc1 $10, $f11
1:	lw $10, 0($4)
	lw $11, 4($4)
	lw $12, 8($4)
{zero}	mtc1 $10, $f1
	nop
	cvt.s.w $f2, $f1
	div.s $f3, $f2, $f10
	bltz $11, 2f
	mov.s $f4, $f11
	mtc1 $11, $f1
	nop
	cvt.s.w $f1, $f1
	div.s $f4, $f1, $f10
2:	mul.s $f5, $f4, $f3
	mtc1 $12, $f6
	nop
	mul.s $f7, $f6, $f5
	swc1 $f3, 0($5)
	swc1 $f4, 4($5)
	swc1 $f5, 8($5)
	swc1 $f7, 12($5)
	li $25, 0
	mfc1 $13, $f7
	nop
	bltz $13, 5f
	srl $14, $13, 23
	andi $14, $14, 0xff
	beqz $14, 5f
	lui $15, 0x7f
	ori $15, $15, 0xffff
	and $15, $13, $15
	lui $24, 0x80
	or $15, $15, $24
	li $24, 150
	subu $14, $24, $14
	li $11, 1
3:	mtc1 $11, $f1
	nop
	cvt.s.w $f1, $f1
	mul.s $f8, $f1, $f7
	cvt.w.s $f8, $f8
	mfc1 $12, $f8
	nop
	multu $11, $15
	mflo $10
	mfhi $24
	dsll32 $10, $10, 0
	dsrl32 $10, $10, 0
	dsll32 $24, $24, 0
	or $10, $10, $24
	dsrlv $10, $10, $14
	beq $10, $12, 4f
	nop
	sltiu $24, $25, {mis}
	beqz $24, 6f
	sll $24, $25, 2
	addu $24, $24, $5
	sll $10, $11, 16
	andi $12, $12, 0xffff
	or $10, $10, $12
	sw $10, 20($24)
6:	addiu $25, $25, 1
4:	addiu $11, $11, 1
	slti $24, $11, 400
	bnez $24, 3b
	nop
5:	sw $25, 16($5)
	addiu $9, $9, -1
	addiu $4, $4, 16
	bnez $9, 1b
	addiu $5, $5, 64
	jr $31
	nop
""".format(name=name, zero=zero, mis=DMG_MIS)

def hp_stub(name):
    """actor_getHealthDamageScale's float sequence (0x18C24C..0x18C274): q = (float)h / 112, t = 100 * q (100.0 first).
    in: n, records (h, 0, 0, 0); out per record: q, t (8 bytes)"""
    return """{name}:
	.set noreorder
	lw $9, 0($4)
	addiu $4, $4, 16
	lui $10, 0x42e0
	mtc1 $10, $f10
	lui $10, 0x42c8
	mtc1 $10, $f11
1:	lw $10, 0($4)
	mtc1 $10, $f1
	nop
	cvt.s.w $f1, $f1
	div.s $f1, $f1, $f10
	mul.s $f2, $f11, $f1
	swc1 $f1, 0($5)
	swc1 $f2, 4($5)
	addiu $9, $9, -1
	addiu $4, $4, 16
	bnez $9, 1b
	addiu $5, $5, 8
	jr $31
	nop
""".format(name=name)

ROLL_K = (2, 5, 9, 11, 16, 20, 30, 48, 255, 256)
def roll_stub(name):
    """random rolls (int)(K * rand_unitFloat()): x from rand_unitFloat's float path after the RNG (as softdouble_stub: cvt.s.w,
    fptodp, dpdiv by 10^6, dptofp), then for every K of ROLL_K both K * x and x * K (the multiplier is not commutative; the game
    writes both orders, e.g. 9.0f * rand_unitFloat()). in: n, records (n, 0, 0, 0); out per record: x, then K*x, x*K per K"""
    rout = 4 + 8 * len(ROLL_K)
    ks = ''.join("""	lui $2, 0x%04x
	mtc1 $2, $f1
	nop
	mul.s $f2, $f1, $f0
	mul.s $f3, $f0, $f1
	swc1 $f2, %d($17)
	swc1 $f3, %d($17)
""" % (struct.unpack('<I', struct.pack('<f', float(k)))[0] >> 16, 4 + 8 * i, 8 + 8 * i) for i, k in enumerate(ROLL_K))
    return '{name}:\n\t.set noreorder\n'.format(name=name) + PRO_CALL + """	lw $18, 0($16)
	addiu $16, $16, 16
1:	lw $2, 0($16)
	mtc1 $2, $f0
	jal 0x1224c0
	cvt.s.w $f12, $f0
	lui $3, 0x412e
	daddu $4, $2, $0
	ori $2, $3, 0x8480
	jal 0x122c28
	dsll32 $5, $2, 0
	jal 0x123048
	daddu $4, $2, $0
	swc1 $f0, 0($17)
""" + ks + """	addiu $18, $18, -1
	addiu $16, $16, 16
	bnez $18, 1b
	addiu $17, $17, %d
""" % rout + EPI_CALL

# ---------------------------------------------------------------- the case list
def cases():
    r = random.Random(20261228)
    out = []     # dict(name, stub, inp(bytes), out_len, tags)
    def add(name, stub, recs, rec_out, tags, head=b''):
        for k, part in enumerate(chunks(recs, max(1, min((IN_MAX - 16) // max(1, len(recs[0])), (OUT_MAX - 16) // rec_out)))):
            n = len(part); ol = n * rec_out + (16 if 'sweep' in tags else 0)
            assert ol <= OUT_MAX, name
            hdr = struct.pack('<I', n) + (head or b'\0' * 12)
            out.append(dict(name='%s.%d' % (name, k), stub=stub, inp=hdr + b''.join(part), out_len=ol, rec=rec_out, n=n, tags=tags))
    S = []    # stub sources
    # (1) the 9 libvu0 functions
    for a, (fname, kind) in sorted(VU0FN.items()):
        st = 'fn_%x' % a; S.append(fn_stub(st, a, kind))
        recs = []
        for i in range(48):
            edge = i % 6 == 5
            vals = [r.choice(EDGE) if edge and r.random() < 0.4 else rnd_float(r, -8, 8) for _ in range(32)]
            if kind == 'rot':
                ang = r.choice([0, F(3.14159265), F(-1.5707964), F(6.2831855), F(100.0), F(1e-7)]) if edge else F(r.uniform(-7, 7))
                recs.append(vec(ang, 0, 0, 0) + struct.pack('<16I', *vals[:16]))
            else:
                recs.append(struct.pack('<%dI' % (FN_IN[kind] // 4), *vals[:FN_IN[kind] // 4]) if FN_IN[kind] else b'\0' * 16)
        add('libvu0.%s' % fname, st, recs, FN_OUT[kind] + 16, ['libvu0', '0x%X' % a])
    # (2) VU0 edge cases, one macro instruction each
    pairs = [(a, b) for a in EDGE for b in EDGE]
    def lanes(ps, third=lambda: 0):
        recs = []
        for g in chunks(ps, 4):
            g = g + [g[-1]] * (4 - len(g))
            recs.append(vec(*[p[0] for p in g]) + vec(*[p[1] for p in g]) + vec(*[third() for _ in g]))
        return recs
    for op in ('vadd', 'vsub', 'vmul', 'vmax', 'vmini'):
        st = 'e_%s' % op; S.append(vu_bin_stub(st, op)); add('vu0.edge.%s' % op, st, lanes(pairs), 32, ['vu0', op])
    for op in ('vmadd', 'vmsub'):
        st = 'e_%s' % op; S.append(vu_bin_stub(st, op, mode='acc'))
        add('vu0.edge.%s' % op, st, lanes(pairs, lambda: r.choice(EDGE)), 32, ['vu0', op, 'madd_fused'])
        st = 'e_%sa' % op; S.append(vu_bin_stub(st, op + 'a', mode='accr'))
        add('vu0.edge.%sa' % op, st, lanes(pairs[::3], lambda: r.choice(EDGE)), 32, ['vu0', op + 'a', 'acc'])
    st = 'e_vmula'; S.append(vu_bin_stub(st, 'vmula', mode='accr')); add('vu0.edge.vmula', st, lanes(pairs[::3]), 32, ['vu0', 'vmula', 'acc'])
    st = 'e_vopm'; S.append(vu_bin_stub(st, None, mode='opm')); add('vu0.edge.vopm', st, lanes(pairs[::2]), 32, ['vu0', 'vopmula', 'vopmsub'])
    for op in ('vftoi0', 'vftoi4', 'vftoi12', 'vftoi15'):
        st = 'e_%s' % op; S.append(vu_bin_stub(st, op, mode='1op'))
        vals = EDGE + [F(x) for x in (0.5, -0.5, 2.0**31, -2.0**31, 2.0**27, 2.0**19, 2.0**16, -2.0**16, 0.9999999)]
        add('vu0.edge.%s' % op, st, lanes([(v, 0) for v in vals]), 32, ['vu0', op, 'op_vftoi'])
    for op in ('vitof0', 'vitof4', 'vitof12', 'vitof15'):
        st = 'e_%s' % op; S.append(vu_bin_stub(st, op, mode='1op'))
        add('vu0.edge.%s' % op, st, lanes([(v, 0) for v in INTS + [r.getrandbits(32) for _ in range(18)]]), 32, ['vu0', op])
    for op in ('vdiv', 'vsqrt', 'vrsqrt'):
        st = 'e_%s' % op; S.append(vu_q_stub(st, op))
        recs = [vec(a, 0, 0, 0) + vec(0, b, 0, 0) for a, b in pairs]
        add('vu0.edge.%s' % op, st, recs, 32, ['vu0', op, 'op_vdiv' if op == 'vdiv' else op])
    # (3) last-bit sweeps, ~10^5 operand pairs per op (25,000 four-lane records)
    for op, madd in (('vadd', 0), ('vsub', 0), ('vmul', 0), ('vmadd', 1)):
        st = 's_%s' % op; S.append(vu_sweep_stub(st, op, madd))
        recs = []
        for i in range(25000):
            if op == 'vmul': a = [rnd_float(r, -60, 60) for _ in range(4)]; b = [rnd_float(r, -60, 60) for _ in range(4)]
            else:
                a = [rnd_float(r, -10, 10) for _ in range(4)]
                b = [(x & 0x807FFFFF) | (((((x >> 23) & 0xFF) - r.randint(0, 26)) & 0xFF) << 23) for x in [rnd_float(r, -10, 10) for _ in range(4)]]
            c = [rnd_float(r, -10, 10) for _ in range(4)] if madd else []
            recs.append(vec(*a) + vec(*b) + (vec(*c) if madd else b''))
        add('vu0.sweep.%s' % op, st, recs, 16, ['vu0', op, 'sweep', 'rz_ne_rn', 'addsub_align'])
    # (4) EE FPU cases (FLOAT-AUDIT.md)
    for op in FPU_BODY:
        st = 'f_%s' % op.replace('.', '_'); S.append(fpu_stub(st, op))
        if op == 'cvt.s.w': src = [(v & 0xFFFFFFFF, 0) for v in INTS + [r.getrandbits(32) for _ in range(50)]]
        elif op == 'cvt.w.s': src = [(v, 0) for v in EDGE + [F(x) for x in (2.0**31, -2.0**31, 2.0**32, -2.0**31 - 256, 0.5, -0.5, 1.9999999)]]
        else: src = pairs + [(rnd_float(r, -30, 30), rnd_float(r, -30, 30)) for _ in range(400)]
        recs = [struct.pack('<4I', a, b, r.choice(EDGE) if op in ('madd.s', 'msub.s') else 0, F(1.0)) for a, b in src]
        add('fpu.%s' % op, st, recs, 8, ['fpu', op])
    # soft double on rand_unitFloat's inputs (x = rng % 10^6) and the five fnstat captures
    st = 'sd_unit'; S.append(softdouble_stub(st))
    xs = [247572, 457033, 804669, 795726, 921566, 0, 1, 999999, 500000, 2, 3, 7] + [r.randrange(10**6) for _ in range(2000)]
    add('softdouble.rand_unitFloat', st, [struct.pack('<4I', x, 0, 0, 0) for x in xs], 32, ['softdouble', 'rand_unitFloat'])
    # ---------------- harness v2 (2026-12-28): exact Q and delayed flags, mul/div/sqrt sweeps, the gameplay operands
    def near_exact(bits):     # an operand whose mantissa has only its top `bits` bits set: products of two are exact or nearly
        e = r.randint(110, 140); m = r.getrandbits(bits) << (23 - bits) if bits < 23 else r.getrandbits(23)
        return (r.getrandbits(1) << 31) | (e << 23) | (m & 0x7FFFFF)
    def ulp(x, d): return (x & 0x80000000) | max(0x00800000, min(0x7F7FFFFF, (x & 0x7FFFFFFF) + d))
    for op in ('vadd', 'vsub', 'vmul'):
        st = 'e2_%s' % op; S.append(vu_bin2_stub(st, op)); add('v2.vu0.flags.%s' % op, st, lanes(pairs), 32, ['vu0', op, 'v2', 'vu_flags'])
    for op in ('vmadd', 'vmsub'):
        st = 'e2_%s' % op; S.append(vu_bin2_stub(st, op, mode='acc'))
        add('v2.vu0.flags.%s' % op, st, lanes(pairs, lambda: r.choice(EDGE)), 32, ['vu0', op, 'v2', 'vu_flags', 'madd_fused'])
    for op, n in (('vdiv', 6000), ('vsqrt', 3000), ('vrsqrt', 3000)):
        st = 'q2_%s' % op; S.append(vu_q2_stub(st, op))
        recs = [vec(a, 0, 0, 0) + vec(0, b, 0, 0) for a, b in pairs]
        for i in range(n):
            if i % 3 == 0:   # exact quotients / squares and their neighbours
                b = near_exact(12); c = near_exact(11); a = struct.unpack('<I', struct.pack('<f', struct.unpack('<f', struct.pack('<I', b))[0] * struct.unpack('<f', struct.pack('<I', c))[0]))[0]
                a = ulp(a, r.choice((-1, 0, 0, 1))) if a & 0x7F800000 not in (0, 0x7F800000) else rnd_float(r)
                if op != 'vdiv': b = a & 0x7FFFFFFF
            else: a, b = rnd_float(r, -30, 30), rnd_float(r, -30, 30)
            recs.append(vec(a, 0, 0, 0) + vec(0, b, 0, 0))
        add('v2.vu0.q.%s' % op, st, recs, 32, ['vu0', op, 'v2', 'op_vdiv' if op == 'vdiv' else op])
    one = F(1.0)
    for op, n in (('mul.s', 30000), ('div.s', 30000), ('sqrt.s', 10000)):
        st = 'f_%s' % op.replace('.', '_'); src = []
        for i in range(n):
            k = i % 4
            if op == 'mul.s' and k == 0: x = rnd_float(r, -40, 40); src += [(one, x), (x, one)]
            elif k == 1:     # near-exact products / quotients / squares
                b, c = near_exact(r.choice((4, 8, 12, 16))), near_exact(r.choice((4, 8, 12)))
                if op == 'mul.s': src.append((ulp(b, r.choice((-1, 0, 1))), ulp(c, r.choice((-1, 0, 1)))))
                else:
                    pr = struct.unpack('<f', struct.pack('<I', b))[0] * struct.unpack('<f', struct.pack('<I', c))[0]
                    a = struct.unpack('<I', struct.pack('<f', pr))[0]
                    if a & 0x7F800000 in (0, 0x7F800000): a = rnd_float(r)
                    src.append((ulp(a, r.choice((-1, 0, 1))), c) if op == 'div.s' else (0, ulp(a & 0x7FFFFFFF, r.choice((-1, 0, 1)))))
            else: src.append((rnd_float(r, -40, 40), rnd_float(r, -40, 40)) if op != 'sqrt.s' else (0, rnd_float(r, -60, 60) & 0x7FFFFFFF))
        recs = [struct.pack('<4I', a, b, 0, one) for a, b in src]
        add('v2.fpu.sweep.%s' % op, st, recs, 8, ['fpu', op, 'v2', 'batch'])
    # gameplay operands: damage (actor_calcAttackDamage), health scale, random rolls (docs/FLOAT-AUDIT.md section 2)
    sha_, read_ = elf_image()
    tbl = struct.unpack('<6I', read_(0x364270, 24))       # actor_getHealthDamageScale's table: (threshold, scale) x 3
    gs = sorted({tbl[1], tbl[3], tbl[5], one})
    combos = [-1] + [100 - (h * 5 + 25) for h in range(1, 28)]   # -1: the constant 1.0 (fewer than 3 hits); then hits/2 = 1..27
    st = 'dmg'; S.append(dmg_stub(st))
    recs = [struct.pack('<4I', t, c & 0xFFFFFFFF, g, 0) for g in gs for c in combos for t in range(50, 151)]
    add('v2.game.damage', st, recs, 64, ['game', 'damage', 'v2', 'pymodel'])
    st = 'hp'; S.append(hp_stub(st))
    add('v2.game.health', st, [struct.pack('<4I', h, 0, 0, 0) for h in range(0, 4096)], 8, ['game', 'health', 'v2', 'batch'])
    st = 'roll'; S.append(roll_stub(st))
    ns = set()
    for K in ROLL_K:
        for j in range(1, K):
            n0 = -(-j * 10**6 // K)
            ns.update(x for x in range(n0 - 2, n0 + 2) if 0 <= x < 10**6)
    ns = sorted(ns) + [r.randrange(10**6) for _ in range(1500)]
    add('v2.game.rolls', st, [struct.pack('<4I', x, 0, 0, 0) for x in ns], 4 + 8 * len(ROLL_K), ['game', 'rolls', 'v2'])
    return out, S

# ---------------------------------------------------------------- the float-table suite (build.sh --suite table; docs/PORT.md 'Float table')
# The operands are generated on the console by loops (the groups of scripts/mipsdiff/eetable.py), so the input is one 16-byte
# parameter record per case; every output is the low 16 bits of the result (the model's result fixes the rest: the hardware is
# within a few ulp of it). Operand order as the original's instructions (fs, ft).
TBL_PER = 0x8000              # results per case for the div / hp / p9 groups (64 KB of output)

def tdiv_stub(name):
    """(float)n / d: in (n0, 0, d bits, 0); out per n: u16"""
    return """{name}:
	.set noreorder
	lw $9, 0($4)
	lw $10, 16($4)
	lw $11, 24($4)
	mtc1 $11, $f10
1:	mtc1 $10, $f1
	nop
	cvt.s.w $f2, $f1
	div.s $f3, $f2, $f10
	mfc1 $12, $f3
	nop
	sh $12, 0($5)
	addiu $10, $10, 1
	addiu $9, $9, -1
	bnez $9, 1b
	addiu $5, $5, 2
	jr $31
	nop
""".format(name=name)

def thp_stub(name):
    """t = 100.0f * ((float)h / 112.0f) (0x18C24C..0x18C274): in (h0, 0, 0, 0); out per h: u16 of t"""
    return """{name}:
	.set noreorder
	lw $9, 0($4)
	lw $10, 16($4)
	lui $11, 0x42e0
	mtc1 $11, $f10
	lui $11, 0x42c8
	mtc1 $11, $f11
1:	mtc1 $10, $f1
	nop
	cvt.s.w $f2, $f1
	div.s $f3, $f2, $f10
	mul.s $f4, $f11, $f3
	mfc1 $12, $f4
	nop
	sh $12, 0($5)
	addiu $10, $10, 1
	addiu $9, $9, -1
	bnez $9, 1b
	addiu $5, $5, 2
	jr $31
	nop
""".format(name=name)

def tp9_stub(name):
    """f = (float)s0 / 100.0f, then f * (float)d (0x18C578..0x18C5A0): in (s0, d0, 0, 0); out per d: u16 of the product"""
    return """{name}:
	.set noreorder
	lw $9, 0($4)
	lw $11, 16($4)
	lw $10, 20($4)
	lui $12, 0x42c8
	mtc1 $12, $f10
	mtc1 $11, $f1
	nop
	cvt.s.w $f1, $f1
	div.s $f9, $f1, $f10
1:	mtc1 $10, $f2
	nop
	cvt.s.w $f2, $f2
	mul.s $f4, $f9, $f2
	mfc1 $12, $f4
	nop
	sh $12, 0($5)
	addiu $10, $10, 1
	addiu $9, $9, -1
	bnez $9, 1b
	addiu $5, $5, 2
	jr $31
	nop
""".format(name=name)

def tchain_stub(name, gs, s1max):
    """actor_calcAttackDamage's chain (as dmg_stub): q = (float)tsum / 100, f = (float)c / 100 (one != 0: 1.0), fq = f * q, and for
    each g of gs: gfq = g * fq, then (int)((float)s1 * gfq) for s1 = 1..s1max checked on the console against the exact floor.
    in (tsum0, c, one, 0); out per tsum 24 bytes (u16): q, f, fq, gfq x3, mismatch count x3, first mismatching s1 x3"""
    blocks = ''
    for k in range(3):
        blocks += """	mul.s $f7, $f{g}, $f5
	mfc1 $13, $f7
	nop
	sh $13, {og}($5)
	li $25, 0
	li $3, 0
	bltz $13, 5f
	srl $14, $13, 23
	andi $14, $14, 0xff
	beqz $14, 5f
	lui $15, 0x7f
	ori $15, $15, 0xffff
	and $15, $13, $15
	lui $24, 0x80
	or $15, $15, $24
	li $24, 150
	subu $14, $24, $14
	li $11, 1
3:	mtc1 $11, $f1
	nop
	cvt.s.w $f1, $f1
	mul.s $f8, $f1, $f7
	cvt.w.s $f8, $f8
	mfc1 $12, $f8
	nop
	multu $11, $15
	mflo $2
	mfhi $24
	dsll32 $2, $2, 0
	dsrl32 $2, $2, 0
	dsll32 $24, $24, 0
	or $2, $2, $24
	dsrlv $2, $2, $14
	beq $2, $12, 4f
	nop
	bnez $25, 6f
	nop
	move $3, $11
6:	addiu $25, $25, 1
4:	addiu $11, $11, 1
	slti $24, $11, {lim}
	bnez $24, 3b
	nop
5:	sh $25, {oc}($5)
	sh $3, {om}($5)
""".format(g=12 + k, og=6 + 2 * k, oc=12 + 2 * k, om=18 + 2 * k, lim=s1max + 1)
    gl = ''.join('\tlui $8, 0x%04x\n\tori $8, $8, 0x%04x\n\tmtc1 $8, $f%d\n' % (g >> 16, g & 0xFFFF, 12 + k) for k, g in enumerate(gs))
    return """{name}:
	.set noreorder
	lw $9, 0($4)
	lw $10, 16($4)
	lw $11, 20($4)
	lw $12, 24($4)
	lui $8, 0x42c8
	mtc1 $8, $f10
	lui $8, 0x3f80
	mtc1 $8, $f4
	bnez $12, 1f
	nop
	mtc1 $11, $f1
	nop
	cvt.s.w $f1, $f1
	div.s $f4, $f1, $f10
1:
{gl}2:	mtc1 $10, $f1
	nop
	cvt.s.w $f2, $f1
	div.s $f3, $f2, $f10
	mul.s $f5, $f4, $f3
	mfc1 $8, $f3
	nop
	sh $8, 0($5)
	mfc1 $8, $f4
	nop
	sh $8, 2($5)
	mfc1 $8, $f5
	nop
	sh $8, 4($5)
{blocks}	addiu $10, $10, 1
	addiu $9, $9, -1
	bnez $9, 2b
	addiu $5, $5, 24
	jr $31
	nop
""".format(name=name, gl=gl, blocks=blocks)

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'mipsdiff'))
from eetable import ROLL_N   # the roll check: every multiplier n = 1..ROLL_N (gameplay rolls are rand_unitFloat() * (float)n)
ROLL_PER = 64            # n per case
ROLL_EXC = 256           # exception entries per case (every mismatch: n, r, order, the console's product bits)

def troll_stub(name):
    """(int)(n * x) and (int)(x * n) against the exact floor, for every n of the case, every m = 1..n-1 and r = r0-1, r0, r0+1
    with r0 = ceil(m * 10^6 / n) (0 <= r < 10^6): x is rand_unitFloat's value for r, through the game's soft double as the
    original computes it (cvt.s.w, fptodp, dpdiv by 10^6, dptofp). These are the only x where n * x lands on or just above an
    integer m, the one place a product one ulp off can move the integer. in: (count, 0, 0, 0), (n0, 0, 0, 0); out per n
    16 bytes: products tested (per order), mismatches n * x (fs = n), mismatches x * n (fs = x), last mismatching r (-1);
    then the exceptions: (count, overflow, 0, 0) and up to ROLL_EXC entries (n, r, order 0 fs = n / 1 fs = x, product bits)"""
    return """{name}:
	.set noreorder
	addiu $29, $29, -160
	sd $31, 0($29)
	sq $16, 16($29)
	sq $17, 32($29)
	sq $18, 48($29)
	sq $19, 64($29)
	sq $20, 80($29)
	sq $21, 96($29)
	sq $22, 112($29)
	sq $23, 128($29)
	move $16, $4
	move $17, $5
	lw $18, 16($16)
	lw $19, 0($16)
	sll $8, $19, 4
	addu $8, $8, $17
	sw $8, 144($29)
	sw $0, 0($8)
	sw $0, 4($8)
	addu $19, $19, $18
1:	sw $0, 0($17)
	sw $0, 4($17)
	sw $0, 8($17)
	li $8, -1
	sw $8, 12($17)
	li $20, 1
2:	slt $8, $20, $18
	beqz $8, 7f
	nop
	lui $8, 0xf
	ori $8, $8, 0x4240
	multu $20, $8
	mflo $9
	addu $9, $9, $18
	addiu $9, $9, -1
	divu $0, $9, $18
	mflo $21
	addiu $22, $21, 2
	addiu $21, $21, -1
3:	slt $8, $21, $22
	beqz $8, 6f
	nop
	bltz $21, 5f
	nop
	lui $8, 0xf
	ori $8, $8, 0x4240
	sltu $8, $21, $8
	beqz $8, 5f
	nop
	mtc1 $21, $f0
	jal 0x1224c0
	cvt.s.w $f12, $f0
	lui $3, 0x412e
	daddu $4, $2, $0
	ori $2, $3, 0x8480
	jal 0x122c28
	dsll32 $5, $2, 0
	jal 0x123048
	daddu $4, $2, $0
	mfc1 $23, $f0
	nop
	mtc1 $18, $f1
	nop
	cvt.s.w $f1, $f1
	mul.s $f2, $f1, $f0
	mul.s $f3, $f0, $f1
	mfc1 $12, $f2
	mfc1 $13, $f3
	cvt.w.s $f2, $f2
	cvt.w.s $f3, $f3
	mfc1 $10, $f2
	mfc1 $11, $f3
	nop
	srl $14, $23, 23
	andi $14, $14, 0xff
	beqz $14, 4f
	move $8, $0
	lui $15, 0x7f
	ori $15, $15, 0xffff
	and $15, $23, $15
	lui $24, 0x80
	or $15, $15, $24
	li $24, 150
	subu $14, $24, $14
	multu $18, $15
	mflo $8
	mfhi $24
	dsll32 $8, $8, 0
	dsrl32 $8, $8, 0
	dsll32 $24, $24, 0
	or $8, $8, $24
	dsrlv $8, $8, $14
4:	lw $9, 0($17)
	addiu $9, $9, 1
	sw $9, 0($17)
	beq $10, $8, 8f
	nop
	lw $9, 4($17)
	addiu $9, $9, 1
	sw $9, 4($17)
	sw $21, 12($17)
	li $25, 0
	jal 9f
	move $24, $12
8:	beq $11, $8, 5f
	nop
	lw $9, 8($17)
	addiu $9, $9, 1
	sw $9, 8($17)
	sw $21, 12($17)
	li $25, 1
	jal 9f
	move $24, $13
5:	b 3b
	addiu $21, $21, 1
6:	b 2b
	addiu $20, $20, 1
7:	addiu $18, $18, 1
	bne $18, $19, 1b
	addiu $17, $17, 16
	ld $31, 0($29)
	lq $16, 16($29)
	lq $17, 32($29)
	lq $18, 48($29)
	lq $19, 64($29)
	lq $20, 80($29)
	lq $21, 96($29)
	lq $22, 112($29)
	lq $23, 128($29)
	jr $31
	addiu $29, $29, 160
9:	lw $14, 144($29)
	lw $15, 0($14)
	sltiu $9, $15, {emax}
	beqz $9, 10f
	sll $9, $15, 4
	addu $9, $9, $14
	sw $18, 16($9)
	sw $21, 20($9)
	sw $25, 24($9)
	sw $24, 28($9)
	addiu $15, $15, 1
	jr $31
	sw $15, 0($14)
10:	lw $15, 4($14)
	addiu $15, $15, 1
	jr $31
	sw $15, 4($14)
""".format(name=name, emax=ROLL_EXC)

# single gameplay products a miss report left undecided (scripts/eefloat_misses.py): (a, b, the site), measured in both orders
ROLL_PAIRS = ((0x477F9C00, 0x40000000, 'bullet_cmdCreateEffect'),)    # 65436.0, 2.0

def tpair_stub(name):
    """a * b and b * a with their cvt.w.s: in: (n, 0, 0, 0), n records (a, b, 0, 0); out per record 16 bytes: a*b, b*a (bits),
    cvt.w.s of each"""
    return """{name}:
	.set noreorder
	lw $9, 0($4)
	addiu $4, $4, 16
1:	lwc1 $f0, 0($4)
	lwc1 $f1, 4($4)
	mul.s $f2, $f0, $f1
	mul.s $f3, $f1, $f0
	cvt.w.s $f4, $f2
	cvt.w.s $f5, $f3
	swc1 $f2, 0($5)
	swc1 $f3, 4($5)
	swc1 $f4, 8($5)
	swc1 $f5, 12($5)
	addiu $4, $4, 16
	addiu $9, $9, -1
	bnez $9, 1b
	addiu $5, $5, 16
	jr $31
	nop
""".format(name=name)

def roll_cases():
    out = []; S = [troll_stub('troll'), tpair_stub('tpair')]
    recs = b''.join(struct.pack('<4I', a, b, 0, 0) for a, b, _ in ROLL_PAIRS)
    out.append(dict(name='r.pair', stub='tpair', inp=struct.pack('<I', len(ROLL_PAIRS)) + b'\0' * 12 + recs,
                    out_len=16 * len(ROLL_PAIRS), rec=16, n=len(ROLL_PAIRS), tags=['roll', 'pair']))
    for n0 in range(1, ROLL_N + 1, ROLL_PER):
        k = min(ROLL_PER, ROLL_N + 1 - n0)
        inp = struct.pack('<I', k) + b'\0' * 12 + struct.pack('<4I', n0, 0, 0, 0)
        out.append(dict(name='r.roll.%d' % n0, stub='troll', inp=inp, out_len=16 * k + 16 + 16 * ROLL_EXC, rec=16, n=k, tags=['roll']))
    return out, S

def table_cases():
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'mipsdiff')); import eetable as T
    out = []; S = [tdiv_stub('tdiv'), thp_stub('thp'), tp9_stub('tp9'), tchain_stub('tchain', T.G, T.S1_MAX)]
    def loop(name, stub, count, rec_out, params, tags):
        inp = struct.pack('<I', count) + b'\0' * 12 + struct.pack('<4I', *[p & 0xFFFFFFFF for p in params])
        out.append(dict(name=name, stub=stub, inp=inp, out_len=count * rec_out, rec=rec_out, n=count, tags=tags))
    for di, d in enumerate(T.DIVS):
        for n0 in range(T.N_LO, T.N_HI, TBL_PER):
            loop('t.div.%d.%d' % (d, (n0 - T.N_LO) // TBL_PER), 'tdiv', TBL_PER, 2, (n0, 0, T.F(float(d)), 0), ['table', 'div'])
    for h0 in range(T.HP_LO, T.HP_HI, TBL_PER):
        loop('t.hp.%d' % ((h0 - T.HP_LO) // TBL_PER), 'thp', TBL_PER, 2, (h0, 0, 0, 0), ['table', 'hp'])
    for s0 in range(T.S0_HI):
        loop('t.p9.%d' % s0, 'tp9', T.D_HI - T.D_LO, 2, (s0, T.D_LO, 0, 0), ['table', 'p9'])
    for ci in range(T.NF):
        loop('t.chain.%d' % ci, 'tchain', T.NTS, 24, (T.TS_LO, 0 if ci == 0 else T.NC[ci - 1], 1 if ci == 0 else 0, 0), ['table', 'chain'])
    return out, S

def main(argv):
    if not argv or argv[0].startswith('-'): die(__doc__)
    od = argv[0]; os.makedirs(od, exist_ok=True)
    if not os.path.exists(ELF): die('%s missing' % ELF)
    sha, read = elf_image()
    bad, notes = scan()
    open(os.path.join(od, 'scan.txt'), 'w').write(''.join(x + '\n' for x in notes) + ''.join('BAD ' + x + '\n' for x in bad))
    if bad: die('address scan: %d unexplained (%s/scan.txt):\n  %s' % (len(bad), od, '\n  '.join(bad)))
    suite = argv[argv.index('--suite') + 1] if '--suite' in argv else 'v2'
    if suite not in ('v2', 'table', 'roll'): die('--suite v2, table or roll')
    cs, S = cases() if suite == 'v2' else table_cases() if suite == 'table' else roll_cases()
    # case-list hash: the stub sources and every case (name, stub, sizes, input bytes); no toolchain needed. Recorded in
    # config/hwfloat_known.tsv (scripts/hwfloat/selfcheck.py): a change of the case list must be an explicit --record
    hh = hashlib.sha1(('\n'.join(S)).encode())
    for c in cs: hh.update(('%s|%s|%d|%d|' % (c['name'], c['stub'], c['out_len'], c['rec'])).encode() + c['inp'])
    case_hash = hh.hexdigest()[:16]
    if '--hash' in argv: print(case_hash); return 0
    if '--pack' not in argv:
        open(os.path.join(od, 'stubs.S'), 'w').write('\t.text\n\t.set noat\n\t.set noreorder\n\t.align 4\n' + '\n\t.align 4\n'.join(S))
        print('gen.py: %d cases, %d stubs, address scan: %d sites explained, 0 unexplained' % (len(cs), len(S), len(notes)))
        return 0
    syms = {}
    for l in open(os.path.join(od, 'stubs.sym')):
        p = l.split()
        if len(p) == 3: syms[p[2]] = int(p[0], 16)
    for c in cs:
        c['entry'] = syms[c['stub']]
        assert STUB_BASE <= c['entry'] < IN_BASE, c
        assert len(c['inp']) <= IN_MAX, c['name']
    stubs = open(os.path.join(od, 'stubs.bin'), 'rb').read()
    assert len(stubs) <= IN_BASE - STUB_BASE
    # cases.bin: header (magic, version, n, stub size, game sha1 prefix, case-list hash), stubs, then per case
    # (id, entry, in_len, out_len, name[32]) + input bytes, each record padded to 16
    body = b''
    for i, c in enumerate(cs):
        rec = struct.pack('<4I', i, c['entry'], len(c['inp']), c['out_len']) + c['name'].encode()[:31].ljust(32, b'\0') + c['inp']
        body += rec + b'\0' * (-len(rec) % 16)
    h = hashlib.sha1(stubs + body).digest()
    hdr = b'KXHC' + struct.pack('<3I', 1, len(cs), len(stubs)) + bytes.fromhex(sha[:16]) + h[:8]
    hdr += b'\0' * (-len(hdr) % 16)
    open(os.path.join(od, 'cases.bin'), 'wb').write(hdr + stubs + b'\0' * (-len(stubs) % 16) + body)
    # game.bin: (addr, len) + bytes per range
    g = b'KXHG' + struct.pack('<I', len(RANGES))
    for lo, hi, _ in RANGES: g += struct.pack('<2I', lo, hi - lo) + read(lo, hi - lo)
    open(os.path.join(od, 'game.bin'), 'wb').write(g)
    json.dump([dict(id=i, name=c['name'], entry=c['entry'], in_len=len(c['inp']), out_len=c['out_len'], rec=c['rec'], n=c['n'], tags=c['tags']) for i, c in enumerate(cs)],
              open(os.path.join(od, 'cases.json'), 'w'), indent=0)
    open(os.path.join(od, 'case_hash.txt'), 'w').write(case_hash + '\n')
    print('gen.py: cases.bin %d bytes (%d cases, hash %s), game.bin %d bytes' % (len(hdr) + len(stubs) + len(body), len(cs), h[:8].hex(), len(g)))
    return 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
