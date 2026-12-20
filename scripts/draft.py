"""Draft C for one function with m2c (decompiler output is a starting point only; it never matches CodeWarrior output as is).
Usage: python3 -I scripts/draft.py ADDR     (needs .venv/bin/m2c, the function must be a queue/unit address)
Writes build/draft/<FUN_name>.s and prints the m2c result. Unmapped data/call targets are named D_xxxxxx / FUN_xxxxxxxx."""
import json, os, re, subprocess, sys
addr = int(sys.argv[1], 0)
A = sorted(int(k, 16) for k in json.load(open('build/labels.json')))
end = min(0x358400, next((s for s in A if s > addr and s % 16 == 0), 0x358400))   # code ends at 0x358400
name = 'FUN_%08x' % addr
for l in open('config/symbol_addrs.txt'):
    m = re.match(r'(\w+) = 0x0*%X;' % addr, l)
    if m: name = m.group(1)
os.makedirs('build/draft', exist_ok=True)
# size: trim trailing padding nops
size = end - addr
code = open(os.environ.get('ORIG', 'orig/SLPS_256.60'), 'rb').read()[addr - 0xFFF00:end - 0xFFF00]
while size > 8 and code[size - 4:size] == b'\0\0\0\0' and code[size - 12:size - 8] != b'\0\0\0\0' and False: size -= 4
g = subprocess.run([sys.executable, '-I', 'scripts/asmgen.py', hex(addr), hex(size), name, '--auto'], capture_output=True, text=True)
if g.returncode: sys.exit(g.stderr[-500:] or 'asmgen failed')
O32 = 'zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split()
txt = re.sub(r'\$(\d+)\b', lambda m: '$' + O32[int(m.group(1))] if int(m.group(1)) < 32 else m.group(0), g.stdout)
p = 'build/draft/%s.s' % name; open(p, 'w').write(txt)
if not os.path.exists('.venv/bin/m2c'): sys.exit('m2c not installed; asm written to ' + p)
r = subprocess.run(['.venv/bin/m2c', '-t', 'mipsel-gcc-c', '--globals', 'none', p], capture_output=True, text=True)
print(r.stdout[-6000:] + r.stderr[-1500:])
