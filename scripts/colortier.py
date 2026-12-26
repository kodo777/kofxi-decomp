"""Colouring tier (CPU only, no Claude): apply scripts/colorsolve.py's suggestions to register-only rows mechanically.

For each open row whose saved attempt differs from the target in register fields only (docs/PARKED.tsv kind `register`):
  1. colorsolve.py --json on the attempt (every function of the unit): pairs "colour X before Y" with what flips them;
  2. variants from the suggestions that have a source form:
       decl-before  (two declared variables)  -> move Y's declaration in front of X's (same list: reorder), and move X's after Y's;
       temp-to-var / create-first with two declared variables in the pair -> the same moves;
       all decl moves of the round applied together;
     suggestions with no mechanical source form (a spill-cost change = a use count, a compiler temporary with no variable)
     are reported, not applied;
  3. each variant is compiled standalone (scripts/gap.sh, the build's flags) and compared with the target word by word
     (relocations masked); the best variant that differs in fewer words becomes the base of the next round (3 rounds at most);
  4. a variant equal to the target goes through scripts/trysrc.py (fn.py start, fn.py check, make verify) and is committed
     `match: ... via colortier`, like scripts/permport.py does for the permuter.
Rows it cannot solve stay for the permuter. Each row is tried once per version of its attempt (build/colortier.tsv: addr, sha1,
result); reports in build/colortier/<unit>.txt.

Usage: python3 -I scripts/colortier.py [ADDR ...] [--min-pct P] [--max-min M] [--rounds N] [--list]
  no ADDR: every open register-only row not yet tried in its current version, closest first; --min-pct (default 0) filters by
  best %; --max-min stops starting new rows after M minutes (pre-flight: COLOR_TIER_MIN); --list prints the candidates only.
Exit: 0, 10 if a match was committed, 3 if the tree or image was not restored."""
import datetime, hashlib, json, os, re, struct, subprocess, sys, time
sys.path.append(os.path.dirname(os.path.abspath(__file__)))
import calibrate as C
import trysrc as T

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PY = sys.executable
WORK = os.path.join(R, 'build', 'ct')
STATE = os.path.join(R, 'build', 'colortier.tsv')
OPEN = ('parked', 'deferred', 'failed', 'retry')
KEYWORDS = {'return', 'goto', 'case', 'else', 'do', 'if', 'while', 'for', 'switch', 'break', 'continue', 'default', 'typedef', 'extern'}

# ------------------------------------------------------------------ queue / survey
def rows():
    out = {}
    for l in open(os.path.join(R, 'docs/QUEUE.md')):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 9 and c[1].isdigit() and c[2].startswith('0x'): out[int(c[2], 16)] = c
    return out

def kinds():
    k = {}
    p = os.path.join(R, 'docs/PARKED.tsv')
    if os.path.exists(p):
        for l in open(p):
            c = l.rstrip('\n').split('\t')
            if len(c) > 5 and c[0].startswith('0x'): k[int(c[0], 16)] = (c[4], c[5])
    return k

def pcts():
    return {int(l.split('\t')[0], 16): float(l.split('\t')[1]) for l in open(os.path.join(R, 'config/queue_pct.tsv')) if l.startswith('0x')}

def state():
    s = {}
    if os.path.exists(STATE):
        for l in open(STATE):
            c = l.rstrip('\n').split('\t')
            if len(c) >= 3: s[c[0]] = c[1]
    return s

# ------------------------------------------------------------------ compile and compare
def symname(addr):
    for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
        m = re.match(r'(\w+) = (0x[0-9A-Fa-f]+);', l)
        if m and int(m.group(2), 16) == addr and not m.group(1).startswith(('g_', 'D_')): return m.group(1)
    return 'FUN_%08x' % addr

def regonly(a, b):
    op = a >> 26
    if op != b >> 26 or op in (2, 3): return False
    if op == 0: return (a & 0x3F) == (b & 0x3F) and ((a >> 6) & 31) == ((b >> 6) & 31)
    if op == 0x11: return (a & 0x3F) == (b & 0x3F) and (a >> 21 & 31) == (b >> 21 & 31)
    return (a & 0xFFFF) == (b & 0xFFFF)

