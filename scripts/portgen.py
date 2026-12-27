"""Port build generator (docs/PORT.md), called by port/Makefile.

  units                 print the game sources of the port build, one per line: src/*.c and nonmatching/*.c, except units that
                        port/game/fix/ replaces, then port/game/fix/*.c
  link OBJLIST PLATLIST write build/port/gen/ from the compiled objects (OBJLIST: game objects, PLATLIST: port runtime/SDK objects,
                        whitespace-separated):
     defsym.ld      `NAME = 0xADDR;` for every data symbol the objects use but do not define (config/symbol_addrs.txt): globals
                    live at their PS2 addresses in the arena
     stubs.c        a trapping stub for every function the objects call (or a code-pointer relocation names) that neither the
                    game C nor the port runtime defines: it names the MIPS function and its caller and stops
     relocs.c       the code-pointer relocation table (data word address -> host function), from scripts/portcensus.py
     names.c        MIPS function starts and names, for trap messages
     attempts.c     the gate in front of every function a nonmatching/ attempt defines (docs/PORT-DESIGN.md section 12, answer 4):
                    the attempt's object has its functions renamed NAME__attempt (objcopy, into build/port/gen/attempts/), and
                    NAME jumps there only when the port runs with --attempts and config/port_verified.tsv lists the unit
                    (an fnstat MATCH); otherwise it traps naming the attempt
     report.txt     counts: stubs, defsyms, data defined in C units that also has a PS2 address, symbols left to host libraries
Exit 1 on a symbol nobody can provide (not in symbol_addrs.txt, not a function start)."""
import json, os, re, subprocess, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
G = os.environ.get('PORT_GEN') or os.path.join(R, 'build/port/gen')   # PORT_GEN: the probe build's own gen/ (port/Makefile)

def units():
    fix = {f[:-2] for f in os.listdir(os.path.join(R, 'port/game/fix')) if f.endswith('.c')}
    out = []
    for d in ('src', 'nonmatching'):
        for f in sorted(os.listdir(os.path.join(R, d))):
            if f.endswith('.c') and f[:-2] not in fix: out.append('%s/%s' % (d, f))
    return out + ['port/game/fix/%s.c' % u for u in sorted(fix)]

def symtab():
    data, func = {}, {}
    for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
        m = re.match(r'(\w+) = (0x[0-9A-Fa-f]+);(.*)', l)
        if not m: continue
        (func if 'type:func' in m.group(3) else data)[m.group(1)] = int(m.group(2), 16)
    labels = {int(k, 16): v for k, v in json.load(open(os.path.join(R, 'build/labels.json'))).items()}
    sys.path.insert(0, os.path.join(R, 'scripts')); import cstarts
    for a, n in cstarts.c_functions().items():        # entry points the C units define (scripts/cstarts.py)
        labels.setdefault(a, 'game')
        if n not in func: func[n] = a; data.pop(n, None)   # (a C definition at a code address is a function, typed or not)
    return data, func, labels

def nm(paths, args):
    """{path: [(type, name), ...]} for a list of objects (nm -A -P in batches)"""
    out = {p: [] for p in paths}
    for i in range(0, len(paths), 400):
        r = subprocess.run(['nm', '-A', '-P'] + args + paths[i:i + 400], capture_output=True, text=True, check=True)
        for l in r.stdout.splitlines():
            path, rest = l.split(': ', 1) if ': ' in l else l.split(':', 1)
            f = rest.split()
            if len(f) >= 2: out[path].append((f[1], f[0]))
    return out

