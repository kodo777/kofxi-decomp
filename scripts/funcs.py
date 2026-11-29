"""One shared prototype per function (docs/PASS-PLAN.md T5): survey the units' private function declarations against the
matched definitions, write include/funcs.h, and remove the private declarations it replaces.

  python3 -I scripts/funcs.py survey [--list KIND]    counts per class (safe / conflict / private-type / ...), read-only
  python3 -I scripts/funcs.py apply [LO HI] [--only NAMES] [--also NAMES]
        add the safe functions with address LO <= addr < HI (default all) to include/funcs.h and remove the units'
        private declarations of them (--only: just these names; --also: add these conflict-class names using the
        definition's prototype). Then build and `make verify` yourself (scratch worktree).

Classes (per function):
  safe        every private declaration has the definition's types (parameter names ignored), and every type is a shared
              one (builtin, headers included by src/symbols.h)
  nodef       no C definition yet: left private, so the unit that matches it later is free to pick its types
  upgrade     a C definition exists and every private declaration matches it or is an old-style `f()` with its return type
  conflict-def    a private declaration's types disagree with the C definition (or the definition is old-style)
  conflict-nodef  no C definition and the private declarations disagree (left private)
  private     the prototype uses a unit-private type (struct/typedef defined in a .c file)
  shared      already declared in src/symbols.h or include/*.h (left alone)
  static      defined static
  excluded    listed in config/funcs_exclude.txt (a unit calls it in a way the prototype rejects or that changes code)
  object      some unit declares the name as an object (`extern char FUN_x[];`, address use); left private
Declarations are compared as type signatures: names stripped, whitespace normalised, `T a[]` parameters as `T *`."""
import collections, glob, os, re, sys

KW = set('void char short int long float double signed unsigned const volatile struct union enum register extern static inline'.split())


def strip_comments(t): return re.sub(r'/\*.*?\*/|//[^\n]*', lambda m: ' ' * len(m.group(0)) if '\n' not in m.group(0) else re.sub(r'[^\n]', ' ', m.group(0)), t, flags=re.S)


def toplevel(t):
    """Top-level items of a (comment-stripped) C text: (kind, text, start, end); kind 'stmt' (`;`-terminated at depth 0),
    'def' (signature text of a function definition, the body skipped), 'pp' (preprocessor line)."""
    out, i, n, start, depth = [], 0, len(t), 0, 0
    while i < n:
        c = t[i]
        if c == '#' and depth == 0 and t[start:i].strip() == '':
            j = t.find('\n', i); j = n if j < 0 else j
            while t[j - 1] == '\\' and j < n: j = t.find('\n', j + 1); j = n if j < 0 else j
            out.append(('pp', t[i:j], i, j)); i = start = j + 1; continue
        if c in '"\'':
            j = i + 1
            while j < n and t[j] != c: j += 2 if t[j] == '\\' else 1
            i = j + 1; continue
        if c == '{':
            if depth == 0 and re.search(r'\)\s*$', t[start:i]) and not re.match(r'\s*(typedef|struct|union|enum)\b', t[start:i]) and '=' not in t[start:i]:
                out.append(('def', t[start:i], start, i))
                d = 1; i += 1
                while i < n and d:
                    if t[i] in '"\'':
                        q = t[i]; i += 1
                        while i < n and t[i] != q: i += 2 if t[i] == '\\' else 1
                    elif t[i] == '{': d += 1
                    elif t[i] == '}': d -= 1
                    i += 1
                start = i; continue
            depth += 1
        elif c == '}': depth -= 1
        elif c == ';' and depth == 0:
            out.append(('stmt', t[start:i + 1], start, i + 1)); start = i + 1
        i += 1
    return out


def split_params(s):
    d, cur, out = 0, '', []
    for ch in s:
        if ch in '([': d += 1
        if ch in ')]': d -= 1
        if ch == ',' and d == 0: out.append(cur); cur = ''
        else: cur += ch
    if cur.strip(): out.append(cur)
    return [x.strip() for x in out]


