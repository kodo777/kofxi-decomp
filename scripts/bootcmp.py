#!/usr/bin/env python3
"""Boot-state comparison for port M0 step 6 (docs/PORT.md): the port's arena at the N-th sceGsSyncV call
(`build/port/kofxi --attempts --dump-at N OUT`) against a PCSX2 snapshot paused on the same call (mipsdiff.py snapshot).

usage: python3 -I scripts/bootcmp.py PCSX2.bin PORT.bin [-v]

Both images: RAM 0x100000-0x2000000, then the 16 KB scratchpad. Each differing aligned word is classified:
  translated  the port holds a host function whose MIPS address (FUN_xxxxxxxx, func_XXXXXXXX of merged units, or config/symbol_addrs.txt) is the PS2 word:
              a relocated code pointer or a callback the game stored
  stack       the port holds an address in its game stack (0x6F000000-0x6F800000, port/ps2rt/ps2rt.c GAME_STACK) and the PS2 an
              address in the EE stack (0x1F80000-0x2000000: crt0's SetupThread, stack -1, size 0x80000): game code stored the
              address of a local; frames differ in size between the two, so the words cannot be compared (docs/PORT.md
              'Determinism'). Dumps made before the fixed stack (fb07c0053, 2026-12-24) hold host stack addresses (0xF...) instead.
  masked      inside a range of config/port_bootmask.tsv (kind and reason listed; human-reviewed)
  library     the enclosing object (the nearest address code refers to, lui + offset) is referenced only by library code
              (outside the game ranges): a library work area the port does not emulate; listed per owning function
  GAME        anything else: a game global that differs. M0 needs none.
Exit 0 when no GAME word differs, 1 otherwise, 2 on usage errors.
"""
import bisect, collections, os, re, struct, subprocess, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RAM_LO, RAM_HI, SPR = 0x100000, 0x2000000, 0x70000000
GAME = ((0x12E830, 0x1A8250), (0x2FDFF0, 0x358400))      # game code (scripts/actorcensus.py); the rest is library code
CODE_HI = 0x358400
PORT_STACK = (0x6F000000, 0x6F800000)   # the port's game stack (port/ps2rt/ps2rt.c GAME_STACK_LO/SZ)
EE_STACK = (0x1F80000, 0x2000000)       # crt0: SetupThread(stack -1, size 0x80000): the top 512 KB of RAM

def die(m, c=2): print(m, file=sys.stderr); sys.exit(c)

def addr_of(o): return RAM_LO + o if o < RAM_HI - RAM_LO else SPR + o - (RAM_HI - RAM_LO)

def masks():
    out = []
    for l in open(os.path.join(R, 'config/port_bootmask.tsv')):
        if l.startswith('#') or not l.strip(): continue
        lo, hi, kind, why = l.rstrip('\n').split('\t')[:4]
        out.append((int(lo, 16), int(hi, 16), kind, why))
    return out

def host_functions(exe):
    out = {}
    for l in subprocess.run(['nm', exe], capture_output=True, text=True, check=True).stdout.splitlines():
        p = l.split()
        if len(p) == 3 and p[1] in 'Tt': out.setdefault(int(p[0], 16), p[2])
    return out

def symbols():
    out = {}
    for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
        m = re.match(r'(\w+)\s*=\s*0x([0-9A-Fa-f]+)', l)
        if m: out[m.group(1)] = int(m.group(2), 16)
    return out

def data_refs(elf):
    """data address -> (set of 'game'/'lib', set of referencing code addresses): lui hi + a 16-bit offset (addiu, ori, loads,
    stores) within 40 instructions of the lui"""
    W = lambda a: struct.unpack_from('<I', elf, a - 0xFFF00)[0]
    sx = lambda v: v - 0x10000 if v & 0x8000 else v
    refs = {}; hi = {}; age = {}
    for pc in range(RAM_LO, CODE_HI, 4):
        w = W(pc); op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31
        for r in list(age):
            age[r] += 1
            if age[r] > 40: del age[r]; hi.pop(r, None)
        if op == 15: hi[rt] = (w & 0xFFFF) << 16; age[rt] = 0; continue
        a = None
        if rs in hi and (op in (9, 25) or 32 <= op <= 63): a = (hi[rs] + sx(w & 0xFFFF)) & 0xFFFFFFFF
        elif rs in hi and op == 13: a = hi[rs] | (w & 0xFFFF)
        if a is not None and (CODE_HI <= a < RAM_HI or SPR <= a < SPR + 0x4000):
            e = refs.setdefault(a, (set(), set()))
            e[0].add('game' if any(lo <= pc < hi_ for lo, hi_ in GAME) else 'lib'); e[1].add(pc)
    return refs

