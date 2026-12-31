#!/usr/bin/env python3
"""tb_pick.py KIND : pick the fixture of a test by property, from the current tree (no test hard-codes a function address: rows match,
lose their port rows or change status, so a fixed address goes stale). Prints one tab-separated line, the first field the address;
exit 1 with the reason on stderr when nothing qualifies (the caller reports a FAIL).
  pguard     scripts/test-portguard.sh: an open queue row with a saved attempt (nonmatching/, no src/) and a port_verified row with a
             mipsdiff method whose stored recipe (config/port_recipes.tsv) has every --base image here; the attempt defines the function
             once as `TYPE FUN_x(...)` (TYPE void, an integer type or float), so a stub with its signature can replace it; the
             quickest recorded recheck first (git log 'port: recheck after': 'N runs in S s'; none recorded or > PGUARD_MAX_S, default 300: not a candidate), then the fewest recipe runs.  -> ADDR UNIT FUNC TYPE PARAMS N
  dupunit    scripts/duptest.py: a matched unit with one config/cfiles.tsv row and no .data/.rodata range, defining exactly three
             functions with addresses (no static functions), in address order from the unit's start, one calling another.
             -> UNIT F1 A1 S1 F2 A2 S2 F3 A3 S3 N (S: bytes to the next function / the unit's end)
  colortier  scripts/test-batch.sh (group parked): an open register-only candidate (scripts/colortier.py --list order) whose attempt
             defines its function with a named first parameter.  -> ADDR UNIT PARAM N
  rename     scripts/test-permport-rename.sh: a matched one-function unit whose function was renamed from its address name
             (calib/rename_log.tsv), that uses a global renamed from its address name, a renamed struct member (text entry) as an
             rvalue, an address-named global (g_<hex>) and a named callee with an address; smallest unit first.
             -> ADDR UNIT FUNC GLOBAL GLOBAL_ADDR GLOBAL_OLD MEMBER MEMBER_OLD DATA CALLEE CALLEE_ADDR N
  region     scripts/test-perm-regions.sh: a matched one-function unit that includes symbols.h and has a call statement on one line at
             the function's top level (4 spaces, `...(...);`, not a declaration or a return); smallest unit first.
             -> ADDR UNIT STATEMENT N
  alias      scripts/test-batch.sh (group alias): an address inside a struct/array global of include/*.h (scripts/structguard.py's
             ranges), not its start and with no symbol of its own: a symbol there is what the struct alias guard refuses.
             -> ADDR GLOBAL FORM N (FORM: the member form structguard's refusal names)
  declorder  scripts/test-batch.sh (group portfix): a function defined in src/ with integer and float parameters (the census's own
             parser), and another matched unit to append a declaration to; PARAMS is the definition's list with its first integer and
             first float parameter swapped (census decl-order).  -> FUNC RET PARAMS TARGET_UNIT N
  namingbundle  scripts/test-batch.sh (group naming): the fixture bundle `ntest` (fixed composition, so the live bundles' progress
             cannot change what the naming scenarios test, user 2026-12-31): four unnamed matched game functions over 32 bytes
             (bodies: the valid, rejected and Stub-with-a-body proposals) and one trivial one (empty or a constant return,
             naming.trivial: a Stub name it must accept), lowest addresses first, the trivial one last.  -> ADDRS(comma, hex) N
  hostfn     scripts/test-batch.sh (group portfix): a FUN_<addr> function the port's platform layer defines (scripts/portunit.py
             host_functions).  -> FUNC FILE N
"""
import collections, os, re, subprocess, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
OPEN = {'todo', 'retry', 'failed', 'parked', 'deferred', 'blocked'}
TYPES = r'(?:unsigned |signed )?(?:void|int|short|char|long|float)'


def queue():
    st = {}
    for l in open('docs/QUEUE.md'):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 9 and c[2].startswith('0x'): st[int(c[2], 16)] = c[8]
    return st


def tsv(p):
    return [l.rstrip('\n').split('\t') for l in open(p) if l.strip() and not l.startswith('#')] if os.path.exists(p) else []


