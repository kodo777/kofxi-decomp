"""Pack the code sections of a C unit that INCLUDE_ASMs 8-aligned library stubs: scripts/packtext.py OBJ.o
mwccgap leaves one 16-aligned .text section per function, and the main link (splat's `.main ... SUBALIGN(16)`) would keep every section 16-aligned,
but the original has these stubs 8-aligned. So: (1) every executable section is marked 8-aligned, (2) `ld -r` merges them into ONE .text section laid out
8-aligned inside, which the main link then places (16-aligned) as a whole. Symbols and relocations are carried over by ld -r.
The Makefile calls this only for sources that name build/asm_inc (see scripts/inc_asm.py)."""
import os, struct, subprocess, sys, tempfile
p = sys.argv[1]
b = bytearray(open(p, 'rb').read())
if b[:4] != b'\x7fELF' or b[4] != 1 or b[5] != 1: sys.exit('%s: not a little-endian ELF32 object' % p)
shoff, = struct.unpack_from('<I', b, 0x20); shentsize, shnum = struct.unpack_from('<HH', b, 0x2E)
for i in range(shnum):
    o = shoff + i * shentsize; flags, = struct.unpack_from('<I', b, o + 8)
    if flags & 4 and struct.unpack_from('<I', b, o + 32)[0] > 8: struct.pack_into('<I', b, o + 32, 8)
with tempfile.TemporaryDirectory() as t:
    open(t + '/in.o', 'wb').write(b); open(t + '/m.ld', 'w').write('SECTIONS { .text : { *(.text) } }\n')
    r = subprocess.run(['mips64-linux-gnu-ld', '-EL', '-m', 'elf32ltsmip', '-r', '-T', t + '/m.ld', '-o', t + '/out.o', t + '/in.o'], capture_output=True, text=True)
    if r.returncode: sys.exit('ld -r failed: ' + r.stderr[-400:])
    os.replace(t + '/out.o', p) if os.stat(t).st_dev == os.stat(os.path.dirname(os.path.abspath(p))).st_dev else open(p, 'wb').write(open(t + '/out.o', 'rb').read())
