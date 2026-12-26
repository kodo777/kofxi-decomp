"""Static check of host C against the original's constant data: every word that a host-checked function of the original (and the
library functions it calls) reads by constant address from data no instruction can write (scripts/mipsdiff/neverwritten.py) must
appear as a literal of the host C function or of the static functions and macros of its file it uses. mipsdiff no longer mutates
that data (an input the game cannot give), so this check is what covers the host C's copies of it.

A literal: a hex or decimal integer (as written, and as the low 32 bits of its value), a float literal (its single-precision bits),
an fb(0x...) bit pattern. A word of 0 always passes (the host C's zero initialisers). Exit 1 when a word is missing.
Usage: python3 -I scripts/mipsdiff/hostlit.py [FUN_xxxxxxxx ...]   (default: every host: row of config/port_verified.tsv and
config/port_pending.tsv)"""
import glob, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import neverwritten as NW
R = NW.R

def rows():
    out = []
    for p in ('config/port_verified.tsv', 'config/port_pending.tsv'):
        for l in open(os.path.join(R, p)):
            k = l.split('\t')[0]
            if k.startswith('host:') and k[5:] not in out: out.append(k[5:])
    return out

def tree(f, wd, L):
    """f and the library functions it calls (jal), transitively, inside the code range"""
    import bisect
    seen = set(); st = [f]
    while st:
        a = st.pop()
        if a in seen or not NW.CODE_LO <= a < NW.CODE_HI: continue
        seen.add(a); i = bisect.bisect_right(L, a); end = L[i] if i < len(L) else NW.CODE_HI
        for pc in range(a, end, 4):
            w = wd(pc)
            if w >> 26 == 3: st.append((pc & 0xF0000000) | (w & 0x3FFFFFF) << 2)
    return seen

def c_functions(src):
    """{name: body} of the top-level functions of a C file, and {name: text} of its #defines"""
    F = {}; D = {}
    for m in re.finditer(r'^#define\s+(\w+)(.*(?:\\\n.*)*)', src, re.M): D[m.group(1)] = m.group(2)
    for m in re.finditer(r'^[A-Za-z_][\w \t\*]*?\b(\w+)\s*\([^;{}]*\)\s*\{', src, re.M):
        i = m.end(); depth = 1
        while depth and i < len(src):
            depth += {'{': 1, '}': -1}.get(src[i], 0); i += 1
        F[m.group(1)] = src[m.start():i]
    return F, D

def literals(text):
    out = set()
    text = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', text, flags=re.S)
    for m in re.finditer(r'(?<![\w.])(0[xX][0-9A-Fa-f]+|\d+\.\d*(?:[eE][-+]?\d+)?|\.\d+(?:[eE][-+]?\d+)?|\d+[eE][-+]?\d+|\d+)([uUlLfF]*)', text):
        t, suf = m.group(1), m.group(2).lower()
        if t.lower().startswith('0x'): v = int(t, 16); out.add(v & 0xFFFFFFFF)
        elif 'f' in suf or '.' in t or 'e' in t.lower():
            x = float(t); out.add(struct.unpack('<I', struct.pack('<f', x))[0]); out.add(struct.unpack('<I', struct.pack('<f', -x))[0])
        else:
            v = int(t); out.add(v & 0xFFFFFFFF); out.add(-v & 0xFFFFFFFF)
    return out

def host_literals(name):
    for p in sorted(glob.glob(os.path.join(R, 'port/sdk/pure/*.c'))):
        src = open(p).read()
        F, D = c_functions(src)
        if name not in F: continue
        used = set(); st = [name]; text = ''
        while st:
            n = st.pop()
            if n in used: continue
            used.add(n); body = F.get(n) or D.get(n) or ''; text += body + '\n'
            for ident in set(re.findall(r'\b[A-Za-z_]\w*\b', body)):
                if (ident in F or ident in D) and ident not in used: st.append(ident)
        for m in re.finditer(r'^(?:static\s+)?(?:const\s+)?[\w ]+\s+(\w+)\s*\[[^\]]*\](?:\[[^\]]*\])*\s*=\s*\{', src, re.M):   # tables
            if m.group(1) in text: text += src[m.start():src.index(';', m.end())] + '\n'
        return literals(text), os.path.relpath(p, R)
    return None, None

def main():
    b, wd = NW._image(); L, _ = NW._labels()
    never, reads = NW.cached()
    names = [a for a in sys.argv[1:]] or rows()
    bad = 0
    for name in names:
        f = int(name[-8:], 16)
        need = {}
        for t in sorted(tree(f, wd, L)):
            for a, n in reads.get(t, []):
                if not NW.is_never(never, a): continue
                for q in range(a & ~3, a + n, 4): need[q] = (wd(q), t)
        lits, path = host_literals(name)
        if lits is None: print('%s: no host C found in port/sdk/pure' % name); bad += 1; continue
        miss = sorted((q, v, t) for q, (v, t) in need.items() if v and v not in lits)
        if miss:
            bad += 1
            print('%s (%s): %d constant words read, %d not among the host C literals: %s' % (name, path, len(need), len(miss),
                  ', '.join('0x%X=0x%08X (read by 0x%X)' % m for m in miss[:12]) + (' ...' if len(miss) > 12 else '')))
        else: print('%s (%s): %d constant words read from never-written data, all among the host C literals' % (name, path, len(need)))
    sys.exit(1 if bad else 0)

if __name__ == '__main__':
    main()
