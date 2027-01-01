"""Register pass-through census over the C in src/ (matched) and nonmatching/ (parked attempts): places where the C compiles to the
right bytes only because MIPS registers carry a value the C does not name. Native code (fnstat harness, a port) gets garbage there.

  python3 -I scripts/passthrough_census.py [--src-only | --nonmatching-only] [UNIT ...]
  python3 -I scripts/passthrough_census.py --check     weekly (scripts/test-batch.sh --full): exit 1 on a finding that is
        not in config/passthrough_known.tsv (accepted findings with their reason: unit, function, kind, subject, reason;
        subject = the callee, or the registers for `reads`); a known entry no longer found is listed (remove it).
        --check also runs scripts/portstale.py --check (a port verification whose attempt source changed since, or has no
        hash, fails) and scripts/addrcheck.py --check (an attempt referring to a global address its original never forms fails)
        and scripts/sqcensus.py --check (a library-labelled function with sq saves not in config/sq_lib_known.tsv fails)
        --keys: only the gated findings, known or not, one per line (unit, function, kind, subject, detail); for scripts/portfixes.py

Three kinds, read from the original code (scripts/fnstat/fnstat.py RegFlow: linear scans, delay slots, callees reached first
counted recursively; no control flow, so these are candidates to read, not proofs):
  reads      a function reads an argument register (a0..t3, f12..f19) on entry beyond the parameters its C declares, and a
             caller sets it (linear scan plus CFG liveness, RegFlow.live_args)
  uninit-local  the same, but no direct caller sets the register: an uninitialized local in the original or an impossible
             path. The port needs PORT_UNINIT(value) on that local (include/port.h; the value the PS2 has there, or 0 for an
             impossible path): with one in the function the finding becomes uninit-marked (not gated by --check)
  void-used  a function uses v0 or f0 after calling a function whose C definition is void (or returns it)
  type-used  ... uses v0 after a callee whose C returns float, or f0 after one returning a non-float
  uninit-stack  a stack byte read before anything wrote it, seen by scripts/mipsdiff and listed in config/port_uninit.tsv
             (function, pc, decision): in the function's own code it needs a PORT_UNINIT mark in that function (PORT_UNINIT or
             PORT_UNINIT_MEM, include/port.h) carrying the decided value (none for a decision 'unused'), which makes it uninit-stack-marked; inside a library
             callee (memcpy of a buffer the library half filled) the table's decision is enough (uninit-stack-lib). Either is
             gated by --check while the table's decision is '?'
  void-args  a definition with no parameters whose direct callers set a0..a3 right before the call: often an unused parameter
             in the original, the callers' code showing the real signature (both types-first agents, 2026-12-30). A findings
             list (build/passthrough/census.tsv), not gated by --check; fix: the parameters at the definition, make verify
  decl-mismatch  a unit's own declaration of a function defined elsewhere disagrees with the definition in the registers
             it implies: integer or float parameter counts, or a float vs integer return; textual, so either may be wrong.
             Not gated by --check (matched code calls many stubs with extra arguments); for sweeping saved attempts
  dual-decl      a PORT_DUAL_DECL use (informational; temporary arrangements, docs/PORT.md); dual-untagged (gated): a declaration
             inside #ifdef __MWERKS__ in a file without the tag
  decl-order     a declaration with the definition's integer and float counts but another order of them: the same EE
             registers (so matched code can carry it), but the port passes arguments in order on the i686 stack and the callee
             reads the wrong ones. Gated by --check (frame 1186: gfx_drawString's declaration of gfx_queueStringQuad, 2026-12-20).
             Fix: the definition's prototype at the caller (a shared header), arguments in its order; make verify
  (float registers count everywhere: f12..f19 are the float arguments, numbered apart from a0..t3; f0 the float result)
  decl-width     a function with an 8-byte integer parameter (long, long long) declared without a prototype or with another
             8-byte layout where it is called, or reached through a function-pointer table: one 64-bit register on the EE, two
             i686 stack slots in the port, so later parameters are misread. Gated (frame 4058: snd_resolveSeByActorFlags).
             Fix: the definition's prototype at the caller; for a table, PORT_LONG (include/port.h) on the definition
  table-void-used  a function reached through a function-pointer table whose C definition is void, while a user of that table
             reads v0 after its indirect call: the original returns what v0 held. Gated. Fix: PORT_TYPE + PORT_RETURN /
             PORT_ONLY(return) with the original's value (the last callee's result, or for an empty one the caller's v0)
  ret-passthrough  a function where v0 (f0 for float) reaches a jr ra unset on some path, or (also void ones) is read before
             it is set (an unset local kept in v0: the detail says which) (CFG liveness with the return
             as a use, RegFlow.live_args ret_use): the C returns an uninitialised variable or falls off the end, and the PS2
             returns what the caller left in the register; the port's compiler may fold it to anything (0x1970D0
             actor_checkDefenderBoxFlag always returned -1 natively, so no hit ever connected; 2026-12-27). Gated. Fix:
             PORT_UNINIT(x) on the variable, or PORT_RETURN(x), with what the PS2 returns there (the caller's value; 0 when
             the callers cannot tell it apart), said in a comment, or PORT_DEAD(why) for a path that cannot run on good data; marked ones are ret-passthrough-marked
             (not gated)
  short-call a C call passes fewer arguments than the callee reads on entry, and the caller has not written that register before
             the call: the callee gets whatever the caller left there (usually the caller's own argument)
Port checklist (what each kind asks of the C; include/port.h):
  reads / short-call / decl-short-call   pass the argument (the real parameter); or PORT_FIX/PORT_ONLY with the PS2 value
  void-used / type-used / ret-kind       the real return type; or PORT_RETURN / PORT_TYPE + PORT_ONLY(return)
  uninitialized local read (uninit-local) PORT_UNINIT(x) on the local: x = what the PS2 has in that register there
                                         (trace the callers; port_regT0 for a t0 value set by an earlier call), or 0
                                         for a path that cannot run; say which in a comment
  decl-mismatch                          read both; harmless when a stub is called with extra arguments
  decl-order                             declare it as defined, pass the arguments in that order (the EE registers do not change)
Output: one line per finding (unit, function, kind, detail), then counts; a full run also writes build/passthrough/census.tsv. docs/PORT-STATCHECK.md 'Register pass-through'."""
import os, re, sys

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'fnstat'))
import fnstat as F