def main(argv):
    if len(argv) < 2 or argv[0].startswith('-'): die(__doc__)
    verbose = '-v' in argv
    ps2 = open(argv[0], 'rb').read(); port = open(argv[1], 'rb').read()
    if len(ps2) != len(port) or len(ps2) != RAM_HI - RAM_LO + 0x4000: die('both images must be %d bytes' % (RAM_HI - RAM_LO + 0x4000))
    elf = open(os.path.join(R, 'orig/SLPS_256.60'), 'rb').read()
    host = host_functions(os.path.join(R, 'build/port/kofxi'))
    sy = symbols(); byaddr = {v: k for k, v in sy.items()}
    def mips(n):
        m = re.match(r'(?:FUN_([0-9a-f]{8})|func_([0-9A-F]{8}))$', n)   # func_XXXXXXXX: a merged unit's splat name
        return int(m.group(1) or m.group(2), 16) if m else sy.get(n)
    mk = masks(); refs = data_refs(elf); ks = sorted(refs)
    libnames = {}
    for l in open(os.path.join(R, 'config/port_libnames.tsv')):
        p = l.split('\t')
        if p[0].startswith('0x'): libnames[int(p[0], 16)] = p[1]
    word = lambda d, o: struct.unpack_from('<I', d, o)[0]
    cnt = collections.Counter(); masked = collections.Counter(); lib = collections.defaultdict(list); game = []
    for c in range(0, len(ps2), 4096):
        if ps2[c:c + 4096] == port[c:c + 4096]: continue
        for o in range(c, c + 4096, 4):
            a_, b_ = word(ps2, o), word(port, o)
            if a_ == b_: continue
            x = addr_of(o)
            n = host.get(b_)
            if n is not None and mips(n) == a_: cnt['translated'] += 1; continue
            if PORT_STACK[0] <= b_ < PORT_STACK[1] and EE_STACK[0] <= a_ < EE_STACK[1]: cnt['stack'] += 1; continue
            m = next((m for m in mk if m[0] <= x < m[1]), None)
            if m: masked[m] += 1; cnt['masked'] += 1; continue
            i = bisect.bisect_right(ks, x) - 1
            k = ks[i] if i >= 0 else None
            if k is not None and refs[k][0] == {'lib'}:
                lib[k].append(x); cnt['library'] += 1; continue
            game.append((x, a_, b_, k)); cnt['GAME'] += 1
    print('boot-state comparison: %s (PCSX2) vs %s (port)' % (argv[0], argv[1]))
    print('  differing words: %d translated code pointers, %d stack addresses, %d masked, %d library work areas, %d GAME'
          % (cnt['translated'], cnt['stack'], cnt['masked'], cnt['library'], cnt['GAME']))
    print('  masked (config/port_bootmask.tsv):')
    for (lo, hi, kind, why), n in sorted(masked.items()): print('    0x%07X-0x%07X %-8s %5d words  %s' % (lo, hi, kind, n, why))
    fnames = dict((v, k) for k, v in sy.items() if RAM_LO <= v < CODE_HI); fnames.update(libnames); fs = sorted(fnames)
    owners = collections.Counter()
    for k, xs in lib.items():
        pc = min(refs[k][1]); f = fs[bisect.bisect_right(fs, pc) - 1]
        owners['%s (0x%X)' % (fnames[f], f)] += len(xs)
    print('  library work areas (referenced only by library code), by first referencing code:')
    for n, c in sorted(owners.items(), key=lambda t: -t[1])[:40 if not verbose else None]: print('    %5d words  %s' % (c, n))
    if game:
        print('  GAME globals that differ:')
        for x, a_, b_, k in game[:200]:
            print('    0x%07X ps2 %08X port %08X  (object 0x%X %s)' % (x, a_, b_, k or 0, byaddr.get(k, '')))
        return 1
    print('  no game global differs')
    return 0

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