def canon(t):
    """one spelling per type: `unsigned` = `unsigned int`, `signed int` = `int`, `short int` = `short`, `T*` = `T *`"""
    t = re.sub(r'\s*\*', ' *', ' ' + t + ' ')
    t = re.sub(r'\bsigned\s+int\b', 'int', t); t = re.sub(r'\b(short|long)\s+int\b', r'\1', t)
    t = re.sub(r'\bunsigned(?!\s+(?:int|char|short|long)\b)', 'unsigned int', t)
    t = re.sub(r'\bsigned(?!\s+(?:char|short|long)\b)', 'int', t)
    return re.sub(r'\s+', ' ', t).replace('* *', '**').replace('* *', '**').strip()


def ptype(p):
    """parameter declaration -> type without the name"""
    p = re.sub(r'\s+', ' ', p.replace('register ', '')).strip()
    if p in ('...', 'void'): return p
    m = re.match(r'^(.*\(\s*\*)\s*\w*\s*(\).*)$', p)          # function pointer
    if m: return re.sub(r'\s+', ' ', m.group(1) + m.group(2)).replace('( *', '(*')
    m = re.match(r'^(.*?)\s*\b(\w+)\s*((?:\[[^\]]*\])+)$', p)  # array -> pointer (first dimension)
    if m and m.group(2) not in KW:
        dims = re.findall(r'\[[^\]]*\]', m.group(3))
        base = m.group(1)
        return (base + ' *' if len(dims) == 1 else base + ' (*)' + ''.join(dims[1:])).replace('* *', '**')
    toks = re.findall(r'\w+|\*', p)
    if len(toks) >= 2 and re.match(r'\w+$', toks[-1]) and toks[-1] not in KW and not (len(toks) == 2 and toks[0] in ('struct', 'union', 'enum')):
        typ = toks[:-1]
    else: typ = toks
    s = ' '.join(typ).replace('* *', '**')
    return canon(s)


def parse_fn(text):
    """`[extern] RET NAME(PARAMS)` (declaration or definition signature) -> (name, ret, params tuple or None for `()`, static)"""
    s = re.sub(r'\s+', ' ', text).strip().rstrip(';').strip()
    m = re.match(r'^((?:(?:extern|static|inline)\s+)*)(.*?)\b(\w+)\s*\((.*)\)\s*$', s)
    if not m: return None
    ret = m.group(2).strip()
    if not ret or '(' in ret or ',' in ret or '=' in ret or '[' in ret: return None
    if re.search(r'\(\s*\*', s.split(m.group(3))[0]): return None
    ps = m.group(4).strip()
    params = None if ps == '' else tuple(ptype(p) for p in split_params(ps))
    if params is not None and any(p == '' for p in params): return None
    ret = re.sub(r'\b(extern|inline)\b', '', ret).strip()
    return m.group(3), canon(ret), params, 'static' in m.group(1)


def sigstr(name, ret, params):
    return '%s%s%s(%s);' % (ret, '' if ret.endswith('*') else ' ', name, '' if params is None else (', '.join(params) or 'void'))


def type_names(sig_parts):
    ret, params = sig_parts
    words = re.findall(r'[A-Za-z_]\w*', ret + ' ' + ' '.join(params or ()))
    return {w for w in words if w not in KW}


def shared_types():
    names, decl = set(), set()
    seen, todo = [], ['src/symbols.h']            # only headers that src/symbols.h includes (transitively), before funcs.h
    while todo:
        h = todo.pop(0)
        if h in seen or not os.path.exists(h): continue
        seen.append(h)
        todo += ['include/' + x for x in re.findall(r'#include\s+"(\w+\.h)"', open(h).read()) if x != 'funcs.h']
    for p in seen:
        t = strip_comments(open(p).read())
        names |= set(re.findall(r'\}\s*(\w+)\s*;', t)) | set(re.findall(r'\btypedef\s+[^;{}]*?\b(\w+)\s*;', t))
        names |= set(re.findall(r'\btypedef\s+[^;{}()]*\(\s*\*\s*(\w+)\s*\)', t))
        names |= {'struct ' + x for x in re.findall(r'\bstruct\s+(\w+)', t)} | set(re.findall(r'\bstruct\s+(\w+)\s*\{', t))
        for k, s, a, b in toplevel(t):
            if k == 'stmt':
                f = parse_fn(s)
                if f: decl.add(f[0])
    return names, decl


