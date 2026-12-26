"""Decide an uninitialised-stack-read row of config/port_uninit.tsv from real calls (docs/PORT.md): each logged call (a PORT_ARGLOG
run with PORT_ARGDUMP, so every tuple has its call-time arena; portsnap --stack2 bases next to the dumps) run on its own base,
original and attempt unmutated, stack fills none/0x00/0xFF. A read no real call reaches is `unused`; one a real call reaches is a
bug in the attempt (or, on the original side, needs what the PS2 leaves there).
usage: python3 -I scripts/mipsdiff/uninit_real.py UNIT FUNC ARGLOG_RUN_LOG DUMPDIR
The opaque library functions are the draw handlers' (FUN_00101150, FUN_001017f0, FUN_00102810); extend opq for others."""
import os, sys, re, collections
sys.path.insert(0, 'scripts/mipsdiff'); import mipsdiff as M
unit, fname, log, d = sys.argv[1:5]
src = 'nonmatching/%s.c' % unit; obj = os.path.join(M.OUT, 'obj', '%s_uninitp.o' % unit); M.compile_cw(src, obj)
calls = []
for l in open(log, errors='replace'):
    m = re.search(r'\[port +(\d+)\] arglog: %s ((?:0x[0-9A-F]+ ?){4}) \(arena at the call: \S+-(\d+)\.raw\)' % fname, l)
    if m: calls.append((int(m.group(1)), [int(x, 16) for x in m.group(2).split()], int(m.group(3))))
rtype, params = M.signature(src, fname); nint = sum(1 for p in params if p != 'f'); opc = M.sym_addr(fname)
opq = {0x101150: 'FUN_00101150', 0x1017F0: 'FUN_001017f0', 0x102810: 'FUN_00102810'}
tally = collections.Counter(); hits = []
for fr, t, k in calls:
    b = os.path.join(d, '%s-%d.bin' % (fname, k))
    ram, spr = M.base_image(b); ext = bytearray(M.EXT_SIZE); funcs, info = M.link(obj, ext, image=ram)
    mach = M.Machine(ram, spr, ext); apc = funcs[fname]
    mach.libmap = M.library_map([opc]); mach.opaque_hw = {}; mach.opaque_listed = {}
    for a, n in opq.items(): mach.opaque[a] = M.opaque_model(a, n)
    for fill in (None, 0, 0xFF):
        mem = {} if fill is None else {'stackfill': fill}
        ra = mach.run(opc, t[:nint], [], mem); rb = mach.run(apc, t[:nint], [], mem)
        tally[(ra.status, rb.status)] += 1
        for side, r in (('original', ra), ('attempt', rb)):
            if r.uninit: hits.append((fr, '0x%X' % t[0], fill, side, '0x%X' % r.uninit_pc))
        dd = M.differences(mach, ra, rb, rtype, mem)
        if dd: hits.append((fr, '0x%X' % t[0], fill, 'DIFF', dd[:2]))
print('%s: %d real calls (frames %d-%d), each on its own call-time base, x 3 stack fills' % (fname, len(calls), calls[0][0], calls[-1][0]))
for k, n in sorted(tally.items()): print('  original %s, attempt %s: %d runs' % (k[0], k[1], n))
print('  uninitialised reads / differences: %d' % len(hits))
for h in hits[:20]: print('   ', h)
