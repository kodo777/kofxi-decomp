"""Struct/array ranges of the globals declared in include/*.h: scripts/struct_ranges.py [--check | --tables-only]
Writes build/struct_ranges.tsv (one row per global of struct or sized-array type: start, end, name, C type, element count, element size, header)
and build/struct_members.tsv (type, member, offset, size, element size of an array member or 0, member typedef or -, C base type), so fn.py can refuse a
calib/symbols.tsv entry inside a range and name the member to use instead (fn.py aliascheck).
Sizes and offsets come from the real compiler: a probe that includes every header is compiled through scripts/gap.sh (same pipeline as the
build) and its .data array of sizeof/offsetof values is read back. Addresses are the globals' rows in calib/symbols.tsv.
It also writes each range's size into calib/symbols.tsv's 4th column, so splat writes references into it as `name + off` (no D_ labels inside).
The two tables are generated, not committed (scripts/structguard.py regenerates them with --tables-only when include/*.h or calib/symbols.tsv is newer).
--check: exit 1 if the size column in calib/symbols.tsv is out of date (structguard.py --fresh). Batch pre-flight runs this script before its bookkeeping commit."""
import os, re, struct, subprocess, sys, tempfile
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT)
CHECK = '--check' in sys.argv[1:]; TABLES = '--tables-only' in sys.argv[1:]
SKIP_HEADERS = {'divcheck.h'}   # pragma only

def strip_comments(t): return re.sub(r'//[^\n]*', '', re.sub(r'/\*.*?\*/', lambda m: ' ' * len(m.group(0)), t, flags=re.S))
def split_top(s, sep):   # split s at sep outside (), [], {}
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '([{': depth += 1
        elif ch in ')]}': depth -= 1
        if ch == sep and depth == 0: out.append(cur); cur = ''
        else: cur += ch
    if cur.strip(): out.append(cur)
    return out

typedefs, globals_ = {}, []   # typedefs: name -> [(member, base type name, is_array)]; globals_: (name, type, count or None, header)
for h in sorted(os.listdir('include')):
    if not h.endswith('.h') or h in SKIP_HEADERS: continue
    t = strip_comments(open('include/' + h).read())
    t = re.sub(r'(?m)^\s*#.*$', '', t)
    for m in re.finditer(r'typedef\s+struct\s*\w*\s*\{', t):
        i = m.end() - 1; depth = 0
        for k in range(i, len(t)):
            depth += (t[k] == '{') - (t[k] == '}')
            if depth == 0: break
        body = t[i + 1:k]; tname = re.match(r'\s*(\w+)\s*;', t[k + 1:])
        if not tname: continue
        members = []
        for decl in split_top(body, ';'):
            decl = ' '.join(decl.split())
            if not decl or ':' in decl.replace('::', ''): continue           # bitfield: no offsetof
            if decl.startswith('struct {') or decl.startswith('union {'):        # anonymous nested struct: a leaf member
                n = re.search(r'\}\s*(\w+)\s*(\[[^\]]*\])*\s*$', decl)
                if n: members.append((n.group(1), '-', bool(n.group(2)), '-'))
                continue
            parts = split_top(decl, ',')
            base = re.match(r'((?:(?:const|volatile|unsigned|signed|struct|union|enum)\s+)*\w+)', parts[0]).group(1)
            btype = base.split()[-1]
            first = parts[0][len(base):]
            for d in [first] + parts[1:]:
                fp = re.search(r'\(\s*\*\s*(\w+)', d)
                n = fp.group(1) if fp else (re.findall(r'(\w+)\s*(?:\[[^\]]*\]\s*)*$', d.strip()) or [None])[0]
                if not n: continue
                ptr = bool(fp) or '*' in d
                members.append((n, btype if not ptr else '-', '[' in d.split(n, 1)[1] if not fp else False, base if not ptr else (base + ' *')))
        typedefs[tname.group(1)] = members
    for m in re.finditer(r'(?m)^\s*extern\s+((?:(?:const|volatile|unsigned|signed|struct)\s+)*\w+)\s+(\w+)\s*(?:\[\s*(\d+|0x[0-9A-Fa-f]+)\s*\])?\s*;', t):
        ty, name, cnt = m.group(1), m.group(2), m.group(3)
        if ty.split()[-1] in typedefs or cnt: globals_.append((name, ty, int(cnt, 0) if cnt else None, h))

