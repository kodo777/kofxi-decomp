"""Disassemble a range of the original ELF with MIPS binutils (-EL -m mips:5900).
Usage: python3 -I scripts/dis.py 0x1A0530 0x40"""
import subprocess, sys, tempfile, os
addr, size = int(sys.argv[1], 0), int(sys.argv[2], 0)
d = open('analysis/work/SLPS_256.60', 'rb').read()[addr - 0xFFF00:addr - 0xFFF00 + size]
with tempfile.TemporaryDirectory() as t:
    p = os.path.join(t, 'x.bin'); open(p, 'wb').write(d)
    sys.stdout.write(subprocess.run(['mips64-linux-gnu-objdump', '-EL', '-m', 'mips:5900', '-b', 'binary', '-D',
        '-M', 'no-aliases,gpr-names=32' if '--raw' in sys.argv else 'gpr-names=32', '--adjust-vma=0x%x' % addr, p],
        capture_output=True, text=True).stdout)
