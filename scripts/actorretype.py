"""Retype the Actor parameter of matched functions that still use raw offsets, one function at a time (scratch worktree).

  python3 -I scripts/actorretype.py BASEDIR [FUNC ...]   (default: the census functions with C that do not use Actor yet)

For each function (from docs/actor/actor_census_functions.tsv: which parameter holds the Actor, or holds the task whose work is the Actor):
  - the parameter (or, for a task parameter, a local initialised from `(T)arg[4]` / `arg->work`) becomes `Actor *`;
  - raw accesses `*(T *)(v + OFF)`, `*(T *)((char *)v + OFF)`, `*(T *)v`, `v[OFF]` (byte pointer) become `v->member` when include/actor.h
    has a member of exactly type T at OFF;
  - every other use of v is cast back to its old type (`((OLD)v)`), so the meaning of the rest of the code is unchanged;
  - if the function is in include/funcs.h its prototype is updated there, and each call in the other units gets `(Actor *)` around that
    argument.
The defining unit and every unit that mentions the function are recompiled and compared with BASEDIR (a copy of build/src/ from a
verified build); kept only if all objects are identical, otherwise every file is restored. One line per function; `make verify` after."""
import csv, glob, os, re, subprocess, sys
sys.path.append(os.path.dirname(os.path.abspath(__file__)))
import funcs as FN

BASE = sys.argv[1]; R = os.getcwd()
SAMEW = '--strict' not in sys.argv   # same width, other sign: switch too (the object comparison decides)
sys.argv = [a for a in sys.argv if a != '--strict']
SZ = {'char': 1, 'unsigned char': 1, 'signed char': 1, 'short': 2, 'unsigned short': 2, 'int': 4, 'unsigned int': 4, 'float': 4}
t = FN.strip_comments(open('include/actor.h').read())
body = t[t.index('{', t.index('typedef struct Actor')) + 1:t.index('} Actor;')]
MEM, off = {}, 0
for d in body.split(';'):
    m = re.match(r'\s*([\w ]+?)\s*(\*+|\s)\s*(\w+)\s*(?:\[\s*(.*?)\s*\])?\s*$', d)   # pointer members (`short *p`) are 4 bytes
    if not m: continue
    ty, name, n = m.group(1).strip() + (' ' + m.group(2) if '*' in m.group(2) else ''), m.group(3), m.group(4)
    if not name.startswith(('pad', 'unk')): MEM[off] = (ty, name)
    off += (4 if '*' in ty else SZ[ty]) * (eval(n, {}) if n else 1)
def canon(ty):
    ty = re.sub(r'\s+', ' ', ty.strip())
    return {'unsigned': 'unsigned int', 'signed': 'int', 'signed int': 'int', 'char': 'signed char'}.get(ty, ty)
def mcanon(ty): return canon(ty)

CENSUS = {r['function']: r for r in csv.DictReader(open('docs/actor/actor_census_functions.tsv'), delimiter='\t')}
def defs_by_name():
    out = {}
    for p in sorted(glob.glob('src/*.c')):
        txt = open(p).read(); st = FN.strip_comments(txt); items = FN.toplevel(st)
        dl = [(s, a, b) for k, s, a, b in items if k == 'def']
        for i, (s, a, b) in enumerate(dl):
            f = FN.parse_fn(s)
            if f: out[f[0]] = (p, a, b, dl[i + 1][1] if i + 1 < len(dl) else len(st))
    return out
def body_end(txt, b):
    d = 0
    for i in range(b, len(txt)):
        if txt[i] == '{': d += 1
        elif txt[i] == '}':
            d -= 1
            if d == 0: return i + 1
    return len(txt)

