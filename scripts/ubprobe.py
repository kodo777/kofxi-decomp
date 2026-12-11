#!/usr/bin/env python3
"""Residue probe for parked rows: does the saved attempt match the target under some other b198 stack residue?

    python3 -I scripts/ubprobe.py [ADDR|UNIT ...] [-j N] [--all-nonmatching]

Background (docs/PRIOR-ART-2.md): mwccps2.exe b198 leaves two fields of an instruction operand (rclass byte, flags halfword) as stack
residue in the function at 0x4D0000 (memory-operand path 0x4D006F, immediate path 0x4D00A4; found by sozud/mwcc-decomp), and copy
propagation tests `flags & 8`. The residue is part of a stale pointer, so it moves with the process layout: environment size (gap.sh's
GAP_ENV_PAD), argv, source file size. The native compiler (MWCC=native) takes 0 there, or replays a recorded sequence
(MWCCPS2_B119_RESIDUE=FILE, one "kind rclass flags" hex triple per operand).

Per unit (default: the parked/deferred queue rows with a nonmatching/ attempt):
1. runs mwccps2.exe exactly as gap.sh does (same argv and environment lengths, size-floor copy, per-unit pad) under ptrace and records
   the residue words read at the two addresses (our own recorder, below);
2. replays them into the native and checks the object is the exe's (else the row is SKIPPED: the model does not cover it);
3. builds variants with the native, all on bit 3 of the flags (the only bit found to matter: bits 0-15 and rclass tested on 4 units):
   each operand's bit flipped alone, starting from the exe's residue, from all clear and from all set (the effect needs several operands
   together), and 64 random assignments at densities 0.1/0.5/0.9 (UBPROBE_RANDOM, seeded by the unit name), plus all 0 and all 8; scores each new object against build/target/<unit>.o with objdiff
   (the fn.py check metric; identical objects are scored once).
Writes build/ubprobe/report.tsv: unit, operands, exe %, best variant %, variants reaching it (N = flip from the exe residue, zN / eN
from all clear / all set, rQ_N random), all-0 %, all-8 %, verdict, note (how many single flips change the
object at all, and how many distinct objects they give):
  RESIDUE_MATCH  some residue gives 100%: the C is right, the original build had another layout (try pads/sizes with the exe)
  RESIDUE_GAIN   a flip scores higher than the exe but below 100%
  NO_EFFECT      no flip changes the score upward
  MATCHED        the exe build already matches (a matched unit given by hand)
  SKIPPED        replay did not reproduce the exe object (or a build failed)
Read-only for the repo (build/ubprobe/ only). Linux x86-64 with ptrace allowed on a child (yama ptrace_scope <= 1).
"""
import ctypes, json, os, re, shutil, subprocess, sys, tempfile, hashlib
from concurrent.futures import ProcessPoolExecutor, as_completed

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
BUILD = 'mwcps2-3.0.1b198-051011'
BP4, BP3 = 0x4D006F, 0x4D00A4      # b198: operand kind 4 (word at esp), kind 3 (word at esp+0x18)
OUT = 'build/ubprobe'
H = hashlib.md5(R.encode()).hexdigest()[:12]
L, L2 = '/tmp/kg-' + H, '/tmp/kz-' + H
FL = 4096
RANDOM = int(os.environ.get('UBPROBE_RANDOM', '64'))   # random bit-3 assignments per unit, besides the single flips


# ---------- ptrace recorder (x86-64 host, wibo runs the 32-bit PE in the traced process) ----------
libc = ctypes.CDLL(None, use_errno=True)
libc.ptrace.restype = ctypes.c_long
libc.ptrace.argtypes = [ctypes.c_long, ctypes.c_long, ctypes.c_void_p, ctypes.c_void_p]
TRACEME, PEEKDATA, POKEDATA, CONT, SINGLESTEP, GETREGS, SETREGS, SYSCALL = 0, 2, 5, 7, 9, 12, 13, 24
RIP, RSP = 16, 19   # user_regs_struct indices


