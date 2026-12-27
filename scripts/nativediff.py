#!/usr/bin/env python3
"""Native-vs-original check of matched functions on the port's own state (docs/PORT.md 'Native checks').

  python3 -I scripts/nativediff.py DIR [--exe build/port-probe/kofxi] [--json build/port-probe/obj/port/probe_gen.json] [-v]

DIR holds a probe build's captures (port/tools/probe.c: NAME-K.before.raw, NAME-K.after, NAME-K.txt, calls.log). For each
capture the original MIPS function runs in ee.py (scripts/mipsdiff) from the before image, its host code pointers translated
back to MIPS addresses (scripts/portsnap.py's rule), with the captured arguments in the EE registers; its writes and result
are compared with what the native call wrote and returned. The writes compared are the arena and scratchpad bytes either side
changed (the EE stack window below the entry sp and the port's own stack are not in them); a native word holding a host
function start counts as that function's MIPS address. A function's result is compared at its C width (short: 16 bits).

Each capture's verdict: same, DIFF (memory: count and first bytes; result), or not compared (the original faulted, used
hardware, an argument points into the port's stack, ...). Captures are listed in call order (frame, then depth: an inner call
first); `first difference` names the earliest capture that differs while every capture nested inside it is the same: the
function whose own code differs on that input. Exit 0 all compared captures the same, 1 a difference, 2 usage.
The comparison is on the port's state, not the PS2's: it finds functions whose native build behaves differently (UB, long
width, signedness, float conversion, struct layout); it says nothing about state that was already wrong when they ran."""
import json, os, re, struct, subprocess, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(R, 'scripts', 'mipsdiff'))
sys.dont_write_bytecode = True
import mipsdiff as MD                                     # noqa: E402
import ee                                                 # noqa: E402

ARENA_LO, ARENA_SZ, SPR_AT, SPR_SZ = 0x100000, 0x1F00000, 0x70000000, 0x4000
PORT_STACK = (0x5F000000, 0x6F800000)
WIDTH = {'i8': 8, 'u8': 8, 'i16': 16, 'u16': 16, 'i32': 32, 'u32': 32, 'ptr': 32, 'i64': 64, 'u64': 64}


def host_map(exe):
    sy = {}
    for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
        m = re.match(r'(\w+)\s*=\s*0x([0-9A-Fa-f]+)', l)
        if m: sy[m.group(1)] = int(m.group(2), 16)
    host = {}
    for l in subprocess.run(['nm', exe], capture_output=True, text=True, check=True).stdout.splitlines():
        p = l.split()
        if len(p) == 3 and p[1] in 'Tt':
            m = re.match(r'(?:FUN|func)_([0-9A-Fa-f]{8})$', p[2])
            mips = int(m.group(1), 16) if m else sy.get(p[2])
            if mips is not None: host[int(p[0], 16)] = mips
    return host


def read_after(path):
    d, b, o = {}, open(path, 'rb').read(), 0
    while o < len(b):
        a, n = struct.unpack_from('<II', b, o); o += 8
        for k in range(n): d[a + k] = b[o + k]
        o += n
    return d


def read_txt(path):
    t = {}
    for l in open(path):
        k, _, v = l.rstrip('\n').partition('\t'); t[k] = v
    t['args'] = [int(x, 16) for x in t['args'].split('\t')]
    return t


def sx(v, b): v &= (1 << b) - 1; return v - (1 << b) if v >> (b - 1) else v


def ee_args(params, words):
    """(integer register values, float register bit patterns) or None for a parameter list this cannot place"""
    ia, fa, w = [], [], 0
    for k in params:
        if k == '...': return None
        if k in ('f32',): fa.append(words[w]); w += 1
        elif k == 'f64': return None                       # (soft double on the EE: two words in one register; not yet)
        elif k in ('i64', 'u64'): ia.append(words[w] | words[w + 1] << 32); w += 2
        else:
            v = words[w]; w += 1
            b = WIDTH.get(k, 32)
            v = sx(v, b) if k.startswith('i') else v & ((1 << b) - 1)
            ia.append(v & 0xFFFFFFFFFFFFFFFF if v >= 0 else (v + (1 << 64)))
    if len(ia) > 8 or len(fa) > 8: return None
    return ia, fa


def translate(before, host, img):
    """host code pointers -> MIPS addresses in a before image (portsnap.py's rule: a host function start that differs from the
    ELF's load image)"""
    d = bytearray(before)
    for o in range(MD.CODE_HI - 0x100000, len(d) - 3, 4):
        w = struct.unpack_from('<I', d, o)[0]
        if w in host and not (o + 4 <= len(img) and img[o:o + 4] == d[o:o + 4]): struct.pack_into('<I', d, o, host[w])
    return d