TYRE = r'(?:unsigned |signed )?(?:char|short|int|float)'
def convert(fbody, v, oldty):
    """returns (new body, switched, left): raw accesses on v -> members, other uses of v cast back to oldty"""
    marks = []; left = []
    def keep(m, o, ty):
        o = int(o, 0)
        if o in MEM and (mcanon(MEM[o][0]) == canon(ty) or (SAMEW and SZ.get(mcanon(MEM[o][0]), 0) == SZ.get(canon(ty), -1)
                                                          and ('float' in MEM[o][0]) == ('float' in ty))):
            marks.append('%s->%s' % (v, MEM[o][1])); return '\0%d\0' % (len(marks) - 1)
        left.append('0x%X %s' % (o, canon(ty))); return m.group(0)
    V = re.escape(v)
    fbody = re.sub(r'\*\s*\(\s*(%s)\s*\*\s*\)\s*\(\s*(?:\(\s*(?:unsigned )?char\s*\*\s*\)\s*)?%s\s*\+\s*(0x[0-9a-fA-F]+|\d+)\s*\)' % (TYRE, V),
                   lambda m: keep(m, m.group(2), m.group(1)), fbody)
    fbody = re.sub(r'\*\s*\(\s*(%s)\s*\*\s*\)\s*%s\b(?!\s*[\[+(])' % (TYRE, V), lambda m: keep(m, '0', m.group(1)), fbody)
    if re.match(r'(unsigned |signed )?char\s*\*$', oldty):
        bt = 'unsigned char' if oldty.startswith('unsigned') else 'signed char'
        fbody = re.sub(r'\b%s\s*\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]' % V, lambda m: keep(m, m.group(1), bt), fbody)
    em = re.match(r'((?:unsigned |signed )?(?:short|int|float))\s*\*$', oldty)
    if em:   # an int */short * parameter indexed as v[K] (and *v): element K at K * sizeof
        et = em.group(1); es = SZ[canon(et)]
        fbody = re.sub(r'(?<![\w>.])%s\s*\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]' % V, lambda m: keep(m, str(int(m.group(1), 0) * es), et), fbody)
        fbody = re.sub(r'(?<![\w)])\*\s*%s\b(?!\s*[\[+(])' % V, lambda m: keep(m, '0', et), fbody)
    n = len(marks)
    fbody = re.sub(r'(?<![\w>.])%s\b' % V, '((%s)%s)' % (oldty, v), fbody)
    fbody = re.sub(r'\0(\d+)\0', lambda m: marks[int(m.group(1))], fbody)
    return fbody, n, left
def dis(p):
    r = subprocess.run(['mips64-linux-gnu-objdump', '-dr', '-s', '-m', 'mips:5900', p], capture_output=True, text=True).stdout
    return re.sub(r'^.*file format.*$', '', r, flags=re.M)
def build_same(units):
    os.makedirs('build/actorretype', exist_ok=True)
    for p in units:
        u = os.path.basename(p); o = 'build/actorretype/%s.o' % u
        if os.path.exists(o): os.remove(o)
        r = subprocess.run([R + '/scripts/gap.sh', 'mwcps2-3.0.1b198-051011', p, o, '-O4,p', '-i', R + '/src', '-i', R + '/include'], capture_output=True, text=True)
        if r.returncode or not os.path.exists(o):
            e = next((l.strip('# ') for l in (r.stdout + r.stderr).splitlines() if re.match(r'#\s+\d+:', l)), '?'); return '%s: compile error at `%s`' % (u, e[:70])
        b = os.path.join(BASE, u + '.o')
        if not os.path.exists(b) or dis(o) != dis(b): return '%s: code changes' % u
    return None
def wrap_arg(txt, fname, k):
    out, i, n = [], 0, 0
    for m in re.finditer(r'\b%s\s*\(' % re.escape(fname), txt):
        if m.start() < i: continue
        j = m.end(); d = 1; args = []; cur = j
        while j < len(txt) and d:
            c = txt[j]
            if c in '([': d += 1
            elif c in ')]': d -= 1
            if (c == ',' and d == 1) or d == 0: args.append((cur, j)); cur = j + 1
            j += 1
        if k < len(args):
            a, b = args[k]; s = txt[a:b]
            if not s.strip().startswith('(Actor *)'):
                out.append(txt[i:a]); lead = len(s) - len(s.lstrip()); out.append(s[:lead] + '(Actor *)(' + s.strip() + ')' + s[len(s.rstrip()):]); i = b; n += 1
    out.append(txt[i:]); return ''.join(out), n

names = sys.argv[2:]
D = defs_by_name()
if not names:
    names = [f for f, r in CENSUS.items() if f in D and 'Actor' not in open(D[f][0]).read()]
