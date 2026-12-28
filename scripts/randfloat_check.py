#!/usr/bin/env python3
"""rand_unitFloat (0x19F120): the port's float division against the original's soft double, for every possible rand output
(docs/PORT.md 'Float table').

    python3 -I scripts/randfloat_check.py [JOBS]     exit 0 all 1000000 equal, 1 a difference

The original computes `(float)(rand() % 1000000) / 1000000.0` in the soft double: cvt.s.w, __extendsfdf2 (0x1224C0), __divdf3
by 1e6 (0x122C28), __truncdfsf2 (0x123048). rand() is (state >> 32) & 0x7FFFFFFF, so the dividend is 0..999999. gcc narrows
the port's expression to a float division: __ee_floatsisf, then __ee_divsf3 by 0x49742400 (port/ps2rt/eefloat.c, built with
the current float table). This runs the original's three helpers in ee.py (their MIPS code, no model) and the port's two
calls through ctypes for every dividend."""
import ctypes, os, struct, subprocess, sys, multiprocessing as mp
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(R, 'scripts', 'mipsdiff'))
import ee
SO = os.path.join(R, 'build', 'eefloat', 'eefloat-randcheck.so')

def ram():
    b = open(os.path.join(R, 'orig/SLPS_256.60'), 'rb').read(); m = bytearray(ee.RAM_SIZE)
    phoff, phnum = struct.unpack_from('<I', b, 28)[0], struct.unpack_from('<H', b, 44)[0]
    for i in range(phnum):
        t, off, va, _, fsz, _, _, _ = struct.unpack_from('<8I', b, phoff + 32 * i)
        if t == 1: m[va:va + fsz] = b[off:off + fsz]
    return m

def work(rng):
    e = ee.EE(ram()); e.code_ranges = [(0x100000, 0x3D4700)]; e.max_steps = 10 ** 12
    L = ctypes.CDLL(SO); u32 = ctypes.c_uint32
    L.__ee_divsf3.argtypes = [u32, u32]; L.__ee_divsf3.restype = u32
    L.__ee_floatsisf.argtypes = [ctypes.c_int32]; L.__ee_floatsisf.restype = u32
    bad = []
    for r in range(*rng):
        e.call(0x1224C0, fargs=(ee.q2f(ee.Fraction(r)),))             # cvt.s.w (exact), __extendsfdf2
        e.call(0x122C28, args=(e.gpr[2], 0x412E848000000000))        # __divdf3 by 1e6
        q = e.gpr[2]; e.call(0x123048, args=(q,))                   # __truncdfsf2
        port = L.__ee_divsf3(L.__ee_floatsisf(r), 0x49742400)
        if e.fpr[0] != port: bad.append((r, e.fpr[0], port, q))
    return bad

def main():
    jobs = int(sys.argv[1]) if len(sys.argv) > 1 else min(8, os.cpu_count() or 1)
    os.makedirs(os.path.dirname(SO), exist_ok=True)
    inc = os.path.join(R, 'build', 'eefloat', 'randcheck_table.inc')
    subprocess.run([sys.executable, '-I', os.path.join(R, 'scripts', 'eefloat_table_c.py'), inc], check=True)
    fr = os.path.join(R, 'build', 'eefloat', 'frames.c'); open(fr, 'w').write('unsigned port_frames;\n')
    subprocess.run(['gcc', '-O2', '-shared', '-fPIC', '-o', SO, os.path.join(R, 'port/ps2rt/eefloat.c'), fr, '-DEEFLOAT_TABLE_INC="%s"' % inc], check=True)
    N = 1000000; step = -(-N // jobs)
    with mp.Pool(jobs) as p: res = p.map(work, [(i, min(N, i + step)) for i in range(0, N, step)])
    bad = [x for r in res for x in r]
    print('rand_unitFloat: %d of %d rand outputs differ between the original (soft double) and the port (float)' % (len(bad), N))
    for x in bad[:10]: print('  r %d: original %08X, port %08X (double quotient %016X)' % x)
    return 1 if bad else 0

if __name__ == '__main__': sys.exit(main())
