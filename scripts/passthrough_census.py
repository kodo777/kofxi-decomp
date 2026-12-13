"""Register pass-through census over the C in src/ (matched) and nonmatching/ (parked attempts): places where the C compiles to the
right bytes only because MIPS registers carry a value the C does not name. Native code (fnstat harness, a port) gets garbage there.

  python3 -I scripts/passthrough_census.py [--src-only | --nonmatching-only] [UNIT ...]
  python3 -I scripts/passthrough_census.py --check     weekly (scripts/test-batch.sh --full): exit 1 on a finding that is
        not in config/passthrough_known.tsv (accepted findings with their reason: unit, function, kind, subject, reason;
        subject = the callee, or the registers for `reads`); a known entry no longer found is listed (remove it)

Three kinds, read from the original code (scripts/fnstat/fnstat.py RegFlow: linear scans, delay slots, callees reached first
counted recursively; no control flow, so these are candidates to read, not proofs):
  reads      a function reads an argument register (a0..a3, t0..t3) on entry beyond the integer parameters its C declares
  void-used  a function uses v0 or f0 after calling a function whose C definition is void (or returns it)
  type-used  ... uses v0 after a callee whose C returns float, or f0 after one returning a non-float
  (float registers count everywhere: f12..f19 are the float arguments, numbered apart from a0..t3; f0 the float result)
  short-call a C call passes fewer arguments than the callee reads on entry, and the caller has not written that register before
             the call: the callee gets whatever the caller left there (usually the caller's own argument)
Output: one line per finding (unit, function, kind, detail), then counts; a full run also writes build/passthrough/census.tsv. docs/PORT-STATCHECK.md 'Register pass-through'."""
import os, re, sys

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'fnstat'))
import fnstat as F

ROOT = F.ROOT
DEF = re.compile(r'^([A-Za-z_][\w \t\*]*?)\s*\b(\w+)\s*\(([^;{)]*)\)\s*\{', re.M)

def defs_in(path):
    """[(name, ret, params, body text)] for the function definitions of a unit (top-level: the body ends at a '}' in column 0)"""
    t = re.sub(r'\bPORT_TYPE\((\w[\w \*]*)\)', r'\1', open(path, errors='replace').read())   # (port.h: the port's return type)
    out = []
    for m in DEF.finditer(t):
        if m.group(1).strip() in ('if', 'while', 'for', 'switch', 'return', 'else') or m.group(2) in ('if', 'while', 'for', 'switch'):
            continue
        end = t.find('\n}', m.end())
        params = [p.strip() for p in m.group(3).split(',') if p.strip() and p.strip() != 'void']
        out.append((m.group(2), m.group(1).strip(), params, t[m.end():end if end > 0 else len(t)]))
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
    for n in alldefs:                             # local functions named by address (func_00346050): boundaries and checks too
        m = re.match(r'(?:func|FUN)_([0-9A-Fa-f]{8})$', n)
        if m and n not in syms: syms[n] = (int(m.group(1), 16), True)
    kinds = {n: rkind(ret) for n, (ret, _) in alldefs.items()}
    rf = F.RegFlow(syms, {n: (nint(params), nflt(params)) for n, (_, params) in alldefs.items() if not any('...' in p for p in params)})
    found = []
    for (d, f), ds in perunit.items():
        if d not in dirs or only and f[:-2] not in only and f not in only: continue   # (definitions always come from both)
        for n, ret, params, body in ds:
            if n not in syms or not syms[n][1]: continue
            a = syms[n][0]
            extra = sorted(x for x in rf.entry_args(a) if 4 + nint(params) <= x < 12 or x >= 44 + nflt(params))
            if extra and not any('...' in p for p in params):        # (a variadic definition reads its variable arguments)
                found.append((d, f, n, 'reads', '%s on entry; its C declares %d integer and %d float parameters' % (
                    ','.join(F.regname(x) for x in extra), nint(params), nflt(params))))
            for c, reg in rf.result_uses(a, kinds, kinds.get(n, 'int')):
                if kinds[c] == 'void':
                    found.append((d, f, n, 'void-used', 'uses the result of %s (%s), whose C definition is void' % (c, F.regname(reg))))
                else:
                    found.append((d, f, n, 'type-used', 'uses %s after calling %s, whose C definition returns %s' % (
                        F.regname(reg), c, alldefs[c][0])))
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
    lines = ['%s/%s\t%s\t%s\t%s' % x for x in sorted(found)]
    if '--check' not in argv:
        for l in lines: print(l)
    if not only:                                  # the full census is kept in build/ (a partial run does not overwrite it)
        os.makedirs(os.path.join(ROOT, 'build', 'passthrough'), exist_ok=True)
        with open(os.path.join(ROOT, 'build', 'passthrough', 'census.tsv' if dirs == ['src', 'nonmatching'] else 'census-%s.tsv' % dirs[0]), 'w') as fh:
            fh.write('unit\tfunction\tkind\tdetail\n' + ''.join(l + '\n' for l in lines))
    if '--check' in argv:
        def subject(k, txt):
            return txt.split()[0] if k == 'reads' else re.search(r'(?:calls|result of|after calling) (\w+)', txt).group(1)
        known = {}
        kp = os.path.join(ROOT, 'config', 'passthrough_known.tsv')
        for l in open(kp) if os.path.exists(kp) else []:
            c = l.rstrip('\n').split('\t')
            if len(c) >= 5 and not l.startswith('#'): known[tuple(c[:4])] = c[4]
        keys = {('%s/%s' % (d, f), n, k, subject(k, txt)) for d, f, n, k, txt in found}
        new = sorted(keys - set(known)); gone = sorted(set(known) - keys)
        for x in new: print('NEW\t' + '\t'.join(x))
        for x in gone: print('GONE\t' + '\t'.join(x) + '\t(no longer found: remove it from config/passthrough_known.tsv)')
        print('# passthrough census: %d finding%s, %d known, %d new' % (len(keys), '' if len(keys) == 1 else 's', len(keys & set(known)), len(new)))
        return 1 if new else 0
    kinds = {}
    for d, _, _, k, _ in found: kinds[(d, k)] = kinds.get((d, k), 0) + 1
    print('# ' + ', '.join('%s %s: %d' % (d, k, v) for (d, k), v in sorted(kinds.items())) if found else '# no findings')
    return 0

if __name__ == '__main__':
    sys.exit(main(sys.argv))