def compare_one(dirp, name, k, info, host, img, verbose):
    base = os.path.join(dirp, '%s-%d' % (name, k))
    t = read_txt(base + '.txt'); fn = info[name]
    before = open(base + '.before.raw', 'rb').read()
    tr = translate(before, host, img)
    tmp = base + '.base.bin'
    open(tmp, 'wb').write(tr)
    try:
        ram, spr = MD.base_image(tmp)
    finally:
        os.unlink(tmp)
    a = ee_args(fn['params'], t['args'])
    if a is None: return t, 'not compared', 'parameter list not placed (%s)' % ' '.join(fn['params'])
    ia, fa = a
    if any(PORT_STACK[0] <= (v & 0xFFFFFFFF) < PORT_STACK[1] for v in ia):
        return t, 'not compared', 'an argument points into the port\'s stack (0x%X)' % next(v for v in ia if PORT_STACK[0] <= (v & 0xFFFFFFFF) < PORT_STACK[1])
    mach = MD.Machine(ram, spr, bytearray(ee.EXT_SIZE))
    r = mach.run(fn['mips'], ia, fa)
    if r.status != 'ok': return t, 'not compared', 'original: %s %s' % (r.status, r.detail)
    after = read_after(base + '.after')
    # native host code pointers in written words -> MIPS
    nat = dict(after)
    for wa in sorted({x & ~3 for x in after}):
        if wa < ARENA_LO: continue
        bs = [nat.get(wa + j, before[wa + j - ARENA_LO] if wa + j < ARENA_LO + ARENA_SZ else 0) for j in range(4)] if wa < ARENA_LO + ARENA_SZ else None
        if bs is None: continue
        w = int.from_bytes(bytes(bs), 'little')
        if w in host:
            for j, b_ in enumerate(host[w].to_bytes(4, 'little')): nat[wa + j] = b_
    def orig_byte(x):
        if x in r.mem: return r.mem[x]
        return mach.byte(x, None)
    def nat_byte(x):
        if x in nat: return nat[x]
        if ARENA_LO <= x < ARENA_LO + ARENA_SZ: return tr[x - ARENA_LO]
        if SPR_AT <= x < SPR_AT + SPR_SZ: return tr[ARENA_SZ + x - SPR_AT]
        return None
    diffs = []
    for x in sorted(set(r.mem) | set(nat)):
        if MD.STACK_SP - MD.STACK_WINDOW <= x < MD.STACK_SP + 0x400: continue
        o_, n_ = orig_byte(x), nat_byte(x)
        if n_ is None: continue
        if o_ != n_: diffs.append((x, o_, n_))
    why = []
    if diffs:
        x, o_, n_ = diffs[0]
        why.append('memory: %d bytes differ, first at 0x%X (original %02X, native %02X)%s' % (len(diffs), x, o_, n_,
                   '; ' + ' '.join('0x%X:%02X/%02X' % d for d in diffs[1:8]) if verbose and len(diffs) > 1 else ''))
    rk = fn['ret']
    eax = int(t['eax'], 16); edx = int(t['edx'], 16)
    if rk in WIDTH and rk not in ('i64', 'u64'):
        b = WIDTH[rk]; ov, nv = r.regs['v0'] & ((1 << b) - 1), eax & ((1 << b) - 1)
        if ov != nv: why.append('result: original 0x%X, native 0x%X (%s)' % (ov, nv, rk))
    elif rk in ('i64', 'u64'):
        ov = r.regs['v0'] & 0xFFFFFFFFFFFFFFFF; nv = eax | edx << 32
        if ov != nv: why.append('result: original 0x%X, native 0x%X (%s)' % (ov, nv, rk))
    elif rk == 'f32':
        fb = int(t['fret'].split()[-1], 16)
        nv = struct.unpack('<I', struct.pack('<f', struct.unpack('<d', fb.to_bytes(8, 'little'))[0]))[0]
        if r.regs['f0'] & 0xFFFFFFFF != nv: why.append('result: original f0 0x%08X, native 0x%08X' % (r.regs['f0'], nv))
    return t, ('DIFF' if why else 'same'), '; '.join(why)


def main(a):
    if not a or a[0].startswith('-'): print(__doc__, file=sys.stderr); return 2
    dirp = a[0]; opts = {}
    i = 1
    while i < len(a):
        if a[i] in ('--exe', '--json') and i + 1 < len(a): opts[a[i]] = a[i + 1]; i += 2
        elif a[i] == '-v': opts['-v'] = True; i += 1
        else: print(__doc__, file=sys.stderr); return 2
    exe = opts.get('--exe', os.path.join(R, 'build/port-probe/kofxi'))
    info = json.load(open(opts.get('--json', os.path.join(R, 'build/port-probe/obj/port/probe_gen.json'))))
    host = host_map(exe)
    img = open(os.path.join(R, 'orig/SLPS_256.60'), 'rb').read()[0x100:]
    caps = []
    for f in sorted(os.listdir(dirp)):
        m = re.match(r'(\w+)-(\d+)\.txt$', f)
        if m and m.group(1) in info: caps.append((m.group(1), int(m.group(2))))
    res = []
    for name, k in caps:
        t, v, why = compare_one(dirp, name, k, info, host, img, opts.get('-v'))
        res.append((int(t['frame']), -int(t['depth']), name, k, v, why, t.get('nested', '')))
    res.sort()
    for fr, nd, name, k, v, why, nest in res:
        print('%5d  depth %d  %-32s %-12s %s' % (fr, -nd, '%s-%d' % (name, k), v, why))
    bad = [x for x in res if x[4] == 'DIFF']
    first = None
    for x in bad:
        nested = set(filter(None, x[6].split(',')))
        inner_bad = [y for y in bad if y is not x and y[0] == x[0] and y[1] < x[1] and y[2] in nested]
        if not inner_bad: first = x; break
    nc = sum(1 for x in res if x[4] == 'not compared')
    print('nativediff: %d captures: %d same, %d differ, %d not compared%s' % (len(res), len(res) - len(bad) - nc, len(bad), nc,
          '; first difference: %s-%d (frame %d): %s' % (first[2], first[3], first[0], first[5]) if first else ''))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