def link(objlist, platlist):
    os.makedirs(os.path.join(G, 'attempts'), exist_ok=True)
    game = open(objlist).read().split()
    plat = open(platlist).read().split()
    data, func, labels = symtab()
    names = {}
    for n, a in func.items(): names.setdefault(a, n)
    fname = lambda a: names.get(a, 'FUN_%08x' % a)
    verified = set()
    vp = os.path.join(R, 'config/port_verified.tsv')
    if os.path.exists(vp):
        for l in open(vp):
            c = l.rstrip('\n').split('\t')
            if c and c[0] and not c[0].startswith('#'): verified.add(c[0])

    syms = nm(game + plat, [])
    defined, undef, cdata = {}, set(), {}
    for p in game + plat:
        for t, n in syms[p]:
            if t == 'U': undef.add(n)
            elif t in 'TDBRCVWG' or t in 'S':
                defined.setdefault(n, p)
                if t in 'DBRC' and p in game and n in data: cdata[n] = (p, t)
    # attempts: rename their functions, gate them
    gate = []   # (name, unit)
    attempt_objs = []
    # a function the platform layer already runs (a recompiled stopgap or a host version, itself verified by mipsdiff) keeps
    # that version while its attempt is unverified: the attempt's copy stays renamed and unused, with no gate. A verified
    # attempt replaces it: the platform row (config/port_recomp.tsv, or the host function) must go first.
    platdef = {n: p for p in plat for t, n in syms[p] if t == 'T'}
    kept, clash = [], []
    for p in game:
        if '/nonmatching/' not in p: continue
        unit = os.path.basename(p)[:-2]
        fns = [n for t, n in syms[p] if t == 'T']
        out = os.path.join(G, 'attempts', os.path.basename(p))
        args = ['objcopy']
        for n in fns: args += ['--redefine-sym', '%s=%s__attempt' % (n, n)]
        subprocess.run(args + [p, out], check=True)
        attempt_objs.append(out)
        for n in fns:
            if n not in platdef: gate.append((n, unit))
            elif unit in verified: clash.append('%s (%s, verified; platform version in %s)' % (n, unit, os.path.relpath(platdef[n], R)))
            else: kept.append('%s (%s)' % (n, unit))
    if clash:
        sys.exit('portgen: verified attempts also defined by the platform layer: %s. Drop the platform version (config/port_recomp.tsv '
                 'row or host function) so the attempt runs.' % ', '.join(clash))
    for k in kept: print('portgen: platform version kept over the unverified attempt %s' % k)
    # unverified host C (docs/PORT.md 'Verifying host versions'): a function a port/sdk/pure/ object defines with no host:NAME row
    # in config/port_verified.tsv is gated like an attempt: renamed NAME__host (objcopy, into build/port/gen/hostgated/) behind a
    # gate that traps unless PORT_ATTEMPTS=explore. Calls inside the same file go straight to the renamed copy (a verified
    # caller's check ran them).
    os.makedirs(os.path.join(G, 'hostgated'), exist_ok=True)
    for i, p in enumerate(plat):
        if '/sdk/pure/' not in p.replace(os.sep, '/'): continue
        fns = [n for t, n in syms[p] if t == 'T' and (n in func or re.match(r'FUN_[0-9a-f]{8}$', n))]
        g = [n for n in fns if 'host:' + n not in verified]
        if not g: continue
        out = os.path.join(G, 'hostgated', os.path.basename(p))
        args = ['objcopy']
        for n in g: args += ['--redefine-sym', '%s=%s__host' % (n, n)]
        subprocess.run(args + [p, out], check=True)
        plat[i] = out
        src = 'port/sdk/pure/' + os.path.basename(p)[:-2] + '.c'
        for n in g: gate.append((n, 'host:' + src))
        print('portgen: unverified host C gated (traps unless PORT_ATTEMPTS=explore): %s (%s)' % (' '.join(g), src))
    with open(os.path.join(G, 'objects.txt'), 'w') as f:
        f.write('\n'.join([p for p in game if '/nonmatching/' not in p] + attempt_objs + plat) + '\n')

    # code-pointer relocations
    relocs = []
    for l in open(os.path.join(R, 'build/port/gen/codeptrs.tsv')):
        if l.startswith('#'): continue
        c = l.rstrip('\n').split('\t')
        if c[5] == 'yes': relocs.append((int(c[0], 16), int(c[1], 16)))
    for l in open(os.path.join(R, 'config/port_relocs_review.tsv')):
        c = l.rstrip('\n').split('\t')
        if len(c) >= 3 and c[0].startswith('0x') and c[2] == 'yes': relocs.append((int(c[0], 16), int(c[1], 16)))

    want_fn = {fname(t) for _, t in relocs}
    stubs, defsym, host, bad = [], [], [], []
    for n in sorted(undef | want_fn):
        if n in defined: continue
        if n in data: defsym.append((n, data[n]))
        elif n in func or re.fullmatch(r'FUN_[0-9a-f]{8}', n):
            a = func.get(n, int(n[4:], 16) if n.startswith('FUN_') else 0)
            stubs.append((n, a))
        elif re.fullmatch(r'(?:D|g|s)_[0-9a-fA-F]{6,8}', n):   # splat-style names carry their address
            defsym.append((n, int(n.split('_')[1], 16)))
        elif re.fullmatch(r'[A-Za-z]+_[0-9a-fA-F]{6,8}', n):
            bad.append(n)
        else:
            host.append(n)
    with open(os.path.join(G, 'defsym.ld'), 'w') as f:
        f.write('/* generated by scripts/portgen.py: data symbols at their PS2 addresses */\n')
        for n, a in defsym: f.write('%s = 0x%x;\n' % (n, a))
    with open(os.path.join(G, 'stubs.c'), 'w') as f:
        f.write('/* generated by scripts/portgen.py: library and game functions with no host version yet */\n'
                'unsigned int port_stub_soft(unsigned int mips, const char *name, void *caller);\n')
        for n, a in stubs:
            f.write('unsigned int %s(void) { return port_stub_soft(0x%x, "%s", __builtin_return_address(0)); }\n' % (n, a, n))
    with open(os.path.join(G, 'relocs.c'), 'w') as f:
        f.write('/* generated by scripts/portgen.py: code-pointer words in data -> host functions (scripts/portcensus.py) */\n')
        for n in sorted({fname(t) for _, t in relocs}): f.write('extern void %s(void);\n' % n)
        f.write('const struct { unsigned int at, mips; void (*fn)(void); } port_relocs[] = {\n')
        for at, t in relocs: f.write('    {0x%x, 0x%x, %s},\n' % (at, t, fname(t)))
        f.write('};\nconst unsigned int port_nrelocs = %d;\n' % len(relocs))
    with open(os.path.join(G, 'names.c'), 'w') as f:
        f.write('/* generated by scripts/portgen.py: MIPS function starts (labels.json) and names */\n'
                'const struct { unsigned int addr; const char *name; char game; } port_mips_names[] = {\n')
        for a in sorted(labels): f.write('    {0x%x, "%s", %d},\n' % (a, fname(a), labels[a] == 'game'))
        f.write('};\nconst unsigned int port_nmips_names = %d;\n' % len(labels))
    # stand-ins (config/port_standins.tsv, human-reviewed): an unverified attempt that is skipped (returns 0) instead of trapping
    standin = {}
    sp = os.path.join(R, 'config/port_standins.tsv')
    if os.path.exists(sp):
        for l in open(sp):
            c = l.rstrip('\n').split('\t')
            if c[0] and not c[0].startswith('#'):
                if len(c) < 3 or c[1] != 'skip' or not c[2].strip(): sys.exit('portgen: config/port_standins.tsv: want NAME<TAB>skip<TAB>reason: %r' % l)
                standin[c[0]] = c[2]
    if standin:   # a stand-in must not reach shared gameplay state (rand_*, config/standin_forbidden.tsv): refuse to generate the port
        sc = subprocess.run([sys.executable, '-I', os.path.join(R, 'scripts/standin_check.py')], capture_output=True, text=True)
        if sc.returncode != 0:
            sys.exit('portgen: scripts/standin_check.py failed (exit %d): a stand-in reaches shared gameplay state; drop its row '
                     'from config/port_standins.tsv\n%s%s' % (sc.returncode, sc.stdout, sc.stderr))
    gated = {n for n, _ in gate}
    for n in standin:
        if n not in gated: print('portgen: stand-in %s has no gated attempt (matched, or a platform version): drop its row' % n)
    with open(os.path.join(G, 'attempts.c'), 'w') as f:
        f.write('/* generated by scripts/portgen.py: gates in front of the nonmatching/ attempts (docs/PORT.md) */\n'
                'int port_attempt_trap(unsigned int idx, void *caller, unsigned int *args) __attribute__((used));   /* 1: stand-in, skip; returns 0 only in PORT_ATTEMPTS=explore */\n'
                'extern unsigned char port_attempt_ok[];\n'
                'const struct { const char *name, *unit; char verified, standin; } port_attempts[] = {\n')
        for n, u in gate: f.write('    {"%s", "%s", %d, %d},\n' % (n, u, u in verified, n in standin and u not in verified))
        f.write('};\nconst unsigned int port_nattempts = %d;\nunsigned char port_attempt_ok[%d];\n' % (len(gate), max(len(gate), 1)))
        sfx = lambda u: 'host' if u.startswith('host:') else 'attempt'
        for i, (n, u) in enumerate(gate):
            f.write('__asm__(".text\\n.globl %s\\n.type %s, @function\\n%s:\\n"\n'
                    '        "  cmpb $1, port_attempt_ok+%d\\n  jne 1f\\n  jmp %s__%s\\n"\n'
                    '        "1: leal 4(%%esp), %%eax\\n  pushl %%eax\\n  pushl 4(%%esp)\\n  pushl $%d\\n  call port_attempt_trap\\n  addl $12, %%esp\\n"\n'
                    '        "  testl %%eax, %%eax\\n  jnz 2f\\n  jmp %s__%s\\n2: xorl %%eax, %%eax\\n  ret\\n");\n'
                    % (n, n, n, i, n, sfx(u), i, n, sfx(u)))
    rep = ['stubs (functions with no host version): %d' % len(stubs),
           'data symbols at PS2 addresses (defsym): %d' % len(defsym),
           'code-pointer relocations: %d' % len(relocs),
           'gated attempt functions: %d in %d units (%d units verified)' % (len(gate), len({u for _, u in gate}), len({u for _, u in gate} & verified)),
           'data defined in C units that also has a PS2 address (host copy, not at the PS2 address): %d' % len(cdata)]
    rep += ['    %s (%s, %s)' % (n, os.path.relpath(p, R), t) for n, (p, t) in sorted(cdata.items())]
    rep += ['left to host libraries: %s' % ' '.join(host)]
    if bad: rep += ['UNRESOLVED (no address known): %s' % ' '.join(bad)]
    open(os.path.join(G, 'report.txt'), 'w').write('\n'.join(rep) + '\n')
    print('\n'.join(r for r in rep if not r.startswith('    ')))
    return 1 if bad else 0

if __name__ == '__main__':
    a = sys.argv[1:]
    if a == ['units']: print('\n'.join(units()))
    elif len(a) == 3 and a[0] == 'link': sys.exit(link(a[1], a[2]))
    else: print(__doc__, file=sys.stderr); sys.exit(2)