# the probe: one unsigned int per value, in a fixed order
vals, exprs = [], []
for g, ty, cnt, h in globals_: exprs.append('sizeof(%s)' % g); vals.append(('gsize', g))
for tn, mem in typedefs.items():
    exprs.append('sizeof(%s)' % tn); vals.append(('tsize', tn))
    for n, bt, arr, ct in mem:
        exprs.append('(unsigned int)&((%s *)0)->%s' % (tn, n)); vals.append(('off', tn, n))
        exprs.append('sizeof(((%s *)0)->%s)' % (tn, n)); vals.append(('msize', tn, n))
        exprs.append('sizeof(((%s *)0)->%s[0])' % (tn, n) if arr else '0'); vals.append(('esize', tn, n))
hdrs = ''.join('#include "%s"\n' % h for h in sorted(os.listdir('include')) if h.endswith('.h') and h not in SKIP_HEADERS)
src = '#include "symbols.h"\n' + hdrs + 'unsigned int struct_ranges_probe[] = {\n' + ',\n'.join(exprs) + '\n};\n'
with tempfile.TemporaryDirectory(dir='build') as td:
    c, o = os.path.join(td, 'probe.c'), os.path.join(td, 'probe.o'); open(c, 'w').write(src)
    r = subprocess.run(['scripts/gap.sh', 'mwcps2-3.0.1b198-051011', c, o, '-O4,p', '-i', ROOT + '/src', '-i', ROOT + '/include'], capture_output=True, text=True)
    if r.returncode or not os.path.exists(o): sys.exit('probe compile failed:\n' + (r.stdout + r.stderr)[-2000:])
    e = open(o, 'rb').read()
shoff, = struct.unpack_from('<I', e, 0x20); shentsize, shnum, shstrndx = struct.unpack_from('<HHH', e, 0x2E)
secs = [struct.unpack_from('<IIIIIIIIII', e, shoff + i * shentsize) for i in range(shnum)]
strtab = secs[shstrndx]
def secname(s): n = e[strtab[4] + s[0]:]; return n[:n.index(b'\0')].decode()
data = next(s for s in secs if secname(s) == '.data')
words = struct.unpack_from('<%dI' % len(exprs), e, data[4])
V = dict(zip(vals, words))

sym = {}
for l in open('calib/symbols.tsv'):
    p = l.rstrip('\n').split('\t')
    if len(p) > 1 and p[0].startswith('0x'): sym[p[1]] = int(p[0], 16)
ranges = []
for g, ty, cnt, h in globals_:
    if g not in sym: print('note: %s (%s) has no calib/symbols.tsv address, not a range' % (g, h), file=sys.stderr); continue
    size = V[('gsize', g)]; esize = V[('tsize', ty.split()[-1])] if ty.split()[-1] in typedefs else (size // cnt if cnt else size)
    ranges.append((sym[g], sym[g] + size, g, ty, cnt or 1, esize, h))
ranges.sort()
rt = '# start\tend\tname\ttype\tcount\telemsize\theader   (generated by scripts/struct_ranges.py; do not edit)\n' + ''.join(
    '0x%X\t0x%X\t%s\t%s\t%d\t0x%X\tinclude/%s\n' % r for r in ranges)
mt = '# type\tmember\toffset\tsize\telemsize\tmembertype\tctype   (generated by scripts/struct_ranges.py; do not edit)\n' + ''.join(
    '%s\t%s\t0x%X\t0x%X\t0x%X\t%s\t%s\n' % (tn, n, V[('off', tn, n)], V[('msize', tn, n)], V[('esize', tn, n)], bt if bt in typedefs else '-', ct)
    for tn, mem in typedefs.items() for n, bt, arr, ct in mem)
# calib/symbols.tsv: size column for every range base
rng = {r[2]: r[1] - r[0] for r in ranges}; lines = open('calib/symbols.tsv').read().split('\n'); newl = []
for l in lines:
    p = l.split('\t')
    if len(p) > 1 and p[0].startswith('0x') and p[1] in rng:
        while len(p) < 4: p.append('-' if len(p) == 2 else '')
        p[3] = '0x%X' % rng[p[1]]
    newl.append('\t'.join(p))
st = '\n'.join(newl)
for f, t in (('build/struct_ranges.tsv', rt), ('build/struct_members.tsv', mt)):
    if CHECK or not os.path.exists(f) or open(f).read() != t: open(f, 'w').write(t)
if TABLES: sys.exit(0)
out = {'calib/symbols.tsv': st}
stale = [f for f, t in out.items() if open(f).read() != t]
if CHECK:
    if stale: print('struct sizes in calib/symbols.tsv out of date (run python3 -I scripts/struct_ranges.py)'); sys.exit(1)
    sys.exit(0)
for f in stale: open(f, 'w').write(out[f])
print('%d ranges, %d struct types; %s' % (len(ranges), len(typedefs), 'updated struct sizes in calib/symbols.tsv' if stale else 'struct sizes up to date'))