ROOT = F.ROOT
DEF = re.compile(r'^([A-Za-z_][\w \t\*]*?)\s*\b(\w+)\s*\(([^;{)]*)\)\s*\{', re.M)
KR = re.compile(r'^([A-Za-z_][\w \t\*]*?)\s*\b(\w+)\s*\(\s*([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*)\s*\)[ \t]*(?:/\*(?:[^*\n]|\*(?!/))*\*/[ \t]*)?\n((?:[^;{}\n]*;\s*\n)+)\{', re.M)   # (a comment may follow the ')')

def defs_in(path):
    """[(name, ret, params, body text)] for the function definitions of a unit (top-level: the body ends at a '}' in column 0)"""
    t = re.sub(r'\bPORT_TYPE\((\w[\w \*]*)\)', r'\1', open(path, errors='replace').read())   # (port.h: the port's return type)
    t = re.sub(r'\bPORT_REGW\([\w ]*\)', 'int', t)                                               # (port.h: the port's parameter type)
    out = []
    for m in DEF.finditer(t):
        if m.group(1).strip() in ('if', 'while', 'for', 'switch', 'return', 'else') or m.group(2) in ('if', 'while', 'for', 'switch'):
            continue
        end = t.find('\n}', m.end())
        params = [p.strip() for p in m.group(3).split(',') if p.strip() and p.strip() != 'void']
        out.append((m.group(2), m.group(1).strip(), params, t[m.end():end if end > 0 else len(t)]))
    for m in KR.finditer(t):                      # K&R definitions (`int f(o) char *o; {`): parameters typed from the declarations
        if m.group(2) in ('if', 'while', 'for', 'switch'): continue      # between ')' and '{' (an undeclared one is int)
        decl = {}
        for d in m.group(4).split(';'):
            d = d.strip()
            if not d: continue
            base = re.match(r'([A-Za-z_][\w ]*?)\s*(?=[\*\w]+\s*(?:,|$))', d)
            head = re.match(r'((?:const |volatile |unsigned |signed |struct |union )*\w+)\s*', d)
            if not head: continue
            for v in d[head.end():].split(','):
                v = v.strip(); nm_ = re.sub(r'[\s\*\[\]0-9]', '', v)
                if nm_: decl[nm_] = '%s %s' % (head.group(1), v)
        names_ = [x.strip() for x in m.group(3).split(',')]
        end = t.find('\n}', m.end())
        out.append((m.group(2), m.group(1).strip(), [decl.get(x, 'int ' + x) for x in names_], t[m.end():end if end > 0 else len(t)]))
    return out

def call_arg_counts(body, callee):
    """argument counts of every call `callee(...)` in body (top-level commas)"""
    out = []
    for m in re.finditer(r'\b%s\s*\(' % re.escape(callee), body):
        i, depth, n, seen = m.end(), 1, 0, False
        while i < len(body) and depth:
            c = body[i]
            if c in '([': depth += 1
            elif c in ')]': depth -= 1
            elif c == ',' and depth == 1: n += 1
            if depth and not c.isspace(): seen = True
            i += 1
        out.append(n + 1 if seen else 0)
    return out

PROTO = re.compile(r'^[ \t]*(?:extern[ \t]+)?([A-Za-z_][\w \t\*]*?)[ \t\*]*\b(\w+)[ \t]*\(([^;{()]*)\)[ \t]*;', re.M)
def decls_in(path):
    """{name: (ret, params or None for an old-style `f()`)} of the unit's own function declarations"""
    t = re.sub(r'/\*.*?\*/', '', open(path, errors='replace').read(), flags=re.S)
    out = {}
    for m in PROTO.finditer(t):
        if m.group(1).strip() in ('return', 'else', 'goto', 'case') or m.group(2) in ('if', 'while', 'for', 'switch', 'return', 'sizeof'): continue
        ret = m.group(1) + ('*' if '*' in m.group(0)[:m.start(2) - m.start(0)] else '')
        ps = m.group(3).strip()
        out[m.group(2)] = (ret, None if not ps else [q.strip() for q in ps.split(',') if q.strip() != 'void'])
    return out