def addrs():
    A = {}
    for l in open('config/symbol_addrs.txt'):
        m = re.match(r'(\w+) = 0x([0-9A-Fa-f]+);', l)
        if m: A[m.group(1)] = int(m.group(2), 16)
    return A


def one_function_units():   # matched units with one row in config/cfiles.tsv and one function definition in src/<unit>.c
    n = collections.Counter(c[0] for c in tsv('config/cfiles.tsv'))
    for f in sorted(os.listdir('src')):
        m = re.fullmatch(r'fun_([0-9a-f]{8})\.c', f)
        if not m or n[f[:-2]] != 1: continue
        s = open('src/' + f).read()
        defs = re.findall(r'^\w[\w \*]*?\b(\w+)\([^;{]*\)\s*\n\{', s, re.M)
        if len(defs) == 1: yield int(m.group(1), 16), f[:-2], defs[0], s


def size(a, u):
    r = [c for c in tsv('config/cfiles.tsv') if c[0] == u]
    return int(r[0][2], 16) - int(r[0][1], 16) if r else 1 << 30


def recheck_secs():   # {addr: seconds} of the latest recorded recheck ('port: recheck after ADDR' commits: 'N runs in S s')
    out = {}
    log = subprocess.run(['git', 'log', '--format=%x00%s%n%b', '--grep=^port: recheck after'], capture_output=True, text=True).stdout
    for e in log.split('\x00'):
        m = re.match(r'port: recheck after (0x[0-9A-Fa-f]+)', e); t = re.search(r'\b\d+ runs in (\d+) s\b', e)
        if m and t: out.setdefault(int(m.group(1), 16), int(t.group(1)))
    return out


PGUARD_MAX_S = int(os.environ.get('PGUARD_MAX_S', 300))


def pguard():
    st = queue(); meth = {c[0]: c[1] for c in tsv('config/port_verified.tsv')}; cand = []; secs = recheck_secs()
    for c in tsv('config/port_recipes.tsv'):
        k, args = c[0], (c + ['', ''])[2]
        m = re.fullmatch(r'fun_([0-9a-f]{8})', k)
        if not m or not meth.get(k, '').startswith('mipsdiff'): continue
        a = int(m.group(1), 16)
        if st.get(a) not in OPEN or os.path.exists('src/%s.c' % k) or not os.path.exists('nonmatching/%s.c' % k): continue
        bases = re.findall(r'--base (\S+)', args)
        if not bases or not all(os.path.exists(b) for b in bases): continue
        s = open('nonmatching/%s.c' % k).read(); f = 'FUN_%08x' % a
        d = re.search(r'^(%s) %s\(([^()]*)\)\s*\n\{' % (TYPES, f), s, re.M)
        if not d or '...' in d.group(2) or len(re.findall(r'^\w[^\n;]* %s\([^()]*\)\s*\n\{' % f, s, re.M)) != 1: continue   # one definition (prototypes are fine)
        runs = int((re.search(r'--runs (\d+)', args) or [0, 10 ** 9])[1])
        if secs.get(a, 10 ** 9) > PGUARD_MAX_S: continue   # the test runs two full rechecks: a slow (or never timed) recipe would take hours
        cand.append((secs[a], runs, a, k, f, d.group(1), d.group(2).strip() or 'void'))
    if not cand: sys.exit('pguard: no open row with a saved attempt, a port_verified mipsdiff row, its base images here and a recorded recheck <= %d s' % PGUARD_MAX_S)
    z, r, a, k, f, t, pl = sorted(cand)[0]
    return [hex(a), k, f, t, pl, len(cand)]


def colortier():
    L = subprocess.run([sys.executable, '-I', 'scripts/colortier.py', '--list'], capture_output=True, text=True).stdout.split('\n')
    cand = []
    for l in L:
        if not l.strip(): continue
        a = int(l.split('\t')[0], 16); u = 'fun_%08x' % a; p = 'nonmatching/%s.c' % u
        if not os.path.exists(p): continue
        d = re.search(r'^\w[^\n]*\bFUN_%08x\(([^()]*)\)\s*\n\{' % a, open(p).read(), re.M)
        if not d or d.group(1).strip() in ('', 'void'): continue
        q = re.search(r'(\w+)\s*$', d.group(1).split(',')[0].strip())
        if q: cand.append((a, u, q.group(1)))
    if not cand: sys.exit('colortier: no open register-only candidate (colortier.py --list) whose function has a named parameter')
    a, u, p = cand[0]
    return [hex(a), u, p, len(cand)]