def score(u, text, funcs):
    """(differing words, register-only?) of the unit's functions; None if it does not compile or a length differs"""
    d = os.path.join(WORK, 'v'); os.makedirs(d, exist_ok=True)
    inc = os.path.join(WORK, 'include')
    if not os.path.islink(inc): os.symlink(os.path.join(R, 'include'), inc)   # "../include/x.h" from build/ct/v/
    src = os.path.join(d, u + '.c'); o = os.path.join(d, u + '.o')
    open(src, 'w').write(text)
    if os.path.exists(o): os.remove(o)
    subprocess.run([os.path.join(R, 'scripts/gap.sh'), 'mwcps2-3.0.1b198-051011', src, o, '-O4,p', '-i', os.path.join(R, 'src'),
                    '-i', os.path.join(R, 'include')], capture_output=True, cwd=R)
    if not os.path.exists(o): return None
    bad = 0; reg = True
    for addr, size in funcs:
        try: new, rel = C.extract(o, symname(addr), size)
        except Exception: return None
        orig = C.original(addr, size)
        while len(orig) > len(new) and orig[-4:] == b'\0\0\0\0': orig = orig[:-4]
        if len(new) != len(orig): return None
        for i in range(len(orig) // 4):
            a, = struct.unpack_from('<I', orig, i * 4); b, = struct.unpack_from('<I', new, i * 4)
            if i in rel:
                m = 0xFC000000 if (a >> 26) in (2, 3) else 0xFFFF0000; a &= m; b &= m
            if a != b:
                bad += 1; reg = reg and regonly(a, b)
    return bad, reg

# ------------------------------------------------------------------ declarations
DEF = re.compile(r'^[A-Za-z_][^;{}()=#]*?\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{', re.M)
def body_span(text, name):
    for m in DEF.finditer(text):
        if m.group(1) != name: continue
        i = m.end(); depth = 1
        while i < len(text) and depth:
            depth += {'{': 1, '}': -1}.get(text[i], 0); i += 1
        return m.end(), i
    return None

def split_top(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '([{': depth += 1
        elif ch in ')]}': depth -= 1
        if ch == ',' and depth == 0: out.append(cur); cur = ''
        else: cur += ch
    out.append(cur)
    return [x.strip() for x in out]

LINE = re.compile(r'^([ \t]+)((?:(?:const|volatile|unsigned|signed|register|static|struct|union|enum)\s+)*[A-Za-z_]\w*)\s+([^;{}]+);[ \t]*$')
def decls(text, span):
    """{var: (line index, declarator index, indent, type, declarator text)} for the declarations in the function body"""
    out = {}
    lines = text.split('\n')
    pos = 0
    for li, l in enumerate(lines):
        start, pos = pos, pos + len(l) + 1
        if start < span[0] or start >= span[1]: continue
        m = LINE.match(l)
        if not m or m.group(2).split()[-1] in KEYWORDS or m.group(2).split()[0] in KEYWORDS: continue
        for di, d in enumerate(split_top(m.group(3))):
            n = re.match(r'[*\s]*([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?:=.*)?$', d, re.S)
            if not n: break
            out.setdefault(n.group(1), (li, di, m.group(1), m.group(2), d))
    return out

def move_before(text, fname, y, x):
    """text with y's declaration moved in front of x's (same declaration list: reordered); None if not applicable"""
    span = body_span(text, fname)
    if not span: return None
    D = decls(text, span)
    if x not in D or y not in D: return None
    lines = text.split('\n')
    lx, dx, ix, tx, _ = D[x]; ly, dy, iy, ty, decl_y = D[y]
    if lx == ly:
        m = LINE.match(lines[lx]); parts = split_top(m.group(3))
        if dy < dx: return None
        p = parts.pop(dy); parts.insert(dx, p)
        lines[lx] = '%s%s %s;' % (m.group(1), m.group(2), ', '.join(parts))
        return '\n'.join(lines)
    if ly < lx and lines[ly].startswith(ix) and len(iy) == len(ix): return None   # already declared earlier in the same block
    m = LINE.match(lines[ly]); parts = split_top(m.group(3)); parts.pop(dy)
    if parts: lines[ly] = '%s%s %s;' % (m.group(1), m.group(2), ', '.join(parts))
    else: lines[ly] = None
    new = '%s%s %s;' % (ix, ty, decl_y)
    lines.insert(lx, new)
    return '\n'.join(l for l in lines if l is not None)

def move_after(text, fname, x, y):
    """x's declaration moved to just after y's (the other way to make y numbered first)"""
    span = body_span(text, fname)
    if not span: return None
    D = decls(text, span)
    if x not in D or y not in D: return None
    lines = text.split('\n')
    lx, dx, ix, tx, decl_x = D[x]; ly, dy, iy, ty, _ = D[y]
    if lx == ly: return None   # move_before covers it
    m = LINE.match(lines[lx]); parts = split_top(m.group(3)); parts.pop(dx)
    if parts: lines[lx] = '%s%s %s;' % (m.group(1), m.group(2), ', '.join(parts))
    else: lines[lx] = None
    lines.insert(ly + 1, '%s%s %s;' % (iy, tx, decl_x))
    return '\n'.join(l for l in lines if l is not None)

def is_var(n): return n and n != '-' and not n.startswith('@') and not re.fullmatch(r'n\d+', n)

REGS = {'zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 'sp', 'ra', 'gp', 'fp', 's8'} | {'t%d' % i for i in range(10)} | {'s%d' % i for i in range(8)}
def symbols_of(defn):
    """source names an instruction listing mentions: user variables and globals (m:NAME+off), not nodes, temporaries or registers"""
    if not defn: return []
    ops = defn.split(None, 1)[1] if ' ' in defn else ''
    out = []
    for t in re.findall(r'm:([A-Za-z_]\w*)|\b([A-Za-z_]\w*)\b', ops):
        n = t[0] or t[1]
        if n in REGS or re.fullmatch(r'n\d+|[kr]\d+', n) or n in out: continue
        out.append(n)
    return out

def stmt_lines(text, span):
    """indices of simple statement lines in the function body (one statement ending in ';', no braces, not a declaration)"""
    lines = text.split('\n'); out = []; pos = 0
    for li, l in enumerate(lines):
        start, pos = pos, pos + len(l) + 1
        if start < span[0] or start >= span[1]: continue
        st = l.strip()
        if not st.endswith(';') or '{' in st or '}' in st or st.startswith(('return', 'break', 'continue', 'goto', 'case', 'default')): continue
        m = LINE.match(l)
        if m and m.group(2).split()[0] not in KEYWORDS and not re.match(r'[A-Za-z_]\w*\s*(?:\[|\.|->|=|\+\+|--|\()', st): continue   # a declaration
        out.append(li)
    return out

def moves(text, fname, name, up):
    """variants moving the first statements that mention `name` up (or down) by one and two statements in the same block"""
    span = body_span(text, fname)
    if not span: return []
    lines = text.split('\n'); S = stmt_lines(text, span); Sset = set(S); out = []
    hits = [li for li in S if re.search(r'\b%s\b' % re.escape(name), lines[li])][:3]
    ind = lambda l: len(l) - len(l.lstrip())
    for li in hits:
        for k in (1, 2):
            L = list(lines); cur = li; ok = True
            for _ in range(k):
                nb = cur - 1 if up else cur + 1
                if nb not in Sset or ind(L[nb]) != ind(L[cur]): ok = False; break
                L[cur], L[nb] = L[nb], L[cur]; cur = nb
            if ok: out.append(('%s: statement %d mentioning %s %s by %d' % (fname, li + 1, name, 'up' if up else 'down', k), '\n'.join(L)))
    return out

def variants(text, sugg, funcs_by_sym):
    out = []; seen = set(); combined = text; notes = []
    for s in sugg:
        f = s['func']; x, y = s.get('x', ''), s.get('y', '')
        if s['kind'] == 'cost':
            notes.append('cost %+d on %s (%s before %s): a use-count change, no mechanical source form' % (s['delta'], s['node'], x, y)); continue
        if not (is_var(x) and is_var(y)):
            # values with no declared variable: they are created in statement order, so move the statement that makes y's
            # source operands earlier, or x's later (any byte-identical result is right by definition)
            ys = s.get('ysrc') or symbols_of(s.get('ydef', '')); xs = s.get('xsrc') or symbols_of(s.get('xdef', ''))
            mv = [v for n in ys for v in moves(text, f, n, True)] + [v for n in xs for v in moves(text, f, n, False)]
            if not mv: notes.append('%s: %s before %s (%s): no declared variable pair and no statement to move' % (s['kind'], x, y, s.get('ydef', '')))
            for label, t in mv[:8]:
                if t != text and t not in seen: seen.add(t); out.append((label, t))
            continue
        span = body_span(text, f); D = decls(text, span) if span else {}
        if x not in D or y not in D:
            notes.append('%s: %s before %s: %s' % (s['kind'], x, y, 'a parameter (its number is its place in the parameter list: the ABI fixes it)'
                         if span and re.search(r'\b(%s|%s)\b' % (re.escape(x), re.escape(y)), text[text.rfind('(', 0, span[0]):span[0]]) else 'declaration not found as a simple declaration line'))
            continue
        for label, t in (('%s: declare %s before %s' % (f, y, x), move_before(text, f, y, x)),
                         ('%s: declare %s after %s' % (f, x, y), move_after(text, f, x, y))):
            if t and t != text and t not in seen: seen.add(t); out.append((label, t))
        c2 = move_before(combined, f, y, x)
        if c2: combined = c2
    if combined != text and combined not in seen: out.append(('all declaration moves of the round', combined))
    return out, notes

# ------------------------------------------------------------------ one row
def solve(addr, rounds, log):
    u = T.unit(addr)
    path = os.path.join(R, 'nonmatching', u + '.c')
    orig_text = open(path).read()
    import colorsolve as CS
    funcs = CS.functions_in(path) or [(addr, None)]
    funcs = [(a, s) for a, s in funcs if s]
    syms = {symname(a): a for a, s in funcs}
    text = orig_text
    base = score(u, text, funcs)
    log.append('0x%x %s: %d function(s), the saved attempt differs in %s words' % (addr, u, len(funcs), base[0] if base else '?'))
    if not base: return 'error: the saved attempt does not compile standalone'
    tried = []
    for rnd in range(rounds):
        d = os.path.join(WORK, 'v'); os.makedirs(d, exist_ok=True)
        cur = os.path.join(d, u + '.c'); open(cur, 'w').write(text)
        j = os.path.join(WORK, u + '.json')
        if os.path.exists(j): os.remove(j)
        p = subprocess.run([PY, '-I', os.environ.get('COLORSOLVE') or os.path.join(R, 'scripts/colorsolve.py'), '0x%x' % addr, '--src', cur, '--json', j],
                           capture_output=True, text=True, cwd=R)   # COLORSOLVE: a stand-in script (scripts/test-batch.sh)
        if not os.path.exists(j):
            log.append('  round %d: colorsolve failed: %s' % (rnd + 1, (p.stdout + p.stderr).strip()[-200:])); break
        sg = json.load(open(j))
        if sg['errors']:
            ni = re.search(r'not implemented: \w+', ' '.join(sg['errors']))
            log.append('  round %d: colorsolve: %s' % (rnd + 1, 'the diagnostic compiler cannot build this source (%s; '
                       'e.g. #pragma opt_unpromotetypes, docs/TOOLS.md)' % ni.group(0) if ni else '; '.join(e[:150] for e in sg['errors'])))
        V, notes = variants(text, sg['suggestions'], syms)
        for n in notes: log.append('  round %d: not applied: %s' % (rnd + 1, n))
        if not V:
            log.append('  round %d: no variant to try%s' % (rnd + 1, '' if sg['suggestions'] or sg['errors'] else
                       ' (colorsolve found no "colour X before Y" pair: the differing registers come from lower-free/callee-saved order or a physical register)')); break
        best = None
        for label, t in V:
            sc = score(u, t, funcs)
            log.append('  round %d: %-60s -> %s' % (rnd + 1, label[:60], 'does not compile / length differs' if sc is None else '%d words%s' % (sc[0], '' if sc[1] else ' (now structural)')))
            tried.append((label, sc))
            if sc and (best is None or sc[0] < best[0][0]): best = (sc, label, t)
        if not best or best[0][0] >= base[0]: log.append('  round %d: no variant beats %d words' % (rnd + 1, base[0])); break
        base, text = best[0], best[2]
        log.append('  round %d: kept "%s" (%d words)' % (rnd + 1, best[1], base[0]))
        if base[0] == 0:
            good, pc, out = T.attempt(addr, text)
            if good:
                ok = T.done(addr, 'match: %s (0x%X) via colortier: %s\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>' % (symname(addr), addr, best[1]))
                return 'MATCH' if ok else 'match in the standalone compile, fn.py done refused'
            return 'standalone compile equal, but fn.py check: %s' % ','.join(pc)
    return 'no match (%s words left)' % base[0] if base else 'no match'

def main():
    a = sys.argv[1:]
    def opt(n, d, conv):
        if n in a:
            i = a.index(n); v = conv(a[i + 1]); del a[i:i + 2]; return v
        return d
    if a and a[0] in ('-h', '--help'): print(__doc__, file=sys.stderr); sys.exit(2)
    try:
        minp = opt('--min-pct', 0.0, float); maxm = opt('--max-min', 0.0, float); rounds = opt('--rounds', 3, int)
    except (ValueError, IndexError): print(__doc__, file=sys.stderr); sys.exit(2)
    lst = '--list' in a; a = [x for x in a if x != '--list']
    os.chdir(R)
    Q = rows(); K = kinds(); P = pcts(); S = state()
    def hsh(addr):
        p = 'nonmatching/%s.c' % T.unit(addr)
        return hashlib.sha1(open(p, 'rb').read()).hexdigest() if os.path.exists(p) else None
    if a:
        try: todo = [int(x, 16) for x in a]
        except ValueError: print(__doc__, file=sys.stderr); sys.exit(2)
    else:
        todo = [x for x, c in Q.items() if c[8] in OPEN and K.get(x, ('',))[0] == 'register' and P.get(x, 0) >= minp
                and hsh(x) and S.get('0x%x' % x) != hsh(x)]
        todo.sort(key=lambda x: (-P.get(x, 0), int(Q[x][4]) if Q[x][4].isdigit() else 0))
    if lst:
        for x in todo: print('0x%x\t%s\t%s\t%s' % (x, P.get(x, '-'), K.get(x, ('-', '-'))[1], Q[x][8] if x in Q else '-'))
        return 0
    T.refuse()
    t0 = time.time(); rc = 0
    os.makedirs(WORK, exist_ok=True)
    for x in todo:
        if maxm and time.time() - t0 > maxm * 60: print('colortier: time cap (%g min) reached' % maxm); break
        if not os.path.exists('nonmatching/%s.c' % T.unit(x)): continue
        h = hsh(x); log = []
        try: res = solve(x, rounds, log)
        except SystemExit: raise
        except Exception as e: res = 'error: %s' % e
        os.makedirs(os.path.join(R, 'build', 'colortier'), exist_ok=True)
        open(os.path.join(R, 'build', 'colortier', T.unit(x) + '.txt'), 'w').write('\n'.join(log + ['result: ' + res, '']))
        with open(STATE, 'a') as f: f.write('0x%x\t%s\t%s\t%s\n' % (x, h, datetime.date.today().isoformat(), res))
        print('0x%X: %s' % (x, res), flush=True)
        if res == 'MATCH': rc = 10
        if not T.clean(): print('colortier: tree dirty after 0x%x' % x); sys.exit(3)
    return rc

if __name__ == '__main__':
    sys.exit(main())