EPI = lambda w: (w >> 26 in (0x23, 0x37, 0x1E) and (w >> 21) & 31 == 29) or (w >> 16) == 0x27BD   # lw/ld/lq from sp, addiu sp
def own_return(rf, a):
    """'int' / 'float' when a jr ra of the function at a is directly preceded (epilogue and delay slot skipped) by an instruction
    that writes v0 / f0 (not a call); None otherwise"""
    ws = rf.words(a); out = set()
    for k, (pc, w) in enumerate(ws):
        if w != 0x03E00008: continue                      # jr ra
        ds = ws[k + 1][1] if k + 1 < len(ws) else 0
        cand = [ds] if ds and not EPI(ds) else []
        i = k - 1
        while not cand and i >= 0:
            w2 = ws[i][1]
            if not EPI(w2): cand = [w2]
            i -= 1
        j = k if cand == [ds] else i + 1                  # (an instruction in a branch delay slot is not "just before")
        if j > 0 and F.gpr_rw(ws[j - 1][1])[2]: continue
        for w2 in cand:
            r, wr, kind = F.gpr_rw(w2)
            if kind: continue
            if 2 in wr: out.add('int')
            if F.F0 in wr: out.add('float')
    return out

def spills_args(rf, a):
    """the function at a stores a1..a3 or t0..t3 to the stack in its first 16 instructions (a variadic prologue)"""
    return any(w >> 26 in (0x2B, 0x3F, 0x1F) and (w >> 21) & 31 == 29 and 5 <= (w >> 16) & 31 <= 11 for _, w in rf.words(a)[:16])

def nint(params): return sum(1 for p in params if not F.is_float(F.ptype(p)))
def nflt(params): return sum(1 for p in params if F.is_float(F.ptype(p)))
def rkind(ret):
    """'void', 'float' or 'int' (anything in v0, soft double included) for a C return type"""
    t = re.sub(r'\b(static|extern|inline|const|volatile)\b', '', ret).strip()
    return 'void' if t == 'void' else 'float' if t == 'float' else 'int'

def at_call(rf, a, target, reg):
    """what register reg holds at the first call from the function at a to target, by a backward linear scan (no control
    flow): 'entry' (never written before: the function's own incoming argument), 'after-call@PC' (an earlier call
    clobbered it: whatever that callee left) or 'set@PC' (written for something else)"""
    ws = rf.words(a)
    k = next((i for i, (pc, w) in enumerate(ws) if w >> 26 in (2, 3) and ((pc + 4) & 0xF0000000 | (w & 0x3FFFFFF) << 2) == target), None)
    if k is None: return '?'
    if k + 1 < len(ws) and reg in F.gpr_rw(ws[k + 1][1])[1]: return 'set@%x' % ws[k + 1][0]   # (the delay slot)
    for pc, w in reversed(ws[:k]):
        r, wr, kind = F.gpr_rw(w)
        if kind in ('jal', 'jalr'): return 'after-call@%x' % pc
        if reg in wr: return 'set@%x' % pc
    return 'entry'

