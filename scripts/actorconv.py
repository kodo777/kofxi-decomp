"""Switch raw Actor offsets to include/actor.h members, one unit at a time (scratch worktree).

  python3 -I scripts/actorconv.py BASEDIR [UNIT ...]   (default: every src/ unit that mentions Actor)

In each unit, for every variable declared `Actor *v` (parameters and locals), `*(T *)((char *)v + 0xOFF)` (and `((T *)v)` forms with a
byte offset) becomes `v->member` when actor.h has a member at OFF of exactly type T. A cast whose type differs from the member's (sign
or width) is left alone and listed: matched code is evidence for the member's type. The unit is then compiled (scripts/gap.sh) and its
object compared with BASEDIR/<unit>.c.o (a copy of build/src/ from a verified build); a unit whose object changes is restored.
Prints one line per unit; `make verify` afterwards."""
import glob, os, re, subprocess, sys
sys.path.append(os.path.dirname(os.path.abspath(__file__)))
import funcs as FN

BASE = sys.argv[1]; R = os.getcwd()
units = sys.argv[2:] or sorted(os.path.basename(p)[:-2] for p in glob.glob('src/*.c') if 'Actor' in open(p).read())
SZ = {'char': 1, 'unsigned char': 1, 'signed char': 1, 'short': 2, 'unsigned short': 2, 'int': 4, 'unsigned int': 4, 'float': 4}
t = FN.strip_comments(open('include/actor.h').read())
body = t[t.index('{', t.index('typedef struct Actor')) + 1:t.index('} Actor;')]
mem, off = {}, 0
for d in body.split(';'):
    m = re.match(r'\s*([\w ]+?)\s*(\*+|\s)\s*(\w+)\s*(?:\[\s*(.*?)\s*\])?\s*$', d)   # pointer members (`short *p`) are 4 bytes
    if not m: continue
    ty, name, n = m.group(1).strip() + (' ' + m.group(2) if '*' in m.group(2) else ''), m.group(3), m.group(4)
    if not name.startswith(('pad', 'unk')): mem[off] = (ty, name)
    off += (4 if '*' in ty else SZ[ty]) * (eval(n, {}) if n else 1)
def canon(ty): return {'unsigned': 'unsigned int', 'signed': 'int', 'signed int': 'int'}.get(ty.strip(), ty.strip())
def dis(p):
    r = subprocess.run(['mips64-linux-gnu-objdump', '-dr', '-s', '-m', 'mips:5900', p], capture_output=True, text=True).stdout
    return re.sub(r'^.*file format.*$', '', r, flags=re.M)
os.makedirs('build/actorconv', exist_ok=True)
tot = 0
for u in units:
    p = 'src/%s.c' % u; s0 = open(p).read()
    vars_ = set(re.findall(r'\bActor\s*\*\s*(\w+)', FN.strip_comments(s0)))
    if not vars_: continue
    rep, skip = 0, []
    def sub(m):
        global rep
        ty, v, o = canon(m.group(1)), m.group(2), int(m.group(3), 16)
        if v not in vars_: return m.group(0)
        if o not in mem: skip.append('0x%X no member' % o); return m.group(0)
        mty, name = mem[o]
        if canon(mty) != ty: skip.append('0x%X cast %s, member %s %s' % (o, ty, mty, name)); return m.group(0)
        rep += 1; return '%s->%s' % (v, name)
    s1 = re.sub(r'\*\s*\(\s*((?:unsigned |signed )?(?:char|short|int|float)|unsigned|signed)\s*\*\s*\)\s*\(\s*\(\s*char\s*\*\s*\)\s*(\w+)\s*\+\s*(0x[0-9a-fA-F]+)\s*\)', sub, s0)
    if not rep:
        if skip: print('%s: nothing switched; left: %s' % (u, '; '.join(sorted(set(skip)))[:200]))
        continue
    open(p, 'w').write(s1)
    o = 'build/actorconv/%s.o' % u
    if os.path.exists(o): os.remove(o)
    r = subprocess.run([R + '/scripts/gap.sh', 'mwcps2-3.0.1b198-051011', p, o, '-O4,p', '-i', R + '/src', '-i', R + '/include'], capture_output=True, text=True)
    b = os.path.join(BASE, u + '.c.o')
    if r.returncode or not os.path.exists(o) or not os.path.exists(b) or dis(o) != dis(b):
        open(p, 'w').write(s0)
        print('%s: RESTORED (%s; %d accesses)' % (u, 'compile error' if r.returncode else 'code changes', rep)); continue
    tot += rep
    print('%s: %d accesses switched%s' % (u, rep, ('; left: ' + '; '.join(sorted(set(skip)))[:160]) if skip else ''))
print('switched %d accesses' % tot)