def record(argv, env):
    """Run argv under ptrace; return the list of (kind, rclass, flags) read at BP4/BP3, in order."""
    pid = os.fork()
    if pid == 0:
        try:
            libc.ptrace(TRACEME, 0, None, None)
            fd = os.open('/dev/null', os.O_RDWR)
            for k in (0, 1, 2):
                os.dup2(fd, k)
            os.execve(argv[0], argv, env)
        finally:
            os._exit(127)
    os.waitpid(pid, 0)
    peek = lambda a: libc.ptrace(PEEKDATA, pid, ctypes.c_void_p(a), None) & 0xFFFFFFFFFFFFFFFF
    poke = lambda a, v: libc.ptrace(POKEDATA, pid, ctypes.c_void_p(a), ctypes.c_void_p(v))
    # wait (syscall by syscall) until the image is mapped and filled at the breakpoint addresses
    while True:
        libc.ptrace(SYSCALL, pid, None, None)
        _, st = os.waitpid(pid, 0)
        if os.WIFEXITED(st) or os.WIFSIGNALED(st):
            return None
        ctypes.set_errno(0)
        v = peek(BP4)
        if ctypes.get_errno() == 0 and v:
            break
    orig = {a: peek(a) for a in (BP4, BP3)}
    for a in orig:
        poke(a, (orig[a] & ~0xFF) | 0xCC)
    seq = []
    libc.ptrace(CONT, pid, None, None)
    while True:
        _, st = os.waitpid(pid, 0)
        if os.WIFEXITED(st) or os.WIFSIGNALED(st):
            break
        sig = os.WSTOPSIG(st)
        if sig != 5:
            libc.ptrace(CONT, pid, None, ctypes.c_void_p(sig))
            continue
        regs = (ctypes.c_ulonglong * 27)()
        libc.ptrace(GETREGS, pid, None, ctypes.byref(regs))
        at = (regs[RIP] - 1) & 0xFFFFFFFF
        if at not in orig:   # a trap that is not ours
            libc.ptrace(CONT, pid, None, None)
            continue
        esp = regs[RSP] & 0xFFFFFFFF
        kind = 4 if at == BP4 else 3
        w = peek(esp + (0 if kind == 4 else 0x18)) & 0xFFFFFFFF
        seq.append((kind, (w >> 8) & 0xFF, (w >> 16) & 0xFFFF))
        regs[RIP] -= 1
        libc.ptrace(SETREGS, pid, None, ctypes.byref(regs))
        poke(at, orig[at])
        libc.ptrace(SINGLESTEP, pid, None, None)
        os.waitpid(pid, 0)
        poke(at, (orig[at] & ~0xFF) | 0xCC)
        libc.ptrace(CONT, pid, None, None)
    return seq


# ---------- the gap.sh-equivalent command line ----------
def pads():
    d = {}
    if os.path.exists('config/gap_pad.tsv'):
        for l in open('config/gap_pad.tsv'):
            c = l.rstrip('\n').split('\t')
            if len(c) >= 2 and c[1].isdigit():
                d.setdefault(c[0], int(c[1]))
    return d


def small_units():
    if not os.path.exists('config/size_small.txt'):
        return set()
    return {l.split('#')[0].strip() for l in open('config/size_small.txt')} - {''}


PADS, SMALL = pads(), small_units()


def gap_cmd(rel, out, exe=True):
    """argv/env exactly as scripts/gap.sh builds them (mwccgap compiles a pure-C file in place, -o into a tmpXXXXXXXX dir)."""
    unit = os.path.basename(rel)[:-2]
    src = L + '/' + rel
    if os.path.getsize(rel) < FL and unit not in SMALL:
        if exe:   # once per unit (the exe record runs first): creates/refreshes the size-floor copy and the symlinks
            subprocess.run(['scripts/gap.sh', BUILD, rel, out + '.warm.o', '-O4,p', '-i', R + '/src', '-i', R + '/include'],
                           capture_output=True)
        src = L2 + '/' + rel
    pad = 'x' * PADS.get(unit, 930)
    flags = ['-c', '-i', L + '/calib/gap', '-lang', 'c', '-sdatathreshold', '0', '-O4,p', '-i', L + '/src', '-i', L + '/include']
    if exe:
        argv = [L + '/tools/bin/wibo', L + '/tools/compilers/%s/mwccps2.exe' % BUILD] + flags + ['-o', out, src]
        env = {'PATH': '/usr/local/bin:/usr/bin:/bin', 'HOME': '/nonexistent', 'GAP_PAD': pad}
    else:
        argv = [L + '/tools/compilers/%s/mwccps2.native' % BUILD] + flags + ['-o', out, src]
        env = {'PATH': '/usr/bin:/bin'}
    return argv, env


