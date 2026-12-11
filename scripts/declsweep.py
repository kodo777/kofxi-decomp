#!/usr/bin/env python3
"""Declaration order x pragma sweep over parked rows (CPU only; MWCCPS2-Matching-Techniques' "test interacting controls" idea,
docs/PRIOR-ART-2.md).

    python3 -I scripts/declsweep.py [ADDR ...] [-j N]

The parked tier tried declaration orders and pragmas one at a time (optsweep.py --parked: build/optsweep/parked_sweep.tsv). This tries them
together. Per parked/deferred row with a nonmatching/ attempt:
- the local declarations at the top of the row's function body (plain lines `type a, *b;` with no call and no initialiser that names
  another local of the block) give variants: the block reversed, and every adjacent pair swapped;
- each variant is built plain and with the row's best single pragma from parked_sweep.tsv (if it had one), through scripts/gap.sh
  (exe, the build's pipeline: pads, size floor), and scored with objdiff against build/target/<unit>.o (the fn.py check metric).
Writes build/declsweep/report.tsv: addr, recorded %, attempt %, pragma-only %, best decl-only %, best combined %, best variant, verdict
(COMBO_MATCH / COMBO_GAIN = the combination beats both single factors / DECL_GAIN / NONE). Best sources: build/declsweep/<unit>/best.c.
Read-only for the repo (build/ only).
"""
import json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor, as_completed

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
OUT = 'build/declsweep'
BUILD = 'mwcps2-3.0.1b198-051011'
TYPEW = r'(?:const|volatile|unsigned|signed|register|short|long|int|char|float|double|void|struct\s+\w+|union\s+\w+|[A-Z]\w*|u8|u16|u32|s8|s16|s32|f32)'
DECL = re.compile(r'^(\s+)(?:%s\s+)+[\s\*]*[A-Za-z_]\w*(?:\s*\[[^\]]*\])*(?:\s*=\s*[^;(]+)?(?:\s*,\s*[\s\*]*[A-Za-z_]\w*(?:\s*\[[^\]]*\])*(?:\s*=\s*[^;(,]+)?)*\s*;\s*(?://.*|/\*.*\*/)?$' % TYPEW)


def names(line):
    body = re.sub(r'//.*|/\*.*?\*/', '', line).strip().rstrip(';')
    out = []
    for part in body.split(','):
        part = part.split('=')[0]
        m = re.findall(r'([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*$', part.strip())
        if m:
            out.append(m[-1])
    return out


def decl_block(lines, fname):
    """(start, end) line indices of the declaration block at the top of fname's body, or None."""
    for i, l in enumerate(lines):
        if re.match(r'^[^\s#/].*\b%s\s*\(' % re.escape(fname), l) and not l.rstrip().endswith(';'):
            j = i
            while j < len(lines) and '{' not in lines[j]:
                j += 1
            s = j + 1
            e = s
            while e < len(lines) and DECL.match(lines[e]):
                e += 1
            return (s, e) if e - s >= 2 else None
    return None


def independent(a, b):
    na, nb = names(a), names(b)
    return not any(re.search(r'\b%s\b' % n, b.split('=', 1)[1]) for n in na if '=' in b) and \
        not any(re.search(r'\b%s\b' % n, a.split('=', 1)[1]) for n in nb if '=' in a)


def variants(lines, blk):
    s, e = blk
    blkl = lines[s:e]
    out = []
    rev = blkl[::-1]
    if all(independent(rev[i], rev[j]) for i in range(len(rev)) for j in range(i + 1, len(rev))):
        out.append(('reverse', lines[:s] + rev + lines[e:]))
    for k in range(len(blkl) - 1):
        if independent(blkl[k], blkl[k + 1]):
            b = list(blkl); b[k], b[k + 1] = b[k + 1], b[k]
            out.append(('swap%d' % k, lines[:s] + b + lines[e:]))
    return out


def with_pragma(lines, fname, tag):
    """Wrap fname's definition in the pragma (optsweep's spelling)."""
    for i, l in enumerate(lines):
        if re.match(r'^[^\s#/].*\b%s\s*\(' % re.escape(fname), l) and not l.rstrip().endswith(';'):
            depth, j, seen = 0, i, False
            while j < len(lines):
                depth += lines[j].count('{') - lines[j].count('}')
                seen = seen or '{' in lines[j]
                if seen and depth == 0:
                    break
                j += 1
            if tag.startswith('optimization_level'):
                pre, post = ['#pragma optimization_level %s\n' % tag.split()[1]], ['#pragma optimization_level reset\n']
            else:
                pre, post = ['#pragma push\n', '#pragma %s\n' % tag], ['#pragma pop\n']
            return lines[:i] + pre + lines[i:j + 1] + post + lines[j + 1:]
    return None


def pct(obj, unit):
    t = 'build/target/%s.o' % unit
    if not (os.path.exists(obj) and os.path.exists(t)):
        return None
    d = subprocess.run(['tools/bin/objdiff-cli', 'diff', '-1', t, '-2', obj, '-o', '-', '--format', 'json'], capture_output=True, text=True)
    if d.returncode:
        return None
    j = json.loads(d.stdout)
    F = [s for s in j['left']['symbols'] if s.get('kind') == 'SYMBOL_FUNCTION' and int(s.get('size') or 0)]
    if not F or any(s.get('match_percent') is None for s in F):
        return None
    return sum(s['match_percent'] * int(s['size']) for s in F) / sum(int(s['size']) for s in F)


