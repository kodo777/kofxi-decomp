#!/usr/bin/env python3
"""Probe build helpers (docs/PORT.md 'Native checks'; port/tools/probe.c; scripts/nativediff.py).

  probegen.py rename NAMES FILE.i     rename the top-level definitions of the listed functions in a preprocessed unit to
                                      __real_NAME (in place; a unit defining none is left alone)
  probegen.py gen NAMES GOBJDIR OUT.c the trampolines (one per name, asm, named NAME) and port_probe_names[], from the renamed
                                      definitions found in GOBJDIR's preprocessed units; also OUT.json: per name its MIPS
                                      address, unit, return kind and parameter types (what nativediff.py needs)

NAMES: comma-separated function names (matched functions: src/ units, not static). A name not defined at top level of any unit,
a static one, or one returning a struct by value is an error (exit 2)."""
import glob, json, os, re, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def top_level_defs(s, name):
    """(start, end) of NAME in each top-level definition header `... NAME(params) {` of preprocessed text s"""
    out, depth, i = [], 0, 0
    pat = re.compile(r'\b%s\s*\(' % re.escape(name))
    # brace depth at each position: computed once
    marks = []
    for m in pat.finditer(s): marks.append(m)
    if not marks: return out
    pos = 0; depth = 0; mi = 0
    for k, ch in enumerate(s):
        while mi < len(marks) and marks[mi].start() == k:
            m = marks[mi]; mi += 1
            if depth: continue
            j, d = m.end(), 1                       # the parameter list's closing parenthesis
            while j < len(s) and d:
                d += {'(': 1, ')': -1}.get(s[j], 0); j += 1
            rest = s[j:j + 400].lstrip()
            if rest.startswith('{'): out.append((m.start(), m.start() + len(name), j))
        if ch == '{': depth += 1
        elif ch == '}': depth -= 1
    return out


def rename(names, path):
    s = open(path).read(); n = 0
    for nm in names:
        for a, b, j in reversed(top_level_defs(s, nm)):
            # a definition that calls NAME or takes its address, which after the rename is declared nowhere before it (the trampoline is asm):
            # keep a prototype under the original name in front of the definition
            hs = max(s.rfind(';', 0, a), s.rfind('}', 0, a)) + 1
            while True:
                m = re.match(r'\s*(#[^\n]*\n)', s[hs:])
                if not m: break
                hs += m.end()
            k, d = s.index('{', j), 0
            for e in range(k, len(s)):
                d += {'{': 1, '}': -1}.get(s[e], 0)
                if d == 0: break
            recursive = re.search(r'\b%s\b' % re.escape(nm), s[k:e + 1]) is not None   # a call or its own address
            proto = (s[hs:a].lstrip() + nm + s[b:j] + ';\n') if recursive else ''
            s = s[:hs] + ('\n' if proto else '') + proto + s[hs:a] + '__real_' + nm + s[b:]; n += 1
    if n: open(path, 'w').write(s)
    return 0


def typedefs(s):
    t = {}
    for m in re.finditer(r'\btypedef\s+([^;{}]*?)\b(\w+)\s*;', s): t[m.group(2)] = m.group(1).strip()
    for m in re.finditer(r'\btypedef\s+(struct|union)\b[^;]*?\{', s):          # typedef struct {...} NAME;
        j, d = m.end(), 1
        while j < len(s) and d: d += {'{': 1, '}': -1}.get(s[j], 0); j += 1
        m2 = re.match(r'\s*(\**)\s*(\w+)', s[j:])
        if m2: t[m2.group(2)] = m.group(1) + ' {}' + (' ' + m2.group(1) if m2.group(1) else '')
    return t


def kind(ctype, td, depth=0):
    """i32 u32 i16 u16 i8 u8 i64 u64 f32 f64 ptr void struct"""
    c = re.sub(r'\b(const|volatile|register|extern|inline|__inline__|__inline|signed(?=\s+\w))\b', ' ', ctype)
    c = re.sub(r'__attribute__\s*\(\(.*?\)\)', ' ', c)
    if '*' in c or '[' in c: return 'ptr'
    w = c.split()
    if not w: return 'i32'
    if w[0] in ('struct', 'union'): return 'struct'
    u = 'unsigned' in w; w = [x for x in w if x not in ('unsigned', 'signed')]
    if not w or w == ['int']: return 'u32' if u else 'i32'
    if 'void' in w: return 'void'
    if 'float' in w: return 'f32'
    if 'double' in w: return 'f64'
    if w.count('long') == 2: return 'u64' if u else 'i64'
    if 'long' in w: return 'u32' if u else 'i32'           # LONGFIX made every 64-bit long `long long` before this
    if 'short' in w: return 'u16' if u else 'i16'
    if 'char' in w: return 'u8' if u else 'i8'
    if 'enum' in w: return 'i32'
    if len(w) == 1 and w[0] in td and depth < 8:
        k = kind(td[w[0]], td, depth + 1)
        if k == 'struct' and td[w[0]].rstrip().endswith('*'): return 'ptr'
        return k
    if w[0] in ('int',): return 'i32'
    return 'i32' if not u else 'u32'


def split_params(p):
    out, d, cur = [], 0, ''
    for ch in p:
        if ch == ',' and d == 0: out.append(cur); cur = ''; continue
        d += {'(': 1, ')': -1}.get(ch, 0); cur += ch
    if cur.strip(): out.append(cur)
    return [x.strip() for x in out]


