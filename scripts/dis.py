"""Disassemble a range of the original ELF with MIPS binutils (-EL -m mips:5900).
Usage: python3 -I scripts/dis.py 0x1A0530 0x40"""
import subprocess, sys, tempfile, os
USAGE = __doc__ + "\n  --raw   no-aliases register names\n"


def main():
    try:
        if len(sys.argv) < 3 or sys.argv[1] in ('-h', '--help'): raise ValueError('expected ADDR SIZE')
        addr, size = int(sys.argv[1], 0), int(sys.argv[2], 0)
    except ValueError as e:
        sys.stderr.write('usage error: %s\n%s' % (e, USAGE)); sys.exit(0 if sys.argv[1:2] in (['-h'], ['--help']) else 2)
    d = open(os.environ.get('ORIG', 'orig/SLPS_256.60'), 'rb').read()[addr - 0xFFF00:addr - 0xFFF00 + size]
    with tempfile.TemporaryDirectory() as t:
        p = os.path.join(t, 'x.bin'); open(p, 'wb').write(d)
        r = subprocess.run(['mips64-linux-gnu-objdump', '-EL', '-m', 'mips:5900', '-b', 'binary', '-D', *(['-z'] if '--raw' in sys.argv else []),
            '-M', 'no-aliases,gpr-names=32' if '--raw' in sys.argv else 'gpr-names=32', '--adjust-vma=0x%x' % addr, p],
            capture_output=True, text=True)
    if r.returncode:
        sys.stderr.write('TOOLING ERROR: objdump failed (%d): %s\n' % (r.returncode, r.stderr.strip())); sys.exit(3)
    sys.stdout.write(r.stdout)


if __name__ == '__main__':
    main()