def build(unit, tag, lines):
    d = os.path.join(R, OUT, unit, re.sub(r'[^A-Za-z0-9]+', '_', tag))
    os.makedirs(d, exist_ok=True)
    c, o = d + '/%s.c' % unit, d + '/%s.o' % unit   # same basename: gap.sh's per-unit pad applies
    open(c, 'w').write(''.join(lines))
    if os.path.exists(o):
        os.unlink(o)
    subprocess.run(['scripts/gap.sh', BUILD, c, o, '-O4,p', '-i', R + '/src', '-i', R + '/include'], capture_output=True)
    return pct(o, unit), c


def probe(row):
    addr, unit, prag = row
    src = 'nonmatching/%s.c' % unit
    lines = open(src).readlines()
    fname = 'FUN_%08x' % addr
    blk = decl_block(lines, fname)
    base, _ = build(unit, 'attempt', lines)
    pl = with_pragma(lines, fname, prag) if prag else None
    p_only = build(unit, 'pragma', pl)[0] if pl else None
    if not blk:
        return addr, base, p_only, None, None, '-', 'NO_DECL_BLOCK'
    best_d, best_c, best_tag, best_src = None, None, '-', None
    for tag, v in variants(lines, blk):
        p, c = build(unit, tag, v)
        if p is not None and (best_d is None or p > best_d):
            best_d = p
            if best_c is None or p > best_c:
                best_c, best_tag, best_src = p, tag, c
        if prag:
            pv = with_pragma(v, fname, prag)
            if pv:
                p2, c2 = build(unit, tag + '+' + prag, pv)
                if p2 is not None and (best_c is None or p2 > best_c):
                    best_c, best_tag, best_src = p2, tag + '+' + prag, c2
    if best_src:
        subprocess.run(['cp', best_src, os.path.join(OUT, unit, 'best.c')])
    singles = max(x for x in (base, p_only, best_d, -1) if x is not None)
    if best_c is not None and best_c >= 99.9999 and '+' in best_tag:
        v = 'COMBO_MATCH'
    elif best_c is not None and '+' in best_tag and best_c > singles + 1e-9:
        v = 'COMBO_GAIN'
    elif best_d is not None and base is not None and best_d > base + 1e-9:
        v = 'DECL_MATCH' if best_d >= 99.9999 else 'DECL_GAIN'
    else:
        v = 'NONE'
    return addr, base, p_only, best_d, best_c, best_tag, v


def main():
    args = sys.argv[1:]
    j = 12
    if '-j' in args:
        i = args.index('-j'); j = int(args[i + 1]); del args[i:i + 2]
    if any(a.startswith('-') for a in args):
        sys.exit(__doc__)
    st = {}
    for l in open('docs/QUEUE.md'):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 9 and c[1].isdigit():
            st[int(c[2], 16)] = c[8]
    want = {int(a, 16) for a in args}
    prag = {}
    sw = 'build/optsweep/parked_sweep.tsv'
    if os.path.exists(sw):
        hdr = None
        for l in open(sw):
            c = l.rstrip('\n').split('\t')
            if hdr is None:
                hdr = {k: i for i, k in enumerate(c)}; continue
            v = c[hdr['best_variant']]
            if v not in ('base', '', '-char unsigned'):
                prag[int(c[0], 16)] = v.replace(' around the function', '')
    rows = [(a, 'fun_%08x' % a, prag.get(a)) for a, s in sorted(st.items())
            if (a in want if want else s in ('parked', 'deferred')) and os.path.exists('nonmatching/fun_%08x.c' % a)]
    subprocess.run([sys.executable, '-I', 'scripts/gen_target_objs.py'], capture_output=True)
    os.makedirs(OUT, exist_ok=True)
    rec = {int(l.split('\t')[0], 0): l.split('\t')[1].strip() for l in open('config/queue_pct.tsv') if l.strip() and not l.startswith('#')}
    f2 = lambda x: '-' if x is None else '%.2f' % x
    res = []
    with ThreadPoolExecutor(j) as ex:
        for fut in as_completed([ex.submit(probe, r) for r in rows]):
            r = fut.result(); res.append(r)
            print('0x%x rec %s attempt %s pragma %s decl %s combo %s [%s] %s' % (r[0], rec.get(r[0], '-'), f2(r[1]), f2(r[2]), f2(r[3]), f2(r[4]), r[5], r[6]), flush=True)
    res.sort()
    with open(OUT + '/report.tsv', 'w') as f:
        f.write('addr\trecorded_pct\tattempt_pct\tpragma_pct\tdecl_pct\tcombo_pct\tbest_variant\tverdict\n')
        for r in res:
            f.write('0x%x\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n' % (r[0], rec.get(r[0], '-'), f2(r[1]), f2(r[2]), f2(r[3]), f2(r[4]), r[5], r[6]))
    c = {}
    for r in res:
        c[r[6]] = c.get(r[6], 0) + 1
    print('%d rows: %s' % (len(res), ', '.join('%s %d' % kv for kv in sorted(c.items()))))


if __name__ == '__main__':
    main()
