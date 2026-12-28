#!/usr/bin/env python3
"""The constructed-roll test (docs/PORT.md 'Roll check'; port/tools/probe.c PORT_ROLLTEST; run by scripts/native_fight.sh).

  rolltest.py pick       FRAME,N,R,IDX for PORT_ROLLTEST: a recorded console roll exception (config/eefloat_rolls.txt, fs = n,
                         the order of every roll product in the original) whose truncated product differs from the model's,
                         picked by property (the first such entry with N < 65536), FRAME = ROLL_FRAME
  rolltest.py check DIR  DIR/rolltest.txt (the port's stored value) against the console's (u16)(N * x) and the model's; nativediff
                         compares the capture with the original in ee.py separately (bullet_cmdSetVarRandom-1)
Exit 0 pass, 1 the stored value is not the console's, 2 usage or no entry qualifies (no full console record: skipped by the
caller), 3 no capture."""
import math, os, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(R, 'scripts', 'mipsdiff'))
import eetable as T, ee

ROLL_FRAME, ROLL_IDX = 200, 3


def entries():
    rl = T.rolls()
    if not rl: return None
    out = []
    for (order, n, r), bits in sorted(rl.exc.items(), key=lambda kv: (kv[0][1], kv[0][2])):
        if order != 'fs=n' or n >= 65536: continue
        x = T.model_div(T.cvt(r), T.RAND_DIV); m = T.model_mul(T.cvt(n), x)
        hw, md = math.floor(ee.f2q(bits)), math.floor(ee.f2q(m))
        if hw != md: out.append((n, r, bits, m, hw, md))
    return out


def main(a):
    if a[:1] == ['pick'] and len(a) == 1:
        e = entries()
        if not e: print('rolltest: no recorded fs = n roll exception that changes the integer (config/eefloat_rolls.txt)', file=sys.stderr); return 2
        n, r = e[0][:2]; print('%d,%d,%d,%d' % (ROLL_FRAME, n, r, ROLL_IDX)); return 0
    if a[:1] == ['check'] and len(a) == 2:
        p = os.path.join(a[1], 'rolltest.txt')
        if not os.path.exists(p): print('rolltest: no %s (the call did not run)' % p); return 3
        f = open(p).read().split(); d = dict(zip(f[::2], f[1::2]))
        n, r, v = int(d['n']), int(d['r']), int(d['stored'])
        e = [x for x in (entries() or []) if x[:2] == (n, r)]
        if not e: print('rolltest: n %d r %d is not a recorded exception' % (n, r)); return 2
        _, _, bits, m, hw, md = e[0]
        ok = v == hw & 0xFFFF
        print('rolltest: bullet_cmdSetVarRandom n %d r %d: stored %d; console %08X -> %d, model %08X -> %d: %s'
              % (n, r, v, bits, hw, m, md, 'the console\'s value' if ok else 'NOT the console\'s value'))
        return 0 if ok else 1
    print(__doc__, file=sys.stderr); return 2


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