EXCL = {l.split()[0] for l in open('config/funcs_exclude.txt') if l.strip() and not l.startswith('#')} if os.path.exists('config/funcs_exclude.txt') else set()


def survey():
    SH, SHD = shared_types()
    funcs = collections.defaultdict(lambda: {'def': None, 'decls': []})
    objuse = set()                   # identifiers some unit declares as an object (e.g. `extern char FUN_x[];` for its address)
    for p in sorted(glob.glob('src/*.c')):
        raw = open(p).read(); t = strip_comments(raw)
        local = set(re.findall(r'\}\s*(\w+)\s*;', t)) | set(re.findall(r'\btypedef\s+[^;{}]*?\b(\w+)\s*;', t)) | set(re.findall(r'\bstruct\s+(\w+)\s*\{', t))
        for k, s, a, b in toplevel(t):
            if k not in ('stmt', 'def'): continue
            if k == 'stmt' and re.match(r'\s*typedef\b', s): continue
            f = parse_fn(s) if re.search(r'\w\s*\(', s) else None
            if not f:
                if k == 'stmt': objuse.update(re.findall(r'\b([A-Za-z_]\w*)\s*(?=\[|;|,|=|\))', s.split('=')[0] + ';'))
                continue
            name, ret, params, st = f
            ent = dict(file=p, ret=ret, params=params, static=st, start=a, end=b, local=local)
            if k == 'def':
                if funcs[name]['def'] is None: funcs[name]['def'] = ent
            else: funcs[name]['decls'].append(ent)
    res = {}
    for name, d in funcs.items():
        df, ds = d['def'], d['decls']
        if df and df['static']: res[name] = ('static', None); continue
        if name in objuse: res[name] = ('object', None); continue
        if name in EXCL: res[name] = ('excluded', None); continue
        if name in SHD: res[name] = ('shared', None); continue
        cand = (df['ret'], df['params']) if df else None
        forms = {(x['ret'], x['params']) for x in ds}
        if cand is None:   # no C definition yet: stays private (a later match may need other types than its callers')
            res[name] = ('nodef' if len(forms) == 1 else 'conflict-nodef', next(iter(forms)) if len(forms) == 1 else None); continue
        if cand[1] is None: res[name] = ('conflict-def' if df else 'conflict-nodef', cand); continue   # old-style `()`
        if any(f != cand for f in forms):
            if df and all(f == cand or (f[1] is None and f[0] == cand[0]) for f in forms): res[name] = ('upgrade', cand)
            else: res[name] = ('conflict-def' if df else 'conflict-nodef', cand)
            continue
        tn = type_names(cand)
        def ok(w): return w in SH or ('struct ' + w) in SH
        tn = {w for w in tn if w != 'struct'}
        if not all(ok(w) for w in tn): res[name] = ('private', cand); continue
        res[name] = ('safe', cand)
    return funcs, res


def addr_of(name, symaddr):
    m = re.match(r'(?:FUN|fun)_([0-9a-fA-F]{8})$', name)
    if m: return int(m.group(1), 16)
    return symaddr.get(name, 1 << 40)


def symaddrs():
    out = {}
    for l in open('config/symbol_addrs.txt'):
        m = re.match(r'\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+)', l)
        if m: out[m.group(1)] = int(m.group(2), 16)
    return out