def native(rel, seq, out):
    argv, env = gap_cmd(rel, out, exe=False)
    f = out + '.seq'
    with open(f, 'w') as h:
        h.write(''.join('%x %x %x\n' % s for s in seq))
    env['MWCCPS2_B119_RESIDUE'] = f
    if os.path.exists(out):
        os.unlink(out)
    subprocess.run(argv, env=env, capture_output=True, timeout=120)
    return os.path.exists(out)


def pct(obj, unit):
    t = 'build/target/%s.o' % unit
    if not (os.path.exists(obj) and os.path.exists(t)):
        return None
    d = subprocess.run(['tools/bin/objdiff-cli', 'diff', '-1', t, '-2', obj, '-o', '-', '--format', 'json'], capture_output=True, text=True)
    if d.returncode:
        return None
    j = json.loads(d.stdout)
    F = [s for s in j['left']['symbols'] if s.get('kind') == 'SYMBOL_FUNCTION' and int(s.get('size') or 0)]
    if not F or any(s.get('match_percent') is None for s in F):
        return None
    return sum(s['match_percent'] * int(s['size']) for s in F) / sum(int(s['size']) for s in F)


def same(a, b):
    return os.path.exists(a) and os.path.exists(b) and open(a, 'rb').read() == open(b, 'rb').read()


