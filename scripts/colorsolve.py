"""Colouring solver: replay CodeWarrior's simplify (BE_SimplifyGraph) from the diagnostic log and find which spill-cost change
puts the nodes in the colour order the target needs.

Usage: python3 -I scripts/colorsolve.py ADDR [--src FILE] [--log FILE] [--class C]
  Compiles the attempt with explain.py (--keep, the exe's residue replayed) unless --log names a diag.log already made, then:
  1. replays simplify from the IGRAPH/IGCOST records (patches/mwcc-diag 0004) and checks the replay gives the logged colour order
     (COLOR records); a mismatch is reported and the solver stops;
  2. takes explain.py's register findings that say "colour X before Y" (reg-taken: the wanted register was held by an
     earlier-coloured interfering node) and, for each such pair, searches the smallest change of X's or Y's spill cost that
     makes X coloured before Y in the replay, keeping every other node's cost;
  3. prints the change in source terms: the spill cost is the weighted count of the value's uses and definitions (a loop body
     weighs more), so `cost +N` means more uses (or uses in a hotter block), `-N` fewer; with the weights seen for that node.
How simplify orders nodes (Coloring.c): nodes with degree < k are pushed in index order (creation order); when only
high-degree nodes are left, the one with the lowest cost/degree is pushed (a spill candidate; the list is scanned from the
highest index, ties keep the first), and the scan repeats. The stack pops the last pushed first: a node pushed late is
coloured early. So among high-degree nodes a HIGHER cost (or lower degree) means coloured EARLIER.
"""
import argparse, os, re, struct, subprocess, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.append(os.path.join(R, 'scripts'))


def f32(x):
    return struct.unpack('<f', struct.pack('<f', x))[0]


def parse(log, cls):
    """[(graph, costs, colour order)] per colouring round of the class, for each function in the log"""
    funcs = {}
    cur = None
    g = None
    for line in open(log, errors='replace'):
        if line.startswith('== '):
            cur = funcs.setdefault(line[3:].split(' | ')[0], [])
            continue
        m = re.match(r'IGRAPH class (\d+) k (\d+) first (\d+) end (\d+)', line)
        if m and cur is not None:
            g = None
            if int(m.group(1)) == cls:
                g = {'k': int(m.group(2)), 'first': int(m.group(3)), 'end': int(m.group(4)), 'nodes': {}, 'cost': None,
                     'order': []}
                cur.append(g)
            continue
        m = re.match(r'  g(\d+) cost (-?\d+) deg (-?\d+) fl ([0-9a-f]+) var (\S+) adj(.*)', line)
        if m and g is not None:
            g['nodes'][int(m.group(1))] = {'deg': int(m.group(3)), 'fl': int(m.group(4), 16), 'var': m.group(5),
                                           'adj': [int(x) for x in m.group(6).split()], 'cost': int(m.group(2))}
            continue
        if line.startswith('IGCOST') and g is not None:
            g['cost'] = {int(a): int(b) for a, b in re.findall(r'(\d+):(-?\d+)', line)}
            continue
        m = re.match(r'COLOR class (\d+)', line)
        if m and g is not None and int(m.group(1)) != cls:
            g = None
            continue
        m = re.match(r'  n(\d+) -> r(-?\d+)', line)
        if m and g is not None:
            g['order'].append(int(m.group(1)))
    return funcs


def simplify(g, cost, scan=None):
    """the push order of BE_SimplifyGraph (list of node indices; colouring pops from the end); scan: the order the nodes
    are visited in (default: index order, i.e. creation order), to try a different creation order"""
    k, first, end = g['k'], g['first'], g['end']
    scan = scan or list(range(first, end))
    N = g['nodes']
    deg = {i: N[i]['deg'] for i in N}
    removed = set()
    stack = []

    def remove(i):
        for nb in N[i]['adj']:
            if nb in deg:
                deg[nb] -= 2 if (N[i]['fl'] & 0x200) or (N[nb]['fl'] & 0x200) else 1
        removed.add(i)
        stack.append(i)

    def simp():
        while True:
            changed = False
            spill = []
            for i in scan:
                if i not in N or i in removed or N[i]['fl'] & 6:
                    continue
                if deg[i] < k:
                    remove(i)
                    changed = True
                else:
                    spill.insert(0, i)      # prepended: the list runs from the last scanned down
            if not changed:
                return spill

    spill = simp()
    while spill:
        best, pick = None, None
        for i in spill:
            fl = N[i]['fl']
            cur = 3.4028234663852886e38 if fl & 0x80 else 1.7014117331926443e38 if fl & 0x400 else \
                f32(f32(float(cost.get(i, 0))) / f32(float(deg[i])))
            if best is None or cur < best:
                best, pick = cur, i
        remove(pick)
        spill = simp()
    return stack


