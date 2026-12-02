"""Describe the GCC-built (div-trap) game functions of docs/GCC-UNITS.md: callees (tagged by library range), strings, callers and the scene
functions that reach them. Usage: python3 -I scripts/gcc_report.py > build/gcc_report.txt"""
import os, bisect, collections, json, re, struct
OFF = 0xFFF00; CODE_HI = 0x358400
e = open(os.environ.get('ORIG', 'orig/SLPS_256.60'), 'rb').read(); W = lambda a: struct.unpack_from('<I', e, a - OFF)[0]
lab = {int(k, 16): v for k, v in json.load(open('build/labels.json')).items()}; A = sorted(lab); Aset = set(A)
end = {A[i]: (A[i + 1] if i + 1 < len(A) else CODE_HI) for i in range(len(A))}
names = {}
for l in open('config/symbol_addrs.txt'):
    m = re.match(r'(\w+) = (0x[0-9A-Fa-f]+);', l)
    if m: names[int(m[2], 16)] = m[1]
RANGES = [(0x100000, 0x100230, 'crt0'), (0x108488, 0x109d78, 'libmpeg'), (0x119130, 0x11efb8, 'libsd/cdvd/pad/mc'), (0x127000, 0x12c000, 'libc'),
          (0x14a9c0, 0x14e3f0, 'CRI-ADX glue'), (0x1ab000, 0x1cd908, 'CRI-ADX/SFD'), (0x1dcb30, 0x1e7ee0, 'CRI-mw'), (0x21f018, 0x240d78, 'net:netif'),
          (0x25c8b8, 0x274e90, 'net:eenet'), (0x27bee0, 0x27d960, 'net:DNAS2'), (0x286b68, 0x2c5820, 'ssl'), (0x2e56c8, 0x2eb598, 'net:eenetctl'), (0x2f2178, 0x2fbda0, 'net:https/ssl')]
def tag(a):
    for lo, hi, t in RANGES:
        if lo <= a < hi: return t
    return 'game' if lab.get(a) == 'game' else 'lib?'
def owner(x): i = bisect.bisect_right(A, x) - 1; return A[i] if i >= 0 else None
callees = collections.defaultdict(set); callers = collections.defaultdict(set); strs = collections.defaultdict(list)
def cstr(v):
    if not (0x3d4700 <= v < 0x4056ff): return None
    b = e[v - OFF:v - OFF + 60]; s = b.split(b'\0')[0]
    return s.decode('latin1') if len(s) >= 4 and all(32 <= c < 127 for c in s) else None
for f in A:
    lui = {}
    for p in range(f, end[f], 4):
        w = W(p); op = w >> 26
        if op == 3:
            t = (w & 0x3FFFFFF) << 2
            if t in Aset: callees[f].add(t); callers[t].add(f)
        elif op == 0xF: lui[(w >> 16) & 31] = ((w & 0xFFFF) << 16, p)
        elif op in (9, 0xD):
            rs = (w >> 21) & 31
            if rs in lui and p - lui[rs][1] <= 24:
                v = lui[rs][0] + (struct.unpack('<h', struct.pack('<H', w & 0xFFFF))[0] if op == 9 else w & 0xFFFF)
                if v in Aset and v != f: callees[f].add(v); callers[v].add(f)
                s = cstr(v)
                if s and s not in strs[f]: strs[f].append(s)
def nm(a): return names.get(a, 'FUN_%08x' % a)
scenes = {a for a, n in names.items() if n.startswith('scene_')}
hits = [a for a in A if lab[a] == 'game' and any(W(p) == 0x1CD for p in range(a, end[a], 4))]
def scene_ancestors(f, depth=7):
    seen = {f}; fr = [f]; out = {}
    for d in range(1, depth + 1):
        nx = []
        for x in fr:
            for c in callers[x]:
                if c in seen: continue
                seen.add(c); nx.append(c)
                if c in scenes: out.setdefault(nm(c), d)
        fr = nx
    return out
for h in hits:
    print('%s 0x%x (%d B)' % (nm(h), h, end[h] - h))
    cs = collections.Counter(tag(c) for c in callees[h]); print('  callees by class:', dict(cs) or 'none')
    sdk = sorted('%s(%s)' % (nm(c), tag(c)) for c in callees[h] if tag(c) not in ('game', 'lib?', 'libc'))
    if sdk: print('  non-game callees:', ', '.join(sdk[:10]))
    print('  strings:', strs[h][:6] or 'none')
    print('  callers:', ', '.join('%s(%s)' % (nm(c), tag(c)) for c in sorted(callers[h])[:8]) or 'none (indirect?)', '| scenes reaching it (depth):', scene_ancestors(h) or 'none within 7')

# feature strings: which game functions reference console-only / arcade words, and which trap functions are within 2 call hops of them
import sys
FEAT = {'console-only': r'MEMORY|CARD|GALLERY|CHALLENGE|ENDLESS|PRACTICE|NETWORK|NET_|ONLINE|DNAS|SAVE|LOAD|OPTION|TUTORIAL|MISSION|PROFILE',
        'arcade': r'RANKING|ATTRACT|DEMO|CONTINUE|GAME OVER|INSERT|CREDIT|SELECT|BATTLE|FIGHT|ROUND|WIN'}
hit_f = {c: [] for c in FEAT}
for f in A:
    if lab[f] != 'game': continue
    for s in strs[f]:
        for c, rx in FEAT.items():
            if re.search(rx, s, re.I): hit_f[c].append((f, s))
print('\n== feature strings in game code'); 
for c, L in hit_f.items(): print(c, len(L), [(nm(f), s) for f, s in L[:12]])
def hop2(h):
    s1 = callers[h] | callees[h]; s2 = set(s1)
    for x in s1: s2 |= callers[x] | callees[x]
    return s2
print('\n== trap functions within 2 call hops of a feature-string function')
for h in hits:
    n2 = hop2(h)
    r = {c: sorted({s for f, s in L if f in n2})[:4] for c, L in hit_f.items()}
    print(nm(h), {c: v for c, v in r.items() if v} or 'none')

print('\n== lib? callees of trap functions')
for h in hits:
    L = sorted(c for c in callees[h] if tag(c) == 'lib?')
    if L: print(nm(h), [('%s' % nm(c), 'x%d callers' % len(callers[c])) for c in L])