HDR = '''/* One prototype per function (docs/PASS-PLAN.md T5), generated by scripts/funcs.py from the matched definitions (or,
   Only functions with a matched C definition: the rest stay declared in their callers. Units do not redeclare these. Sorted by address. */
#ifndef FUNCS_H
#define FUNCS_H
'''


def apply(lo, hi, only, also):
    funcs, res = survey()
    SH = shared_types()[0]
    sa = symaddrs()
    cur = {}
    if os.path.exists('include/funcs.h'):
        for l in open('include/funcs.h'):
            l = re.sub(r'/\*.*?\*/', '', l).strip()
            f = parse_fn(l) if l.endswith(';') else None
            if f: cur[f[0]] = l.strip()
    pick = []
    for name, (cls, cand) in res.items():
        if name in cur: continue
        a = addr_of(name, sa)
        if only is not None and name not in only: continue
        if name in also and cand and cls in ('upgrade', 'conflict-def'):
            if not all(w in SH or ('struct ' + w) in SH for w in type_names(cand) if w != 'struct'): continue   # unit-private type
            pick.append(name); continue
        if cls == 'safe' and lo <= a < hi:
            pick.append(name)
    for n in pick: cur[n] = sigstr(n, *res[n][1])
    with open('include/funcs.h', 'w') as f:
        f.write(HDR)
        for n in sorted(cur, key=lambda n: (addr_of(n, sa), n)):
            a = addr_of(n, sa)
            f.write('%-90s /* 0x%X */\n' % (cur[n], a) if a < (1 << 40) else cur[n] + '\n')
        f.write('#endif\n')
    # remove private declarations of the picked names, last first per file
    byfile = collections.defaultdict(list)
    for n in pick:
        for d in funcs[n]['decls']: byfile[d['file']].append((d['start'], d['end']))
    for p, spans in byfile.items():
        t = open(p).read()
        for a, b in sorted(spans, reverse=True):
            # extend to the whole line(s) when the statement is alone on them (keep a trailing comment with it)
            ls = t.rfind('\n', 0, a) + 1
            le = t.find('\n', b); le = len(t) if le < 0 else le
            tail = t[b:le]
            if t[ls:a].strip() == '' and (tail.strip() == '' or re.fullmatch(r'\s*/\*.*\*/\s*', tail)):
                t = t[:ls] + t[le + 1:]
            else:
                t = t[:a] + t[b:]
        open(p, 'w').write(t)
    print('added %d prototypes to include/funcs.h (%d total); private declarations removed in %d files' % (len(pick), len(cur), len(byfile)))


if __name__ == '__main__':
    a = sys.argv[1:]
    if not a or a[0] not in ('survey', 'apply'): print(__doc__); sys.exit(2)
    if a[0] == 'survey':
        funcs, res = survey()
        c = collections.Counter(v[0] for v in res.values())
        nd = collections.Counter(v[0] for n, v in res.items() if funcs[n]['decls'])
        print('functions seen: %d; by class (all / with private declarations): %s' % (len(res), ', '.join('%s %d/%d' % (k, c[k], nd[k]) for k in sorted(c))))
        if '--list' in a:
            kind = a[a.index('--list') + 1]
            for n in sorted(res):
                if res[n][0] == kind and funcs[n]['decls']:
                    df = funcs[n]['def']
                    forms = collections.Counter((x['ret'], x['params']) for x in funcs[n]['decls'])
                    print(n, '| def:', sigstr(n, df['ret'], df['params']) if df else '-', '| decls:', '; '.join('%s x%d' % (sigstr(n, *f), k) for f, k in forms.items()))
    else:
        rest = [x for x in a[1:]]
        def opt(k):
            if k in rest:
                i = rest.index(k); v = set(rest[i + 1].split(',')); del rest[i:i + 2]; return v
            return None
        only, also = opt('--only'), opt('--also') or set()
        lo, hi = (int(rest[0], 0), int(rest[1], 0)) if len(rest) >= 2 else (0, 1 << 41)
        apply(lo, hi, only, also)