def main(argv):
    if '-h' in argv or '--help' in argv: print(__doc__); return 2
    syms = F.symbols()
    dirs = ['src'] if '--src-only' in argv else ['nonmatching'] if '--nonmatching-only' in argv else ['src', 'nonmatching']
    only = {a for a in argv[1:] if not a.startswith('--')}
    if '--check' in argv and (only or len(dirs) == 1): print('--check takes no other arguments'); return 2
    units = [(d, f) for d in ('src', 'nonmatching') for f in sorted(os.listdir(os.path.join(ROOT, d))) if f.endswith('.c')]
    alldefs = {}                                  # name -> (ret, params), src first
    perunit = {}
    for d, f in units:
        ds = defs_in(os.path.join(ROOT, d, f)); perunit[(d, f)] = ds
        for n, ret, params, _ in ds:
            if d == 'src' or n not in alldefs: alldefs[n] = (ret, params)
    for hd in ('port/sdk/pure', 'port/game/fix'):  # host versions the port links in place of library/game functions: declarations in
        hp = os.path.join(ROOT, hd)               # src/nonmatching are checked against them too (decl-order: 0x103D90's (float,
        for f in sorted(os.listdir(hp)) if os.path.isdir(hp) else ():   # ptr, ptr) callers against a (ptr, ptr, float) host
            if f.endswith('.c'):                  # version crashed the port, 2026-12-24); not scanned as callers
                for n, ret, params, _ in defs_in(os.path.join(hp, f)):
                    if n not in alldefs: alldefs[n] = (ret, params)
    for n in alldefs:                             # local functions named by address (func_00346050): boundaries and checks too
        m = re.match(r'(?:func|FUN)_([0-9A-Fa-f]{8})$', n)
        if m and n not in syms: syms[n] = (int(m.group(1), 16), True)
    kinds = {n: rkind(ret) for n, (ret, _) in alldefs.items()}
    rf = F.RegFlow(syms, {n: (nint(params), nflt(params)) for n, (_, params) in alldefs.items() if not any('...' in p for p in params)})
    found = []
    calls_to = {}                                 # direct callers, for callers_hold
    for nm, (ad, isf) in syms.items():
        if not isf: continue
        for pc, w in rf.words(ad):
            if w >> 26 in (2, 3): calls_to.setdefault(((pc + 4) & 0xF0000000) | ((w & 0x03FFFFFF) << 2), []).append(ad)
    def callers_hold(reg, t):
        """at_call of every direct caller of t for reg ('entry' / 'set@pc' / 'after-call@pc'); [] when there is none
        (called through a pointer only)"""
        return [at_call(rf, c, t, reg) for c in sorted(set(calls_to.get(t, [])))]
    for (d, f), ds in perunit.items():
        if d not in dirs or only and f[:-2] not in only and f not in only: continue   # (definitions always come from both)
        udecl = decls_in(os.path.join(ROOT, d, f))
        for n, ret, params, body in ds:
            if n not in syms or not syms[n][1]: continue
            a = syms[n][0]
            beyond = lambda x: 4 + nint(params) <= x < 12 or x >= 44 + nflt(params)
            extra = sorted(x for x in rf.entry_args(a) | rf.live_args(a) if beyond(x))
            if extra and not any('...' in p for p in params):        # (a variadic definition reads its variable arguments)
                held = {x: callers_hold(x, a) for x in extra}          # what the callers have in it at the call
                real = [x for x in extra if not held[x] or any(h.startswith('set') for h in held[x])]
                junk = [x for x in extra if x not in real]
                if real: found.append((d, f, n, 'reads', '%s on entry; its C declares %d integer and %d float parameters' % (
                    ','.join(F.regname(x) for x in real), nint(params), nflt(params))))
                if junk: found.append((d, f, n, 'uninit-marked' if 'PORT_UNINIT' in body else 'uninit-local', '%s live on entry on some path, but no caller sets it (%s): an '
                    'uninitialized local in the original, or an impossible path' % (','.join(F.regname(x) for x in junk),
                    ' '.join('%s=%s' % (F.regname(x), ','.join(sorted(set(held[x])))) for x in junk))))
            if nint(params) == 0 and nflt(params) == 0 and not any('...' in p for p in params):
                # void-args (2026-12-30, both types-first agents): a definition with no parameters whose direct callers set
                # argument registers right before the call: often an unused parameter in the original (the callers' code shows
                # the real signature: 0x176DB0's result_loadPackDirectory, the hud_showSideMsgFlag handlers)
                cs = sorted(set(calls_to.get(a, [])))
                setr = [x for x in range(4, 8) if any(h.startswith('set') for h in callers_hold(x, a))]
                if setr:
                    nset = sum(1 for c in cs if any(at_call(rf, c, a, x).startswith('set') for x in setr))
                    found.append((d, f, n, 'void-args', '%s set by %d of its %d direct caller(s) before the call; its C definition takes '
                                  'no parameters (an unused parameter in the original?)' % (','.join(F.regname(x) for x in setr), nset, len(cs))))
            for c, reg in rf.result_uses(a, kinds, kinds.get(n, 'int')):
                if kinds[c] == 'void':
                    found.append((d, f, n, 'void-used', 'uses the result of %s (%s), whose C definition is void' % (c, F.regname(reg))))
                else:
                    found.append((d, f, n, 'type-used', 'uses %s after calling %s, whose C definition returns %s' % (
                        F.regname(reg), c, alldefs[c][0])))
            dk = {c: rkind(r) for c, (r, _) in udecl.items() if c in syms and c not in alldefs}
            for c, reg in rf.result_uses(a, dk, kinds.get(n, 'int')) if dk else []:
                found.append((d, f, n, 'decl-void-used' if dk[c] == 'void' else 'decl-type-used',
                    'uses %s after calling %s, which this unit declares %s (no C definition)' % (F.regname(reg), c, udecl[c][0].strip())))
            rk_ = kinds.get(n, 'int')
            rreg = 2 if rk_ in ('int', 'void') else 32
            live_r = rreg in rf.live_args(a, None if rk_ == 'void' else rreg, keep=(rreg,))
            if live_r:
                marked = 'PORT_UNINIT' in body or 'PORT_RETURN' in body or 'PORT_ONLY(return' in body or 'PORT_FIX(__builtin_trap' in body or 'PORT_DEAD(' in body
                rn = 'v0' if rreg == 2 else 'f0'
                if rreg in rf.live_args(a, keep=(rreg,)):   # read before set by the body itself: an unset local held in v0/f0
                    txt = ('%s is read before it is set on some path (an unset local the compiler keeps in %s): the caller\'s %s '
                           'is used on the PS2 (through a table: the target\'s own address); native code uses garbage' % (rn, rn, rn))
                else:
                    txt = ('%s reaches a return unset on some path (its C returns %s): the caller\'s %s passes through on the PS2; '
                           'native code returns garbage there (an uninitialised return variable, or no return)' % (rn, ret.strip(), rn))
                found.append((d, f, n, 'ret-passthrough-marked' if marked else 'ret-passthrough', txt))
            for k_ in own_return(rf, a):
                if k_ != kinds.get(n, 'int') and not (k_ == 'int' and kinds.get(n) == 'float'):
                    found.append((d, f, n, 'ret-kind', 'sets %s just before returning; its C returns %s' % ('v0' if k_ == 'int' else 'f0', ret)))
            for c in sorted(set(re.findall(r'\b(\w+)\s*\(', body)) & set(udecl) - set(alldefs)):
                if c not in syms or not syms[c][1] or c == n: continue
                calls = call_arg_counts(body, c)
                if not calls or spills_args(rf, syms[c][0]): continue
                reads = {x for x in rf.entry_args(syms[c][0]) if x < 8 or 44 <= x < 48}
                k = min(calls); ps = udecl[c][1] or []
                miss = {x for x in reads if x < 44 and x >= 4 + min(k, nint(ps) if ps else k) and x >= 4 + k}
                if ps and nflt(ps) > nflt(ps[:k]): miss |= {x for x in reads if x >= 44 + nflt(ps[:k])}
                miss |= {x for x in reads if x >= 44 + (nflt(ps) if udecl[c][1] is not None else 0)}   # (old-style: floats go as doubles in a0..)
                if miss:
                    found.append((d, f, n, 'decl-short-call', 'calls %s (no C definition) with %d argument%s, but it reads %s on entry; at the call: %s' % (
                        c, k, '' if k == 1 else 's', ','.join(F.regname(x) for x in sorted(reads)),
                        ' '.join('%s=%s' % (F.regname(x), at_call(rf, a, syms[c][0], x)) for x in sorted(miss)))))
            for c in sorted(set(re.findall(r'\b(\w+)\s*\(', body)) & set(alldefs)):
                if c not in syms or not syms[c][1] or c == n: continue
                reads = rf.passed_on(syms[c][0], 0)
                calls = call_arg_counts(body, c)
                if not calls: continue
                k = min(calls)
                miss = set()
                if not any(x >= 44 for x in reads):                    # integer arguments only: count them
                    miss = {x for x in reads if x >= 4 + k}
                cps = alldefs[c][1]                                     # typed: the callee's own parameters past the call's
                if not any('...' in q for q in cps) and k < len(cps):
                    ni = nf = 0
                    for idx, q in enumerate(cps):
                        r = 44 + nf if F.is_float(F.ptype(q)) else 4 + ni
                        if F.is_float(F.ptype(q)): nf += 1
                        else: ni += 1
                        if idx >= k and r in reads: miss.add(r)
                if miss:
                    found.append((d, f, n, 'short-call', 'calls %s with %d argument%s, but it reads %s on entry; at the call: %s' % (
                        c, k, '' if k == 1 else 's', ','.join(F.regname(x) for x in sorted(reads)),
                        ' '.join('%s=%s' % (F.regname(x), at_call(rf, a, syms[c][0], x)) for x in sorted(miss)))))
    # decl-mismatch: a unit's own declaration of a function with a C definition elsewhere disagrees with it in parameter
    # count, a parameter's float-ness (f12.. vs a0..) or the return kind (v0 / f0 / none). Old-style `f()` is left to short-call.
    for (d, f), ds in perunit.items():
        if d not in dirs or only and f[:-2] not in only and f not in only: continue
        t = re.sub(r'/\*.*?\*/', '', open(os.path.join(ROOT, d, f), errors='replace').read(), flags=re.S)
        # declarations only CodeWarrior compiles (#ifdef __MWERKS__ ... #else/#endif) never reach the port: not checked, but only
        # in a file that marks them PORT_DUAL_DECL (include/port.h; temporary, listed in docs/PORT.md); every use is reported
        mw = re.findall(r'#ifdef\s+__MWERKS__\b.*?(?=#else|#endif)', t, flags=re.S)
        if mw and any(PROTO.search(b_) for b_ in mw):
            tags = re.findall(r'PORT_DUAL_DECL\("([^"]*)"\)', t)
            if tags: found += [(d, f, '-', 'dual-decl', 'PORT_DUAL_DECL (temporary): ' + x) for x in tags]
            else: found.append((d, f, '-', 'dual-untagged', 'a declaration only CodeWarrior compiles (#ifdef __MWERKS__) without PORT_DUAL_DECL'))
        t = re.sub(r'#ifdef\s+__MWERKS__\b.*?(?=#else|#endif)', '', t, flags=re.S)
        own = {n for n, *_ in ds}
        for m in PROTO.finditer(t):
            c, ps = m.group(2), m.group(3).strip()
            if c in own or c not in alldefs or not ps or c not in syms: continue
            dret, dps = alldefs[c]
            if any('...' in q for q in dps) or '...' in ps: continue
            ret = m.group(1) + ('*' if '*' in m.group(0)[:m.start(2) - m.start(0)] else '')
            mine = [q.strip() for q in ps.split(',') if q.strip() != 'void']
            why = []                                                # (the EE ABI numbers float and integer arguments apart:
            if (nint(mine), nflt(mine)) != (nint(dps), nflt(dps)):   #  only the two counts decide the registers)
                why.append('%d integer + %d float parameters, the definition %d + %d' % (nint(mine), nflt(mine), nint(dps), nflt(dps)))
            rk = 'int' if '*' in ret else rkind(ret)
            if {rk, rkind(dret)} == {'int', 'float'}: why.append('returns %s, the definition %s' % (rk, rkind(dret)))
            if why: found.append((d, f, c, 'decl-mismatch', 'declares %s: %s' % (c, '; '.join(why))))
            elif [F.is_float(F.ptype(q)) for q in mine] != [F.is_float(F.ptype(q)) for q in dps]:
                # same counts, so the same EE registers (byte-identical on the PS2), but another order: on the port's i686
                # every argument is passed in order on the stack, so the callee reads them in the wrong slots
                sig = lambda qs: ''.join('f' if F.is_float(F.ptype(q)) else 'i' for q in qs)
                found.append((d, f, c, 'decl-order', 'declares %s with integer/float parameters in the order %s, the definition %s: '
                              'the same EE registers, other i686 stack slots' % (c, sig(mine), sig(dps))))
    found += decl_width(perunit, alldefs, syms, dirs, only)
    found += table_void(perunit, syms, rf, kinds, dirs, only)
    found += uninit_stack(only)
    lines = ['%s/%s\t%s\t%s\t%s' % x for x in sorted(found)]
    if '--check' not in argv and '--keys' not in argv:
        for l in lines: print(l)
    if not only:                                  # the full census is kept in build/ (a partial run does not overwrite it)
        os.makedirs(os.path.join(ROOT, 'build', 'passthrough'), exist_ok=True)
        with open(os.path.join(ROOT, 'build', 'passthrough', 'census.tsv' if dirs == ['src', 'nonmatching'] else 'census-%s.tsv' % dirs[0]), 'w') as fh:
            fh.write('unit\tfunction\tkind\tdetail\n' + ''.join(l + '\n' for l in lines))
    if '--check' in argv or '--keys' in argv:
        def subject(k, txt):
            if k.startswith('uninit-stack'): return txt.split()[2]
            if k in ('dual-untagged', 'dual-decl'): return k
            return txt.split()[0] if k in ('reads', 'uninit-local', 'ret-passthrough') else re.search(r'(?:calls|result of|after calling|declares) (\w+)', txt).group(1)
        known = {}
        kp = os.path.join(ROOT, 'config', 'passthrough_known.tsv')
        for l in open(kp) if os.path.exists(kp) else []:
            c = l.rstrip('\n').split('\t')
            if len(c) >= 5 and not l.startswith('#'): known[tuple(c[:4])] = c[4]
        gated = {('%s/%s' % (d, f), n, k, subject(k, txt)): txt for d, f, n, k, txt in found
                 if k not in ('decl-mismatch', 'void-args', 'uninit-marked', 'uninit-stack-marked', 'dual-decl', 'ret-passthrough-marked') and not (k == 'uninit-stack-lib' and 'decided' in txt)}
        keys = set(gated)
        if '--keys' in argv:   # every gated finding, known or not, with its detail (scripts/portfixes.py diffs two of these)
            for x in sorted(gated): print('\t'.join(x) + '\t' + gated[x].replace('\t', ' '))
            return 0
        new = sorted(keys - set(known)); gone = sorted(set(known) - keys)
        for x in new: print('NEW\t' + '\t'.join(x))
        for x in gone: print('GONE\t' + '\t'.join(x) + '\t(no longer found: remove it from config/passthrough_known.tsv)')
        print('# passthrough census: %d finding%s, %d known, %d new' % (len(keys), '' if len(keys) == 1 else 's', len(keys & set(known)), len(new)))
        # the port's verification tables against the current sources, and the attempts' global addresses against the original's
        sys.path.insert(0, os.path.join(ROOT, 'scripts'))
        import portstale, addrcheck, sqcensus
        pl, pbad = portstale.check(); print('\n'.join(pl))
        al, abad = addrcheck.run(addrcheck.all_units()); print('\n'.join(l for l in al if not l.startswith('known')))
        sl, sbad = sqcensus.run(); print('\n'.join(l for l in sl if not l.startswith('known')))   # library labels with CW-style sq saves
        return 1 if (new or pbad or abad or sbad) else 0
    kinds = {}
    for d, _, _, k, _ in found: kinds[(d, k)] = kinds.get((d, k), 0) + 1
    print('# ' + ', '.join('%s %s: %d' % (d, k, v) for (d, k), v in sorted(kinds.items())) if found else '# no findings')
    return 0