def probe(rel):
    unit = os.path.basename(rel)[:-2]
    d = os.path.join(OUT, unit); os.makedirs(d, exist_ok=True)
    t = tempfile.mkdtemp(prefix='tmp', dir='/tmp')   # same length as mwccgap's TemporaryDirectory names
    try:
        exe_o = t + '/result.o'
        argv, env = gap_cmd(rel, exe_o)
        seq = record(argv, env)
        if not seq or not os.path.exists(exe_o):
            return unit, 0, None, None, '', None, None, 'SKIPPED', 'exe/record failed'
        shutil.move(exe_o, d + "/exe.o")
        if not native(rel, seq, d + '/replay.o') or not same(d + '/exe.o', d + '/replay.o'):
            return unit, len(seq), pct(d + '/exe.o', unit), None, '', None, None, 'SKIPPED', 'replay != exe'
        base = pct(d + '/exe.o', unit)
        best, who, seen, changed = base, [], {hashlib.sha256(open(d + '/exe.o', 'rb').read()).hexdigest(): base}, 0
        import random
        rnd = random.Random(unit)
        def b3(fl, on): return (fl & ~8) | (8 if on else 0)
        bases = [('', seq), ('z', [(k, rc, b3(fl, 0)) for k, rc, fl in seq]), ('e', [(k, rc, b3(fl, 1)) for k, rc, fl in seq])]
        variants = [(tag + str(i), [(k, rc, fl ^ 8) if j == i else (k, rc, fl) for j, (k, rc, fl) in enumerate(b)])
                    for tag, b in bases for i in range(len(seq))]
        variants += [('r%g_%d' % (q, n), [(k, rc, b3(fl, rnd.random() < q)) for k, rc, fl in seq])
                     for q in (0.1, 0.5, 0.9) for n in range(RANDOM // 3)]
        for i, s in variants:
            o = d + '/flip.o'
            if not native(rel, s, o):
                continue
            hsh = hashlib.sha256(open(o, 'rb').read()).hexdigest()
            if hsh not in seen:          # objdiff only for an object not seen yet (most flips change nothing)
                seen[hsh] = pct(o, unit)
            p = seen[hsh]
            if hsh != next(iter(seen)):
                changed += 1
            if p is None:
                continue
            if p > best + 1e-9:
                best, who = p, [i]
                shutil.copy(o, d + '/best.o')
            elif who and abs(p - best) < 1e-9:
                who.append(i)
        z = pct(d + '/z.o', unit) if native(rel, [(k, rc, 0) for k, rc, _ in seq], d + '/z.o') else None
        e = pct(d + '/e.o', unit) if native(rel, [(k, rc, 8) for k, rc, _ in seq], d + '/e.o') else None
        if base is None:
            return unit, len(seq), None, None, '', z, e, 'SKIPPED', 'exe object not scorable against the target'
        top = max(x for x in (best, z, e, base) if x is not None)
        v = 'MATCHED' if (base or 0) >= 99.9999 else 'RESIDUE_MATCH' if top >= 99.9999 else 'RESIDUE_GAIN' if top > (base or 0) + 1e-9 else 'NO_EFFECT'
        return unit, len(seq), base, best, ','.join(map(str, who[:8])), z, e, v, '%d of %d variants change the object, %d distinct objects' % (changed, len(variants), len(seen))
    finally:
        subprocess.run(['rm', '-rf', t])


def main():
    args = [a for a in sys.argv[1:]]
    j = 8
    if '-j' in args:
        i = args.index('-j'); j = int(args[i + 1]); del args[i:i + 2]
    if any(a.startswith('-') and a != '--all-nonmatching' for a in args):
        sys.exit(__doc__)
    if '--all-nonmatching' in args:
        rels = sorted('nonmatching/' + f for f in os.listdir('nonmatching') if f.endswith('.c'))
    elif args:
        rels = []
        for a in args:
            u = a if a.startswith('fun_') else 'fun_%08x' % int(a, 16)
            rels.append('nonmatching/%s.c' % u if os.path.exists('nonmatching/%s.c' % u) else 'src/%s.c' % u)
    else:
        st = {}
        for l in open('docs/QUEUE.md'):
            c = [x.strip() for x in l.split('|')]
            if len(c) > 9 and c[1].isdigit():
                st[int(c[2], 16)] = c[8]
        rels = ['nonmatching/fun_%08x.c' % a for a, s in sorted(st.items())
                if s in ('parked', 'deferred') and os.path.exists('nonmatching/fun_%08x.c' % a)]
    os.makedirs(OUT, exist_ok=True)
    subprocess.run([sys.executable, '-I', 'scripts/gen_target_objs.py'], capture_output=True)
    f2 = lambda x: '-' if x is None else '%.2f' % x
    rows = []
    with ProcessPoolExecutor(j) as ex:
        for fut in as_completed([ex.submit(probe, r) for r in rels]):
            try:
                r = fut.result()
            except Exception as ex_:   # one row's failure must not end the run
                r = ('?', 0, None, None, '', None, None, 'SKIPPED', 'error: %s' % ex_)
            rows.append(r)
            print('%-14s ops %4d exe %6s flip %6s [%s] all0 %6s all8 %6s  %s %s' % (r[0], r[1], f2(r[2]), f2(r[3]), r[4], f2(r[5]), f2(r[6]), r[7], r[8]), flush=True)
    rows.sort()
    with open(OUT + '/report.tsv', 'w') as f:
        f.write('unit\toperands\texe_pct\tbest_flip_pct\tflips\tall0_pct\tall8_pct\tverdict\tnote\n')
        for r in rows:
            f.write('\t'.join([r[0], str(r[1]), f2(r[2]), f2(r[3]), r[4], f2(r[5]), f2(r[6]), r[7], r[8]]) + '\n')
    c = {}
    for r in rows:
        c[r[7]] = c.get(r[7], 0) + 1
    print('%d units: %s' % (len(rows), ', '.join('%s %d' % kv for kv in sorted(c.items()))))


if __name__ == '__main__':
    main()