def colour_order(g, cost, scan=None):
    return [i for i in reversed(simplify(g, cost, scan)) if not g['nodes'][i]['fl'] & 4]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('addr')
    ap.add_argument('--src')
    ap.add_argument('--log')
    ap.add_argument('--class', dest='cls', type=int, default=0)
    ap.add_argument('--summary', action='store_true', help='one line (scripts/explain_all.py, fn.py brief)')
    a = ap.parse_args()
    summary = []
    if a.summary:
        real = sys.stdout
        sys.stdout = open(os.devnull, 'w')
    addr = int(a.addr, 16)
    unit = 'fun_%08x' % addr
    findings = []
    if not a.log:
        import json
        j = os.path.join(R, 'build/explain', unit + '.colorsolve.json')
        if os.path.exists(j):
            os.unlink(j)
        cmd = [sys.executable, '-I', os.path.join(R, 'scripts/explain.py'), a.addr, '--keep', '--json', j, '--quiet']
        if a.src:
            cmd += ['--src', a.src]
        p = subprocess.run(cmd, capture_output=True, text=True)
        if not os.path.exists(j):
            sys.exit('explain.py failed: %s' % p.stderr.strip()[-500:])
        d = json.load(open(j))
        findings = d['findings']
        a.log = os.path.join(R, 'build/explain', unit, 'diag.log')
        sym = d['sym']
    else:
        sym = None
    funcs = parse(a.log, a.cls)
    if sym is None:
        sym = next(iter(funcs))
    rounds = [g for g in funcs.get(sym, []) if g['cost'] is not None or g['order']]
    if not rounds:
        sys.exit('no IGRAPH records for %s (a native built without patches/mwcc-diag 0004?)' % sym)
    g = rounds[-1]
    cost = g['cost'] or {i: g['nodes'][i]['cost'] for i in g['nodes']}
    order = colour_order(g, cost)
    logged = g['order']
    if order[:len(logged)] != logged:
        k = next((x for x in range(min(len(order), len(logged))) if order[x] != logged[x]), None)
        print('replay MISMATCH at colour #%s: replay %s, log %s' % (k, order[k:k + 5] if k is not None else order[:5],
                                                                   logged[k:k + 5] if k is not None else logged[:5]))
        sys.exit(1)
    pos = {n: i for i, n in enumerate(order)}
    # what each node computes: its definitions in the listing just before colouring (explain.py's parser)
    import explain as E
    defs = {}
    try:
        L = E.parse_log(a.log)[sym].listings
        pre = next((L[i - 1] for i in range(1, len(L)) if L[i][0].startswith('After register coloring')), None)
    except Exception:
        pre = None
    if pre:
        def opnd(x):
            m = re.match(r'r(\d+):(-?\d+)/([0-9a-f]+)', x)
            if not m:
                return re.sub(r'^k\d+:', '', x)
            v = int(m.group(2))
            if int(m.group(1)) == a.cls and v in g['nodes'] and g['nodes'][v]['var'] != '-':
                return g['nodes'][v]['var']
            return 'n%d' % v if int(m.group(1)) == a.cls and v >= g['first'] else E.rname(int(m.group(1)), v)
        for b in pre[1]:
            for ins in b['ins']:
                for x in ins['args']:
                    m = re.match(r'r(\d+):(-?\d+)/([0-9a-f]+)', x)
                    if m and int(m.group(1)) == a.cls and int(m.group(3), 16) & 2:
                        defs.setdefault(int(m.group(2)), []).append('%s %s' % (ins['op'], ', '.join(opnd(y) for y in ins['args'])))
    print('%s class %d: %d nodes, k %d; replay = logged colour order (%d coloured)' %
          (sym, a.cls, len(g['nodes']), g['k'], len(logged)))

    def name(n):
        v = g['nodes'][n]['var']
        d = defs.get(n, [])
        what = ('; defined by: ' + ' | '.join(d[:3]) + (' ...' if len(d) > 3 else '')) if d and (v == '-' or v.startswith('@')) else ''
        return 'n%d (%s, cost %d, degree %d%s)' % (n, 'var ' + v if v != '-' else 'temp', cost.get(n, 0), g['nodes'][n]['deg'], what)

    pairs = []
    for f in findings:
        for m in re.finditer(r'colour n(\d+) \([^)]*\) before n(\d+)', f['text']):
            p = (int(m.group(1)), int(m.group(2)))
            if p not in pairs:
                pairs.append(p)
    if not pairs:
        print('no "colour X before Y" findings (explain.py): nothing to solve')
        if a.summary:
            sys.stdout = real
            print('-')
        return
    for x, y in pairs:
        if x not in pos or y not in pos:
            continue
        print('\nwant %s coloured before %s (now #%d and #%d)' % (name(x), name(y), pos[x] + 1, pos[y] + 1))
        sols = []
        for node, sign in ((x, +1), (y, -1), (x, -1), (y, +1)):
            base = cost.get(node, 0)
            for d in range(1, 4097):
                c = dict(cost)
                c[node] = base + sign * d
                if c[node] < 0:
                    break
                o = colour_order(g, c)
                p = {n: i for i, n in enumerate(o)}
                if p[x] < p[y]:
                    moved = sum(1 for n in order if n not in (x, y) and (p[n] < p[x]) != (pos[n] < pos[x]))
                    sols.append((d, node, sign, c[node], moved))
                    break
        # creation order: the nodes that leave simplify in the same scan are pushed in index order (lower first, so
        # coloured later); a node created later than the other is coloured before it
        scan = [n for n in range(g['first'], g['end']) if n != y]
        scan.insert(scan.index(x), y)          # y created just before x
        o = colour_order(g, cost, scan)
        p = {n: i for i, n in enumerate(o)}
        if p[x] < p[y]:
            moved = sum(1 for n in order if n not in (x, y) and (p[n] < p[x]) != (pos[n] < pos[x]))
            tx, ty = g['nodes'][x]['var'], g['nodes'][y]['var']
            dy = defs.get(y, [])
            summary.append('%s before %s: %s' % (tx if tx != '-' else 'n%d' % x, (ty if ty != '-' else 'n%d' % y) +
                                                (' (%s)' % dy[0] if dy and (ty == '-' or ty.startswith('@')) else ''),
                                                'make the temporary a variable declared before it' if ty.startswith('@') and
                                                not tx.startswith('@') else 'create %s first' % (ty if ty != '-' else 'n%d' % y)))
            print('   creation order: with n%d created before n%d (now %d > %d) the order flips%s.' %
                  (y, x, y, x, '' if not moved else ' (%d other nodes change place too)' % moved))
            print('      Nodes are numbered: user variables in declaration order, then the compiler temporaries (@NN, made '
                  'by CSE/the optimizer) in creation order, then the code generator\'s values.')
            if ty.startswith('@') and not tx.startswith('@'):
                print('      -> %s is a compiler temporary, numbered after every user variable: replace it with a user '
                      'variable declared before %s (e.g. `int k = <its expression>;` first in the block) and use it where '
                      'the temporary was used (pad_pollAll 0x1A21D0: @72 = i & 0xff -> int k = i;)' % (ty, tx))
            elif tx != '-' and ty != '-' and not tx.startswith('@') and not ty.startswith('@'):
                print('      -> declare %s before %s' % (ty, tx))
            else:
                print('      -> make n%d\'s value exist earlier (a variable declared earlier, or an expression computed '
                      'earlier) than n%d\'s' % (y, x))
        if not sols:
            print('   no single cost change up to 4096 does it')
            continue
        sols.sort(key=lambda s: (s[4], s[0]))
        if not any(i.startswith(g['nodes'][x]['var'] + ' before') for i in summary):
            d, node, sign, newc, moved = sols[0]
            v = g['nodes'][node]['var']
            summary.append('%s before %s: cost of %s %+d' % (g['nodes'][x]['var'], g['nodes'][y]['var'],
                                                              v if v != '-' else 'n%d' % node, sign * d))
        for d, node, sign, newc, moved in sols:
            print('   %s cost %d -> %d (%+d)%s' % (name(node).split(' (')[0] + ' (' + (('var ' + g['nodes'][node]['var'])
                                                  if g['nodes'][node]['var'] != '-' else 'temp') + ')',
                                                  cost.get(node, 0), newc, sign * d,
                                                  '' if not moved else '; %d other nodes change place too' % moved))
        print('   (cost = weighted uses + definitions: +N = more uses or uses in a hotter block, -N = fewer; a use in '
              'straight-line code weighs 1 per block weight, loop bodies more)')
    if a.summary:
        sys.stdout = real
        print('; '.join(summary[:4]) + (' (+%d more pairs)' % (len(summary) - 4) if len(summary) > 4 else '') if summary
              else 'no single-pair solution')


if __name__ == '__main__':
    main()