done = 0
for fname in names:
    if fname not in D or fname not in CENSUS: print('%s: no definition or not in the census' % fname); continue
    p, a, b, nxt = D[fname]
    txt0 = open(p).read()
    sig = txt0[a:b]; fb_end = body_end(txt0, b); fbody = txt0[b:fb_end]
    params = [x.strip() for x in FN.split_params(re.search(r'\((.*)\)\s*$', re.sub(r'\s+', ' ', sig.strip())).group(1))]
    ap = [int(x) for x in CENSUS[fname]['actor_params'].split(',') if x]
    tp = [int(x) for x in CENSUS[fname]['task_params'].split(',') if x]
    snap = {p: txt0, 'include/funcs.h': open('include/funcs.h').read()}
    newsig, newbody, switched, left, via = sig, fbody, 0, [], ''
    if ap:
        k = ap[0]
        if k >= len(params): print('%s: parameter %d not in the definition' % (fname, k)); continue
        m = re.match(r'^(.*?)\b(\w+)$', params[k])
        if not m: print('%s: cannot parse parameter %r' % (fname, params[k])); continue
        oldty, v = m.group(1).strip(), m.group(2)
        if 'Actor' in oldty: continue
        newbody, switched, left = convert(fbody, v, oldty)
        # the parameter declaration itself
        newsig = re.sub(r'(\(|,)\s*%s\s*%s\s*(?=[,)])' % (re.escape(oldty).replace('\\ ', '\\s*'), re.escape(v)), lambda mm: mm.group(1) + ('' if mm.group(1) == '(' else ' ') + 'Actor *' + v, sig, count=1)
        if newsig == sig: print('%s: parameter declaration not found' % fname); continue
        via = 'parameter %s (%s)' % (v, oldty)
    elif tp:
        k = tp[0]; m = re.match(r'^(.*?)\b(\w+)$', params[k]) if k < len(params) else None
        if not m: print('%s: task parameter not found' % fname); continue
        tv = m.group(2)
        lm = re.search(r'\b((?:unsigned |signed )?(?:char|int|short|void)\s*\*)\s*(\w+)\s*=\s*(\([^;]*\)\s*)?(?:\(\s*\(\s*int\s*\*\s*\)\s*%s\s*\)|%s)\s*\[\s*4\s*\]\s*;' % (re.escape(tv), re.escape(tv)), fbody)
        if not lm: lm = re.search(r'\b((?:unsigned |signed )?(?:char|int|short|void)\s*\*)\s*(\w+)\s*=\s*(\([^;]*\)\s*)?%s\s*->\s*work\s*;' % re.escape(tv), fbody)
        if not lm: print('%s: no local loaded from the task work pointer; left' % fname); continue
        oldty, v = re.sub(r'\s+', ' ', lm.group(1)).strip(), lm.group(2)
        decl = lm.group(0)
        rest = fbody[:lm.start()] + '\0DECL\0' + fbody[lm.end():]
        rest, switched, left = convert(rest, v, oldty)
        init = decl[decl.index('=') + 1:].rstrip(';').strip()
        if lm.group(3): init = init[len(lm.group(3)):].strip()
        newbody = rest.replace('\0DECL\0', 'Actor *%s = (Actor *)%s;' % (v, init))
        via = 'local %s (%s) from the task' % (v, oldty)
    else: continue
    if not switched: print('%s: nothing to switch (%s)%s' % (fname, via, '; left: ' + '; '.join(sorted(set(left)))[:120] if left else '')); continue
    txt1 = txt0[:a] + newsig + newbody + txt0[fb_end:]
    open(p, 'w').write(txt1)
    touched = [p]; calls = 0
    fh = snap['include/funcs.h']
    if ap and re.search(r'^[^\n]*\b%s\(' % re.escape(fname), fh, re.M):
        f = FN.parse_fn(re.sub(r'\s+', ' ', FN.strip_comments(newsig).strip()) + ';')
        line = FN.sigstr(fname, f[1], f[2])
        fh2 = re.sub(r'^[^\n/]*\b%s\([^\n]*?;' % re.escape(fname), line, fh, count=1, flags=re.M)
        open('include/funcs.h', 'w').write(fh2)
        for q in sorted(glob.glob('src/*.c')):
            if q == p: continue
            s = open(q).read()
            if not re.search(r'\b%s\s*\(' % re.escape(fname), s): continue
            s2, n = wrap_arg(s, fname, ap[0])
            snap.setdefault(q, s)
            if n: open(q, 'w').write(s2); calls += n
            touched.append(q)
    why = build_same(touched)
    if why:
        for q, s in snap.items(): open(q, 'w').write(s)
        print('%s: RESTORED (%s; %s)' % (fname, why, via)); continue
    done += 1
    print('%s: %s -> Actor *, %d accesses switched%s%s' % (fname, via, switched, (', %d calls cast' % calls) if calls else '', ('; left: ' + '; '.join(sorted(set(left))))[:140] if left else ''))
print('%d functions retyped' % done)
