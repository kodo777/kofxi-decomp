"""Alias guard: scripts/structguard.py [--fresh] [--quiet]
A symbol inside a struct/array global (config/struct_ranges.tsv, generated from include/*.h by scripts/struct_ranges.py) makes splat and objdiff
name references into that global by the alias instead of `global + off`, so code that uses member access no longer diffs clean (and splat emits
D_ labels around it). This lists every
  - calib/symbols.tsv row inside a range (other than the range's own base symbol), and
  - D_xxxxxx label inside a range that src/, nonmatching/, src/symbols.h or include/ use,
with the member access to use instead. Exit 1 if there is any (fn.py start/check/done refuse; batch.sh pre-flight stops loudly), else 0.
--fresh  also fail if config/struct_ranges.tsv / struct_members.tsv / the size column in calib/symbols.tsv are out of date (struct_ranges.py --check)
--quiet  no output when clean"""
import glob, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT)

def load():
    R = []
    for l in open('config/struct_ranges.tsv'):
        if l.startswith('#') or not l.strip(): continue
        s, e, n, t, c, es, h = l.rstrip('\n').split('\t'); R.append((int(s, 16), int(e, 16), n, t, int(c), int(es, 16), h))
    M = {}
    for l in open('config/struct_members.tsv'):
        if l.startswith('#') or not l.strip(): continue
        t, n, off, sz, es, mt, ct = l.rstrip('\n').split('\t'); M.setdefault(t, []).append((int(off, 16), int(sz, 16), n, int(es, 16), mt, ct))
    return R, M

def member_path(M, t, rem):   # ".member[0].m01", or with a trailing note when the offset is padding / inside a scalar
    path = ''
    while True:
        cand = [m for m in M.get(t, []) if m[0] <= rem < m[0] + max(m[1], 1)]
        if not cand: return path + ' + 0x%X' % rem if rem else path, 'no member at this offset: add one to %s' % t
        off, sz, n, es, mt, ct = cand[-1]; sub = rem - off
        if n.startswith('pad'): return path + ' + 0x%X' % rem, 'offset 0x%X of %s is padding (%s): add a member there' % (rem, t, n)
        if es:
            path += '.%s[%d]' % (n, sub // es); sub %= es
        else: path += '.' + n
        if mt != '-' and mt in M: t, rem = mt, sub; continue
        return path + (' + 0x%X' % sub if sub else ''), None

def find(R, M, addr):
    for s, e, n, t, c, es, h in R:
        if s <= addr < e:
            i, rem = divmod(addr - s, es) if es else (0, addr - s)
            base = '%s[%d]' % (n, i) if c > 1 else n
            p, note = member_path(M, t, rem)
            return (s, e, n, t, c, es, h), base + p, note
    return None

def violations():
    R, M = load(); out = []
    for l in open('calib/symbols.tsv'):
        p = l.rstrip('\n').split('\t')
        if len(p) < 2 or not p[0].startswith('0x'): continue
        a, name = int(p[0], 16), p[1]; f = find(R, M, a)
        if f and not (a == f[0][0] and name == f[0][2]): out.append(('calib/symbols.tsv', name, a, f))
    users = {}
    for fn in glob.glob('src/*.c') + glob.glob('nonmatching/*.c') + ['src/symbols.h'] + glob.glob('include/*.h'):
        code = re.sub(r'//[^\n]*', '', re.sub(r'/\*.*?\*/', ' ', open(fn, errors='replace').read(), flags=re.S))   # comments do not count
        for m in set(re.findall(r'\bD_([0-9A-Fa-f]{6,8})\b', code)):
            users.setdefault(int(m, 16), set()).add(fn)
    for a in sorted(users):
        f = find(R, M, a)
        if f: out.append((' '.join(sorted(users[a])), 'D_%X' % a, a, f))
    return out

def describe(v):
    where, name, a, (rng, form, note) = v; s, e, n, t, c, es, h = rng
    kind = 'calib/symbols.tsv row' if where == 'calib/symbols.tsv' else 'splat label used in ' + where
    idx = ' (index with the element variable: %s[i]..., or the char-base form `(T *)((char *)&%s + i*0x%X)`)' % (n, form, es) if c > 1 else ''
    return ('%s (0x%X, %s) is inside %s (%s%s, 0x%X..0x%X, %s): use `%s` instead%s.%s Remove the separate symbol and its extern.'
            % (name, a, kind, n, t, '[%d]' % c if c > 1 else '', s, e, h, form, idx, ' Note: ' + note + '.' if note else ''))

if __name__ == '__main__':
    bad = violations()
    if '--fresh' in sys.argv[1:]:
        r = subprocess.run([sys.executable, '-I', 'scripts/struct_ranges.py', '--check'], capture_output=True, text=True)
        if r.returncode: print(r.stdout.strip() or r.stderr.strip()); bad = bad or [None]
    for v in bad:
        if v: print('ALIAS INSIDE A STRUCT: ' + describe(v))
    if not bad and '--quiet' not in sys.argv[1:]: print('structguard: no symbols inside struct/array ranges')
    sys.exit(1 if bad else 0)
