"""Generate symbolic GNU-as source (spimdisasm-like, for mwccgap INCLUDE_ASM) for one function of the original ELF.
Rewrites jal/j targets and lui+lo16 pairs to symbols from a symbol map; unmapped addresses are an error.
Usage: python3 -I scripts/asmgen.py ADDR SIZE NAME [--symbols calib/symbols.tsv] [--jumptable TABLE_ADDR:COUNT] > asm/NAME.s
--jumptable: also emit the switch table (words that are code addresses inside the function) as a .rodata symbol jtbl_<addr>."""
import re, subprocess, sys, tempfile, os
JT = sys.argv[sys.argv.index('--jumptable') + 1] if '--jumptable' in sys.argv else None
args = [a for i, a in enumerate(sys.argv[1:], 1) if not a.startswith('--') and not (i > 1 and sys.argv[i - 1] in ('--symbols', '--jumptable'))]
addr, size, name = int(args[0], 0), int(args[1], 0), args[2]
symf = sys.argv[sys.argv.index('--symbols') + 1] if '--symbols' in sys.argv else 'calib/symbols.tsv'
AUTO = '--auto' in sys.argv   # unmapped addresses get D_xxxxxx / FUN_xxxxxxxx names (for drafting with m2c)
sym = {int(a, 0): n for a, n in (l.split('\t')[:2] for l in open(symf).read().split('\n') if l.strip())}
dis = subprocess.run([sys.executable, '-I', 'scripts/dis.py', hex(addr), hex(size), '--raw'], capture_output=True, text=True).stdout
ins = []
for l in dis.splitlines():
    m = re.match(r'\s*([0-9a-f]+):\s+[0-9a-f]{8}\s+(\S+)\s*(.*)', l)
    if m: ins.append([int(m.group(1), 16), m.group(2), m.group(3).strip()])
end = addr + size
labels = set()
jt = None
if JT:
    ta, tc = (int(x, 0) for x in JT.split(':'))
    elf = open(os.environ.get('ORIG', 'orig/SLPS_256.60'), 'rb').read()
    jt = [int.from_bytes(elf[ta - 0xFFF00 + 4 * k:ta - 0xFFF00 + 4 * k + 4], 'little') for k in range(tc)]
    assert all(addr <= x < end for x in jt), 'jump table entry outside function'
    sym[ta] = 'jtbl_%06x' % ta; labels.update(jt)
REG = r'\b(zero|at|v[01]|a[0-3]|t[0-9]|s[0-8]|k[01]|gp|sp|fp|ra)\b'
O32 = 'zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split()
# numeric register names: with -mabi=eabi/n32 gas reads $t0 as $12, objdump (o32 names) means $8
def regs(s): return re.sub(REG, lambda m: '$%d' % O32.index('fp' if m.group(1) == 's8' else m.group(1)), s)   # objdump prints $30 as s8 on some builds
def sx(v): return v - 0x10000 if v & 0x8000 else v
for i in ins:
    mm = re.match(r'(.*?)(0x[0-9a-f]+)$', i[2])
    if mm and i[1] not in ('lui', 'li', 'andi', 'ori', 'xori', 'sltiu', 'sltu') and not re.search(r'\(', i[2]) and i[1] in ('b','beq','bne','beqz','bnez','bgez','bltz','bgtz','blez','beqzl','bnezl','bgezl','bltzl','bgtzl','blezl','beql','bnel','bc1t','bc1f','bc1tl','bc1fl','bal','bgezal','bltzal'):
        t = int(mm.group(2), 16)
        if addr <= t < end: labels.add(t)
out = ['.set noreorder', '.set noat', '.section .text', 'glabel %s' % name]
rewrite = {}   # index -> text
for k, (a, op, opnd) in enumerate(ins):
    if op == 'lui':
        m = re.match(r'(\w+),(0x[0-9a-f]+)$', opnd)
        rx, hi = m.group(1), int(m.group(2), 16)
        for j in range(k + 1, min(k + 14, len(ins))):
            a2, op2, o2 = ins[j]
            m1 = re.match(r'(\w+),(-?\d+)\((\w+)\)$', o2)         # load/store off(rX)
            m2 = re.match(r'(\w+),(\w+),(-?\d+)$', o2)           # addiu/ori rY,rX,imm
            if m1 and m1.group(3) == rx and op2 not in ('addiu',):
                imm = int(m1.group(2)); full = (hi << 16) + imm
                s = sym.get(full) or ('D_%06X' % full if AUTO else None)
                if s is None: sys.exit('unmapped data address %#x at %#x' % (full, a2))
                rewrite[k] = 'lui %s,%%hi(%s)' % (rx, s); rewrite[j] = '%s %s,%%lo(%s)(%s)' % (op2, m1.group(1), s, rx); break
            if m2 and m2.group(2) == rx and op2 in ('addiu', 'ori'):
                imm = int(m2.group(3)); full = (hi << 16) + (imm if op2 == 'addiu' else imm & 0xFFFF)
                s = sym.get(full) or ('D_%06X' % full if AUTO else None)
                if s is None: sys.exit('unmapped address %#x at %#x' % (full, a2))
                rewrite[k] = 'lui %s,%%hi(%s)' % (rx, s); rewrite[j] = '%s %s,%s,%%lo(%s)' % (op2, m2.group(1), rx, s); break
            if re.match(r'(jr|jalr)$', op2) and False: break
for k, (a, op, opnd) in enumerate(ins):
    if a in labels: out.append('.L_%08x:' % a)
    if k in rewrite: out.append('    ' + regs(rewrite[k])); continue
    if op in ('jal', 'j'):
        t = int(opnd, 16)
        s = sym.get(t) or ('FUN_%08x' % t if AUTO else None)
        if s is None: sys.exit('unmapped call target %#x at %#x' % (t, a))
        out.append('    %s %s' % (op, s)); continue
    mm = re.match(r'(.*?)(0x[0-9a-f]+)$', opnd)
    if mm and op in ('b','beq','bne','beqz','bnez','bgez','bltz','bgtz','blez','beqzl','bnezl','bgezl','bltzl','bgtzl','blezl','beql','bnel','bc1t','bc1f','bc1tl','bc1fl'):
        out.append('    ' + regs('%s %s.L_%08x' % (op, mm.group(1), int(mm.group(2), 16)))); continue
    out.append('    ' + regs((op + ' ' + opnd).strip()))
if jt:
    out += ['', '.section .rodata', 'dlabel jtbl_%06x' % ta]
    out += ['/* %04X */ .word .L_%08x' % (4 * k, x) for k, x in enumerate(jt)]
out.append('')
print('\n'.join(out))