def rename():
    log = tsv('calib/rename_log.tsv'); A = addrs()
    fold = {c[3]: c[2] for c in log if c[1] == 'sym' and re.fullmatch(r'FUN_[0-9a-f]{8}', c[2])}
    gold = {c[3]: c[2] for c in log if c[1] == 'sym' and re.fullmatch(r'g_[0-9a-f]+', c[2]) and not re.fullmatch(r'g_[0-9a-f]+', c[3])}
    mold = {c[3]: c[2] for c in log if c[1] == 'text' and re.fullmatch(r'\w+\.\w+', c[2]) and re.fullmatch(r'\w+\.\w+', c[3])}
    newest = {}   # a name renamed again later is not the current one
    for c in log: newest[c[2]] = c[3]
    cand = []
    for a, u, f, s in one_function_units():
        if fold.get(f) != 'FUN_%08x' % a: continue
        G = [g for g in gold if g not in newest and g in A and re.search(r'\b%s\b' % g, s)]
        # a member read as an rvalue (not assigned, incremented, indexed or address-taken), so inline_fn(old) can stand for it
        M = [m for m in mold if m not in newest and re.search(r'(?<![&\w.])%s(?!\s*(?:=[^=]|\+\+|--|[-+*/|&^]=|\[|\.))' % re.escape(m), s)]
        D = sorted({g for g in re.findall(r'\bg_[0-9a-f]{6,8}\b', s) if g in A})
        C = sorted({c for c in re.findall(r'\b([a-z]\w*_\w+)\(', s) if c in A and c != f and A[c] < 0x358400})
        if G and M and D and C: cand.append((size(a, u), a, u, f, G[0], M[0], D[0], C[0]))
    if not cand: sys.exit('rename: no matched one-function unit with a renamed function, global and member, an address-named global and a callee')
    z, a, u, f, g, m, d, c = sorted(cand)[0]
    return [hex(a), u, f, g, hex(A[g]), gold[g], m, mold[m], d, c, hex(A[c]), len(cand)]


def region():
    cand = []
    for a, u, f, s in one_function_units():
        if '#include "symbols.h"\n' not in s or 'PERM_' in s: continue
        st = [l for l in s.split('\n') if re.fullmatch(r'    (?!return\b|if\b|for\b|while\b|switch\b|do\b|case\b|goto\b)[^\s{}][^{};]*\([^{};]*\);', l)
              and not re.match(r'    (?:(?:unsigned|signed|const|static|struct|volatile)\s+)*\w+[\s\*]+\w+\s*(?:=|;|\[)', l)]
        st = [l for l in st if s.count(l + '\n') == 1]
        if st: cand.append((size(a, u), a, u, st[0].strip()))
    if not cand: sys.exit('region: no matched one-function unit with a one-line call statement at its top level')
    z, a, u, l = sorted(cand)[0]
    return [hex(a), u, l, len(cand)]


def alias():
    sys.path.insert(0, 'scripts'); import structguard as SG
    Rg, M = SG.load(); used = {int(c[0], 16) for c in tsv('calib/symbols.tsv') if c[0].startswith('0x')}; cand = []
    for st, e, n, t, c, es, h in Rg:
        a = next((x for x in range(st + 1, min(e, st + 64)) if x not in used), None)
        if a is not None and e - st > 1: cand.append((st, a, n))
    if not cand: sys.exit('alias: no struct/array global of include/*.h with a free address inside')
    st, a, n = cand[0]
    return [hex(a), n, SG.find(Rg, M, a)[1], len(cand)]   # the member form structguard's refusal names