WIDE = re.compile(r'\blong\b|__int128')
def table_void(perunit, syms, rf, kinds, dirs, only):
    """table-void-used: a function reached through a function-pointer table whose C definition is void, while a function that
    forms an address inside that table uses v0 after an indirect call (jalr). The original returns whatever v0 held (the last
    callee's result, or the caller's own v0: the pointer of `jalr v0`); the port gets garbage there (frame 23234 of the attract
    demo: fx_cmdSpawnIssueCode through g_35e940, FUN_0015c870 wrote through the result). Tables: 4-aligned data words equal to
    a function start, runs with gaps of at most 16 bytes, split at data symbols. Linear scans (no control flow): candidates to
    read. Fix: PORT_TYPE(t) on the definition and PORT_RETURN / PORT_ONLY(return) with the value the original leaves."""
    import struct, bisect
    try: E = open(os.path.join(ROOT, 'orig', 'SLPS_256.60'), 'rb').read()
    except OSError: return []
    fstart = {a: n for n, (a, isf) in syms.items() if isf}
    dsyms = {a for n, (a, isf) in syms.items() if not isf}
    tables = []
    for o in range(0x358400 - 0xFFF00, min(len(E), 0x405700 - 0xFFF00) - 3, 4):
        v = struct.unpack_from('<I', E, o)[0]; a = o + 0xFFF00
        if v not in fstart: continue
        if tables and a - tables[-1][-1][0] <= 16 and a not in dsyms: tables[-1].append((a, v))
        else: tables.append([(a, v)])
    starts = [t[0][0] for t in tables]
    def table_at(x):
        i = bisect.bisect_right(starts, x) - 1
        return i if i >= 0 and x <= tables[i][-1][0] + 3 else None
    def formed(a):                                   # addresses formed by lui + addiu/load/store off that register
        hi, out = {}, set()
        for pc, w in rf.words(a):
            op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
            if op == 0x0F: hi[rt] = imm << 16; continue
            if rs in hi and op in (0x09, 0x20, 0x21, 0x23, 0x24, 0x25, 0x37, 0x1E):
                out.add((hi[rs] + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF)
            r, wr, kind = F.gpr_rw(w)
            for x in wr:
                if x != rt or op not in (0x09,): hi.pop(x, None)
        return out
    def v0_after_jalr(a):
        ws = rf.words(a)
        for k, (pc, w) in enumerate(ws):
            if F.gpr_rw(w)[2] != 'jalr': continue
            for pc2, w2 in ws[k + 2:]:
                r2, wr2, kind2 = F.gpr_rw(w2)
                if 2 in r2: return True
                if kind2 is not None or 2 in wr2: break
        return False
    users = {}
    for n, (a, isf) in syms.items():
        if not isf or not v0_after_jalr(a): continue
        for x in formed(a):
            t = table_at(x)
            if t is not None: users.setdefault(t, set()).add(n)
    defu = {n: (d, f) for (d, f), ds in perunit.items() for n, *_ in ds}
    out, seen = [], set()
    for t, us in sorted(users.items()):
        for wa, v in tables[t]:
            c = fstart[v]
            if kinds.get(c) != 'void' or c not in defu or c in seen: continue
            d, f = defu[c]
            if d not in dirs or only and f[:-2] not in only and f not in only: continue
            seen.add(c)
            out.append((d, f, c, 'table-void-used', 'result of %s is used: reached through the table at 0x%X (word 0x%X), whose user%s %s '
                        'read%s v0 after an indirect call; its C definition is void' % (c, tables[t][0][0], wa, '' if len(us) == 1 else 's',
                        ', '.join(sorted(us)), 's' if len(us) == 1 else '')))
    return out

def wide(p):
    """an integer parameter 8 bytes wide in the port (long/long long: LONGFIX makes plain long 64-bit, as on the EE)"""
    return '*' not in p and '(' not in p and bool(WIDE.search(p))

def decl_width(perunit, alldefs, syms, dirs, only):
    """decl-width: a function with an 8-byte integer parameter (long, long long) reached with a 4-byte one. The EE passes both in one
    64-bit register, so matched code calls it through `int f();`, a prototype saying int, or a function-pointer table typed int; on
    the port's i686 stack the 8-byte parameter takes two slots and every later parameter is read from the wrong one (frame 4058 of
    the attract demo: snd_resolveSeByActorFlags(long, F48C **) from 0x14E3F0's table typed (unsigned int, Actor **), 2026-12-24).
    Checked: each unit calling one (its own declaration, else the headers'), and data words equal to its address (tables)."""
    out = []
    widef = {n: (r, ps) for n, (r, ps) in alldefs.items() if any(wide(q) for q in ps if '...' not in q)}
    if not widef: return out
    hdr = {}
    for hp in [os.path.join(ROOT, 'src', 'symbols.h')] + sorted(os.path.join(ROOT, 'include', h) for h in os.listdir(os.path.join(ROOT, 'include')) if h.endswith('.h')):
        t = re.sub(r'/\*.*?\*/', '', open(hp, errors='replace').read(), flags=re.S)
        for m in PROTO.finditer(t): hdr.setdefault(m.group(2), m.group(3).strip())
    sig = lambda qs: [wide(q) for q in qs if '...' not in q and q.strip() not in ('void', '')]
    for (d, f), ds in perunit.items():
        if d not in dirs or only and f[:-2] not in only and f not in only: continue
        t = re.sub(r'/\*.*?\*/|//[^\n]*', '', open(os.path.join(ROOT, d, f), errors='replace').read(), flags=re.S)
        t = re.sub(r'#ifdef\s+__MWERKS__\b.*?(?=#else|#endif)', '', t, flags=re.S)
        own = {n for n, *_ in ds}
        mine = {m.group(2): m.group(3).strip() for m in PROTO.finditer(t)}
        for c, (_, dps) in widef.items():
            if c in own or not re.search(r'\b%s\s*\(' % c, t): continue
            ps = mine.get(c, hdr.get(c))
            if ps is None or ps == '':
                out.append((d, f, c, 'decl-width', 'declares %s without a prototype (%s), the definition (%s) has an 8-byte parameter: '
                            'the port passes 4 bytes there' % (c, 'none' if ps is None else '()', ', '.join(dps))))
            elif sig([q.strip() for q in ps.split(',')]) != sig(dps):
                out.append((d, f, c, 'decl-width', 'declares %s (%s), the definition (%s): another 8-byte parameter layout on the i686 '
                            'stack' % (c, ps, ', '.join(dps))))
    # function-pointer tables: data words equal to the address of such a function (the call site's pointer type is not tracked:
    # every table target with an 8-byte parameter is reported, to be read once and listed in config/passthrough_known.tsv)
    import struct
    try: E = open(os.path.join(ROOT, 'orig', 'SLPS_256.60'), 'rb').read()
    except OSError: return out
    addr = {syms[c][0]: c for c in widef if c in syms and syms[c][1]}
    defu = {n: (d, f) for (d, f), ds in perunit.items() for n, *_ in ds}
    for o in range(0x358400 - 0xFFF00, min(len(E), 0x3D4700 - 0xFFF00) - 3, 4):
        v = struct.unpack_from('<I', E, o)[0]
        if v in addr and addr[v] in defu:
            c = addr[v]; d, f = defu[c]
            if d in dirs and not (only and f[:-2] not in only and f not in only):
                out.append((d, f, c, 'decl-width', 'declares %s (%s) with an 8-byte parameter and is reached through the table word at '
                            '0x%X: callers through a 4-byte-typed pointer read the later parameters from the wrong slots' % (c, ', '.join(alldefs[c][1]), o + 0xFFF00)))
    return out

def uninit_stack(only):
    """findings from config/port_uninit.tsv (scripts/mipsdiff --record): (dir, file, function, kind, detail)"""
    p = os.path.join(ROOT, 'config', 'port_uninit.tsv')
    if not os.path.exists(p): return []
    syms = {}; starts = []
    for l in open(os.path.join(ROOT, 'config', 'symbol_addrs.txt')):
        m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+);', l)
        if m:
            syms[m.group(1)] = int(m.group(2), 16)
            if 'type:func' in l: starts.append(int(m.group(2), 16))
    starts.sort()
    import bisect
    def fend(a): i = bisect.bisect_right(starts, a); return starts[i] if i < len(starts) else a + 4
    def body_of(t, i):                                     # the brace-matched body from the '{' at t[i - 1]
        depth = 1; j = i
        while j < len(t) and depth: depth += {'{': 1, '}': -1}.get(t[j], 0); j += 1
        return t[i:j]
    out = {}
    for l in open(p):
        if l.startswith('#') or not l.strip(): continue
        fn, pc, side, ev, dec, why = (l.rstrip('\n').split('\t') + [''] * 6)[:6]
        path = next((os.path.join(d, 'fun_%08x.c' % syms[fn]) for d in ('src', 'nonmatching') if fn in syms
                     and os.path.exists(os.path.join(ROOT, d, 'fun_%08x.c' % syms[fn]))), None)
        if path is None:                                   # a merged unit: the file whose text defines it
            for d in ('src', 'nonmatching'):
                for f in sorted(os.listdir(os.path.join(ROOT, d))):
                    if f.endswith('.c') and re.search(r'\b%s\s*\([^;]*\)\s*\{' % fn, open(os.path.join(ROOT, d, f)).read()):
                        path = os.path.join(d, f); break
                if path: break
        if path is None or (only and path.split('/')[0] != only): continue
        a = int(pc, 16); start = syms.get(fn, 0)
        own = (side == 'attempt' and a >= 0x2000000) or (start and start <= a < fend(start))
        undecided = dec in ('', '?')
        d, f = path.split('/')
        if own:
            body = next((b for n, b in [(m.group(2), body_of(open(os.path.join(ROOT, path)).read(), m.end()))
                         for m in DEF.finditer(open(os.path.join(ROOT, path)).read())] if n == fn), '')
            k = 'uninit-stack-marked' if not undecided and ('PORT_UNINIT' in body or dec.startswith('unused')) else 'uninit-stack'   # unused: no value to give
            txt = 'stack read %s (%s, own code): %s; %s' % (pc, side, 'decided ' + dec if not undecided else 'undecided', ev)
        else:
            k = 'uninit-stack-lib'
            txt = 'stack read %s (%s, inside a library callee): %s; %s' % (pc, side, 'decided ' + dec if not undecided else 'undecided', ev)
        out.setdefault((d, f, fn, k), txt)
    return [(d, f, fn, k, t) for (d, f, fn, k), t in out.items()]

if __name__ == '__main__':
    sys.exit(main(sys.argv))