def param_type(p):
    """the type of one parameter declaration (its name dropped); a function pointer is a pointer"""
    if '(' in p: return 'void *'
    p = re.sub(r'\[[^\]]*\]', '*', p)
    m = re.match(r'(.*?)(\w+)\s*$', p)
    if m and m.group(1).strip() and not m.group(1).strip().endswith(('unsigned', 'signed')) and m.group(2) not in (
            'int', 'char', 'short', 'long', 'float', 'double', 'unsigned', 'signed', 'void'):
        return m.group(1)
    return p


def symaddr():
    a = {}
    for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
        m = re.match(r'(\w+)\s*=\s*0x([0-9A-Fa-f]+)', l)
        if m: a[m.group(1)] = int(m.group(2), 16)
    return a


def gen(names, gobj, out):
    files = glob.glob(os.path.join(gobj, '**', '*.o.i'), recursive=True)
    sa = symaddr(); info = {}; errs = []
    for nm in names:
        hit = None
        for f in files:
            s = open(f, errors='replace').read()
            if '__real_' + nm not in s: continue
            d = top_level_defs(s, '__real_' + nm)
            if d: hit = (f, s, d[0]); break
        if not hit: errs.append('%s: no renamed top-level definition in %s (not a game function, or static, or not built)' % (nm, gobj)); continue
        f, s, (a, b, e) = hit
        k = a
        while k > 0 and s[k - 1] not in ';}': k -= 1
        head = s[k:a]
        head = re.sub(r'^\s*#.*$', '', head, flags=re.M).strip()
        if re.search(r'\bstatic\b', head): errs.append('%s: static' % nm); continue
        td = typedefs(s)
        rk = kind(head, td)
        if rk == 'struct': errs.append('%s: returns a struct by value' % nm); continue
        plist = s[b:e].strip()[1:-1].strip()
        params = [] if plist in ('', 'void') else split_params(plist)
        pk = ['...' if p == '...' else kind(param_type(p), td) for p in params]
        if 'struct' in pk: errs.append('%s: a struct parameter by value' % nm); continue
        mips = sa.get(nm)
        if mips is None:
            m = re.match(r'(?:FUN|func)_([0-9A-Fa-f]{8})$', nm)
            mips = int(m.group(1), 16) if m else None
        if mips is None: errs.append('%s: no MIPS address (config/symbol_addrs.txt)' % nm); continue
        unit = re.sub(r'\.o\.i$', '', os.path.basename(f))
        info[nm] = {'mips': mips, 'unit': unit, 'ret': rk, 'params': pk, 'decl': re.sub(r'\s+', ' ', head + ' ' + nm + s[b:e]).strip()}
    if errs:
        for x in errs: print('probegen: ' + x, file=sys.stderr)
        return 2
    with open(out, 'w') as o:
        o.write('/* generated by scripts/probegen.py: probe trampolines (port/tools/probe.c) */\n')
        o.write('const char *const port_probe_names[] = {%s};\n' % ', '.join('"%s"' % n for n in names))
        o.write('const unsigned int port_probe_count = %d;\n' % len(names))
        for i, nm in enumerate(names):
            fk = info[nm]['ret'] in ('f32', 'f64')
            # the argument words the function takes (a 64-bit one takes two; variadic: all 32) are copied into a zeroed 32-word
            # buffer at -160(%ebp), the return address below it at -164 (probe.c reads args[-1] as the caller); probe.c and the real
            # call read the buffer, never the caller's stack past the arguments (a thread's first function sits at its stack's top)
            pk = info[nm]['params']
            nw = 32 if '...' in pk else min(32, sum(2 if k in ('i64', 'u64', 'f64') else 1 for k in pk))
            body = ['pushl %ebp', 'movl %esp, %ebp', 'pushl %ebx', 'subl $164, %esp',
                    'movl $32, %ecx', '1: movl $0, -164(%ebp,%ecx,4)', 'loop 1b', 'movl 4(%ebp), %eax', 'movl %eax, -164(%ebp)']
            for w in range(nw): body += ['movl %d(%%ebp), %%eax' % (8 + 4 * w), 'movl %%eax, %d(%%ebp)' % (-160 + 4 * w)]
            body += ['andl $-16, %esp',
                     'subl $8, %esp', 'leal -160(%ebp), %eax', 'pushl %eax', 'pushl $' + str(i), 'call port_probe_enter', 'addl $16, %esp',
                     'movl %eax, %ebx', 'movl $32, %ecx', '2: pushl -164(%ebp,%ecx,4)', 'loop 2b', 'call __real_' + nm, 'addl $128, %esp',
                     'movl %eax, -24(%ebp)', 'movl %edx, -20(%ebp)']
            body += ['fstpl -16(%ebp)', 'leal -16(%ebp), %ecx'] if fk else ['xorl %ecx, %ecx']
            body += ['pushl %ecx', 'pushl %edx', 'pushl %eax', 'pushl %ebx', 'call port_probe_exit', 'addl $16, %esp']
            body += ['fldl -16(%ebp)'] if fk else []
            body += ['movl -24(%ebp), %eax', 'movl -20(%ebp), %edx', 'movl -4(%ebp), %ebx', 'leave', 'ret']
            o.write('__asm__(".text\\n.globl ' + nm + '\\n.type ' + nm + ', @function\\n' + nm + ':\\n"\n')
            o.write(''.join('  "  ' + x + '\\n"\n' for x in body) + ');\n')
    json.dump(info, open(re.sub(r'\.c$', '', out) + '.json', 'w'), indent=1)
    print('probegen: %d trampolines in %s' % (len(names), out))
    return 0


def main(a):
    if len(a) == 3 and a[0] == 'rename': return rename([n for n in a[1].split(',') if n], a[2])
    if len(a) == 4 and a[0] == 'gen': return gen([n for n in a[1].split(',') if n], a[2], a[3])
    print(__doc__, file=sys.stderr); return 2


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