def dupunit():
    A = addrs(); cand = []
    for c in tsv('config/cfiles.tsv'):
        if len(c) < 3 or not os.path.exists('src/%s.c' % c[0]) or any(x not in ('', '-') for x in c[3:]): continue
        if sum(1 for d in tsv('config/cfiles.tsv') if d[0] == c[0]) != 1: continue
        s = open('src/%s.c' % c[0]).read()
        defs = re.findall(r'^\w[\w \*]*?\b(\w+)\([^;{]*\)\s*\n\{', s, re.M)
        if len(defs) != 3 or len(set(defs)) != 3 or not all(d in A for d in defs) or re.search(r'^static\b[^;=]*\(', s, re.M): continue
        if defs != sorted(defs, key=A.get): continue   # file order is address order
        st, en = int(c[1], 16), int(c[2], 16); ad = [A[d] for d in defs] + [en]
        if ad[0] != st: continue
        body = {d: s[s.index(d + '('):] for d in defs}
        if not any(re.search(r'\b%s\(' % o, body[d][len(d) + 1:]) for d in defs for o in defs if o != d): continue   # one calls another
        cand.append((en - st, c[0], [(d, ad[i], ad[i + 1] - ad[i]) for i, d in enumerate(defs)]))
    if not cand: sys.exit('dupunit: no matched one-row unit (no data ranges) with three address-ordered functions, one calling another')
    z, u, F = sorted(cand)[0]
    return [u] + [x for d, a, n in F for x in (d, hex(a), hex(n))] + [len(cand)]


def declorder():
    sys.path.insert(0, 'scripts'); import passthrough_census as PC
    def fl(p): return re.search(r'\b(float|double)\b', p) and '*' not in p
    defs, units = {}, sorted(f for f in os.listdir('src') if re.fullmatch(r'fun_[0-9a-f]{8}\.c', f))
    for f in units:
        for name, ret, params, body in PC.defs_in('src/' + f):
            if '...' in ''.join(params) or any('(' in q or '[' in q for q in params): continue
            i = next((k for k, q in enumerate(params) if not fl(q)), None); j = next((k for k, q in enumerate(params) if fl(q)), None)
            if i is None or j is None or name in defs: continue
            sw = list(params); sw[i], sw[j] = sw[j], sw[i]
            defs[name] = (f, ret, ', '.join(sw))
    if not defs: sys.exit('declorder: no function in src/ with both integer and float parameters')
    name = sorted(defs)[0]; f, ret, pl = defs[name]
    target = next(u for u in units if u != f)
    return [name, ret, pl, target[:-2], len(defs)]


def hostfn():
    sys.path.insert(0, 'scripts'); import portunit as PU
    H = {n: p for n, p in PU.host_functions().items() if re.fullmatch(r'FUN_[0-9a-f]{8}', n)}
    if not H: sys.exit('hostfn: the platform layer (port/**.c) defines no FUN_<addr> function')
    n = sorted(H)[0]
    return [n, H[n], len(H)]


def namingbundle():
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import naming as NM
    Q = NM.queue(); S = NM.symnames()
    c = sorted((a, s) for a, (n, s, st, _) in Q.items() if st == 'matched' and NM.unnamed(S.get(a, n)) and NM.game(a))
    body = [a for a, s in c if s > 32 and not NM.trivial(a, s)][:4]
    triv = [a for a, s in c if NM.trivial(a, s) and a > (body[-1] if body else 0)][:1] or [a for a, s in c if NM.trivial(a, s)][:1]
    if len(body) < 4 or not triv: sys.exit('namingbundle: %d unnamed matched functions with a body, %d trivial (4 and 1 needed)' % (len(body), len(triv)))
    return ','.join('%x' % a for a in body + triv), 5


if __name__ == '__main__':
    K = {'pguard': pguard, 'colortier': colortier, 'rename': rename, 'region': region, 'alias': alias, 'declorder': declorder, 'hostfn': hostfn, 'namingbundle': namingbundle, 'dupunit': dupunit}
    if len(sys.argv) != 2 or sys.argv[1] not in K: print(__doc__, file=sys.stderr); sys.exit(2)
    print('\t'.join(str(x) for x in K[sys.argv[1]]()))
