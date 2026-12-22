"""Explain why a parked attempt differs from the target, from the native compiler's own decisions (compiler-guided matching, step 2).

Usage: python3 -I scripts/explain.py ADDR [--src FILE] [--size N] [--keep] [--all]
  ADDR   the function (0x1985d0); the attempt is nonmatching/fun_<addr>.c unless --src; the size comes from docs/PARKED.tsv
         (or config/queue_pct.tsv / --size).
  --all  also print the words that match.

Compiles the attempt twice through scripts/gap.sh: with mwccps2.exe (the reference) and with the native built from patches/mwcc-diag
(MWCC=native MWCC_DIAG=<log>), which records the back end's decisions: pcode after every pass, the colouring order and each node's
register choice with the registers its neighbours already held, every scheduler pick with the ready list and the tie-break values,
and every branch delay-slot fill. It warns when the native's object differs from the exe's (stack residue, docs/TOOLS.md 'Native
compiler'): the explanation then describes the native's choices.

Then it lines the object up with the target word by word (difflib on mnemonics when the lengths differ), ties each word to its
pcode instruction (the last listing, "After NOP") and prints, for every differing word, the decision that produced it:
  - a delay slot: how the slot was filled (own block, moved or copied from the target block, nop) and what the target's slot holds;
  - a register: the virtual register (and C variable, if any) behind the operand, when it was coloured, which registers its
    neighbours held then (who took the target's register first), and whether a callee-saved register had to be added;
  - an order difference inside a block: the scheduler pick that put ours first, both instructions' ready-list values
    (pressure mode p, latest L, uncovers u, height h, kind k) and the first rule that separated them.
Each finding ends with a source-level suggestion. Output on stdout; the log and objects stay in build/explain/<unit>/ with --keep.
"""
import argparse, csv, difflib, os, re, shutil, struct, subprocess, sys, tempfile
sys.path.append(os.path.dirname(os.path.abspath(__file__)))
import calibrate as C

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
B = 'mwcps2-3.0.1b198-051011'
GPR = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
       's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']


def die(msg):
    print('explain.py: ' + msg, file=sys.stderr)
    sys.exit(2)


def lookup_size(addr):
    for path, acol, scol in (('docs/PARKED.tsv', 0, 2), ('config/queue_pct.tsv', None, None)):
        p = os.path.join(R, path)
        if not os.path.exists(p) or acol is None:
            continue
        for row in csv.reader(open(p), delimiter='\t'):
            try:
                if int(row[acol], 16) == addr:
                    return int(row[scol]), row[1]
            except (ValueError, IndexError):
                pass
    return None, None


def symname(addr):
    for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
        m = re.match(r'(\w+) = (0x[0-9A-Fa-f]+);', l)
        if m and int(m.group(2), 16) == addr and not m.group(1).startswith(('g_', 'D_')):
            return m.group(1)
    return 'FUN_%08x' % addr


def gap(src, out, native, log=None):
    env = dict(os.environ)
    env.pop('MWCC_DIAG', None)
    if native:
        env['MWCC'] = 'native'
        if log:
            env['MWCC_DIAG'] = log
    else:
        env['MWCC'] = 'exe'
    p = subprocess.run([R + '/scripts/gap.sh', B, src, out, '-O4,p', '-i', R + '/src', '-i', R + '/include'],
                       capture_output=True, text=True, env=env)
    if not os.path.exists(out):
        die('compile failed (%s):\n%s' % ('native' if native else 'exe', (p.stdout + p.stderr)[-2000:]))


def disasm(words, addr):
    with tempfile.NamedTemporaryFile(suffix='.bin', delete=False) as f:
        f.write(b''.join(struct.pack('<I', w) for w in words))
        name = f.name
    out = subprocess.run(['mips64-linux-gnu-objdump', '-D', '-b', 'binary', '-m', 'mips:5900', '-EL',
                          '--adjust-vma=0x%x' % addr, name], capture_output=True, text=True).stdout
    os.unlink(name)
    res = {}
    for l in out.splitlines():
        m = re.match(r'\s*([0-9a-f]+):\s+[0-9a-f]{8}\s+(.*)', l)
        if m:
            res[int(m.group(1), 16)] = re.sub(r'\s+', ' ', m.group(2)).strip()
    return [res.get(addr + 4 * i, '?') for i in range(len(words))]


# ---------------------------------------------------------------- the diagnostic log
class Func:
    def __init__(self, name):
        self.name = name
        self.listings = []      # (label, [ (block, [instr...]) ])
        self.sched = []         # passes: {'coloring': c, 'blocks': {bn: {'dag': {id: info}, 'picks': [...]}}}
        self.color = []         # rounds: {'class': c, 'round': r, 'nodes': [...], 'grow': [...]}
        self.slots = []         # SLOT records
        self.slotcfg = {}       # SLOTCFG: block -> [(successor, [predecessor, ...])] as the delay-slot filler sees them ('B11/0' = empty)


def parse_log(path):
    funcs = {}
    cur = None
    listing = None
    block = None
    sblock = None
    cround = None
    for line in open(path, errors='replace'):
        line = line.rstrip('\n')
        if line.startswith('== '):
            name, label = line[3:].split(' | ', 1)
            if name not in funcs:
                funcs[name] = Func(name)
            cur = funcs[name]
            listing = (label, [])
            cur.listings.append(listing)
            block = None
            continue
        if cur is None:
            continue
        m = re.match(r'B(\d+) w(-?\d+) f([0-9a-f]+) ->(.*)', line)
        if m and listing is not None:
            block = {'n': int(m.group(1)), 'succ': [int(x) for x in m.group(4).split()], 'ins': []}
            listing[1].append(block)
            continue
        m = re.match(r'  @([0-9a-f]+) (\S+) f([0-9a-f]+) u(-?\d+) o(-?\d+)(.*)', line)
        if m and block is not None:
            block['ins'].append({'id': m.group(1), 'op': m.group(2), 'flags': int(m.group(3), 16), 'u': int(m.group(4)),
                                 'off': int(m.group(5)), 'args': m.group(6).split()})
            continue
        if line.startswith('SCHED '):
            m = re.match(r'SCHED coloring (\d+)', line)
            cur.sched.append({'coloring': int(m.group(1)), 'blocks': {}})
            listing = None
            continue
        m = re.match(r'SBLOCK (\d+) cp (\d+)', line)
        if m:
            sblock = {'dag': {}, 'order': [], 'picks': []}
            cur.sched[-1]['blocks'][int(m.group(1))] = sblock
            continue
        m = re.match(r'  d(\d+) @([0-9a-f]+) (\S+) lat (\d+) kind (\d+) h (\d+) L (-?\d+) preds (\d+) ->(.*?)\|(.*)', line)
        if m and sblock is not None:
            sblock['dag'][m.group(2)] = {'op': m.group(3), 'h': int(m.group(6)), 'kind': int(m.group(5)),
                                         'succ': re.findall(r'@([0-9a-f]+):', m.group(9)), 'args': m.group(10).split()}
            sblock['order'].append(m.group(2))
            continue
        m = re.match(r'  t(\d+)( P)? ready(.*) => (@([0-9a-f]+)|none)', line)
        if m and sblock is not None:
            ready = []
            for r in re.finditer(r'@([0-9a-f]+)\(L(-?\d+) u(\d+) h(\d+) k(\d+)(?: p(-?\d+))?\)', m.group(3)):
                ready.append({'id': r.group(1), 'L': int(r.group(2)), 'u': int(r.group(3)), 'h': int(r.group(4)),
                              'k': int(r.group(5)), 'p': int(r.group(6)) if r.group(6) else None})
            waiting = {w.group(1): int(w.group(2)) for w in re.finditer(r'\[@([0-9a-f]+) e(\d+)\]', m.group(3))}
            sblock['picks'].append({'t': int(m.group(1)), 'P': bool(m.group(2)), 'ready': ready, 'waiting': waiting,
                                    'pick': m.group(5)})
            continue
        m = re.match(r'COLOR class (\d+) round (\d+) free ([0-9a-f]+)', line)
        if m:
            cround = {'class': int(m.group(1)), 'round': int(m.group(2)), 'free': int(m.group(3), 16), 'nodes': [],
                      'grow': {}}
            cur.color.append(cround)
            continue
        m = re.match(r'  grow n(\d+) \+r(-?\d+)', line)
        if m and cround is not None:
            cround['grow'].setdefault(int(m.group(1)), []).append(int(m.group(2)))
            continue
        m = re.match(r'  n(\d+) -> r(-?\d+) cost (-?\d+) deg (-?\d+) fl ([0-9a-f]+) var (\S+) def @([0-9a-f]+) '
                     r'avail ([0-9a-f]+) taken(.*)', line)
        if m and cround is not None:
            cround['nodes'].append({'n': int(m.group(1)), 'color': int(m.group(2)), 'var': m.group(6),
                                    'def': m.group(7), 'avail': int(m.group(8), 16),
                                    'taken': [(int(a), int(b)) for a, b in re.findall(r'(-?\d+):n(\d+)', m.group(9))],
                                    'pos': len(cround['nodes'])})
            continue
        if line.startswith('SLOTCFG '):
            p = line.split()
            cur.slotcfg[int(p[1][1:])] = [(x.split('<-')[0], x.split('<-')[1].split(',') if '<-' in x else [])
                                          for x in p[2:]]
            continue
        m = re.match(r'SLOT B(\d+) @([0-9a-f]+) (\S+)(.*)', line)
        if m:
            rec = {'block': int(m.group(1)), 'br': m.group(2), 'op': m.group(3), 'rest': m.group(4).strip()}
            s = re.search(r'slot @([0-9a-f]+) (\S+)', rec['rest'])
            rec['slot'] = s.group(1) if s else None
            rec['slotop'] = s.group(2) if s else None
            rec['copy'] = '(copy)' in rec['rest']
            rec['own'] = '(was before it)' in rec['rest']
            rec['deleted'] = rec['rest'] == 'deleted'
            cur.slots.append(rec)
    return funcs


def reg_operands(args):
    """[(position, class, reg, flags)] of a listing's operands"""
    res = []
    for i, a in enumerate(args):
        m = re.match(r'r(\d+):(-?\d+)/([0-9a-f]+)', a)
        if m:
            res.append((i, int(m.group(1)), int(m.group(2)), int(m.group(3), 16)))
    return res


def rname(cls, r):
    if cls == 0 and 0 <= r < 32:
        return GPR[r]
    if cls == 1:
        return 'f%d' % r
    return 'c%d:%d' % (cls, r)


# ---------------------------------------------------------------- word fields
def fields(w):
    """register fields of a MIPS word: {name: (class, reg)}"""
    op = w >> 26
    rs, rt, rd = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    if op == 0x11:  # COP1
        fmt = rs
        ft, fs, fd = rt, rd, (w >> 6) & 31
        if fmt in (0, 4):   # mfc1/mtc1
            return {'rt': (0, rt), 'fs': (1, fs)}
        return {'ft': (1, ft), 'fs': (1, fs), 'fd': (1, fd)}
    if op in (0x31, 0x39):  # lwc1/swc1
        return {'base': (0, rs), 'ft': (1, rt)}
    if op == 0:
        return {'rs': (0, rs), 'rt': (0, rt), 'rd': (0, rd)}
    return {'rs': (0, rs), 'rt': (0, rt)}


def is_branch(w):
    op = w >> 26
    return op in (1, 4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17) or (op == 0x11 and (w >> 21) & 31 == 8)


def btarget(w, at):
    off = w & 0xFFFF
    off -= 0x10000 if off & 0x8000 else 0
    return at + 4 + 4 * off


def brief(out, full, unit, maxg):
    """--brief: group the findings by root cause (their '-> fix' text with the word offset left out, else the category and the
    explanation's first line), print each group once with the offsets it covers, largest first; the full output to a file"""
    p = os.path.join(R, 'build', 'explain', unit + '.txt')
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, 'w') as f: f.write('\n'.join(full) + '\n')
    groups = {}
    for f in out:
        lines = [l.strip() for l in (f['text'] or '').split('\n') if l.strip()]
        fix = next((l for l in lines if l.startswith('-> fix')), None)
        k = (f['cat'], fix or (lines[0] if lines else ''))
        m = re.match(r'[-+*~]?\s*([0-9a-f]+)\s', f['head'])
        g = groups.setdefault(k, {'n': 0, 'offs': [], 'head': f['head'].split('\n')[0], 'why': ([lines[0]] if lines and lines[0] != fix else []) + ([fix] if fix else [])})
        g['n'] += 1
        if m: g['offs'].append(m.group(1))
    cats = {}
    for f in out: cats[f['cat']] = cats.get(f['cat'], 0) + 1
    print('%d differing words, %d root causes (%s); full per-word output: %s' %
          (len(out), len(groups), ', '.join('%s %d' % kv for kv in sorted(cats.items(), key=lambda kv: -kv[1])), os.path.relpath(p, R)))
    order = sorted(groups.items(), key=lambda kv: -kv[1]['n'])
    for (cat, _), g in order[:maxg]:
        offs = g['offs'][:8] + (['...'] if len(g['offs']) > 8 else [])
        print('[%s] x%d at %s' % (cat, g['n'], ' '.join(offs) or '-'))
        print('   ' + g['head'].strip())
        for l in g['why']: print('      ' + l[:400])
    if len(order) > maxg:
        print('... %d more root causes (%d words): see the file, or --max-groups N' % (len(order) - maxg, sum(g['n'] for _, g in order[maxg:])))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('addr')
    ap.add_argument('--src')
    ap.add_argument('--size', type=lambda x: int(x, 0))
    ap.add_argument('--keep', action='store_true')
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--no-residue', action='store_true', help='the native with residue 0, no exe recording')
    ap.add_argument('--json', help='also write the findings to this file (scripts/explain_all.py)')
    ap.add_argument('--quiet', dest='json_only', action='store_true', help='with --json: print nothing')
    ap.add_argument('--brief', action='store_true', help='one entry per root cause (the same fix over several words once, with '
                    'their offsets), at most --max-groups; the full output goes to build/explain/<unit>.txt')
    ap.add_argument('--max-groups', type=int, default=12)
    a = ap.parse_args()
    if a.json_only:
        sys.stdout = open(os.devnull, 'w')
    try:
        addr = int(a.addr, 16)
    except ValueError:
        die('ADDR must be hex (0x1985d0)')
    size, _ = lookup_size(addr)
    size = a.size or size
    if not size:
        die('size of 0x%x not in docs/PARKED.tsv: give --size' % addr)
    unit = 'fun_%08x' % addr
    src = os.path.abspath(a.src or os.path.join(R, 'nonmatching', unit + '.c'))
    if not os.path.exists(src):
        die('no attempt %s' % src)
    sym = symname(addr)
    work = os.path.join(R, 'build/explain', unit)
    shutil.rmtree(work, ignore_errors=True)
    os.makedirs(work)
    log = os.path.join(work, 'diag.log')
    gap(src, work + '/exe.o', False)
    replayed = False
    rel = os.path.relpath(src, R)
    if not a.no_residue and not rel.startswith('..'):
        # the exe's stack residue, recorded under ptrace and replayed into the native (scripts/ubprobe.py), so the
        # native makes the exe's choices
        import ubprobe as U
        t = tempfile.mkdtemp(prefix='tmp', dir='/tmp')   # mwccgap's temporary-directory name length, as ubprobe
        try:
            argv, env = U.gap_cmd(rel, t + '/result.o')
            seq = U.record(argv, env)
            if seq is not None and os.path.exists(t + '/result.o'):
                argv, env = U.gap_cmd(rel, work + '/native.o', exe=False)
                with open(work + '/residue.seq', 'w') as h:
                    h.write(''.join('%x %x %x\n' % x for x in seq))
                env['MWCCPS2_B119_RESIDUE'] = work + '/residue.seq'
                env['MWCC_DIAG'] = log
                subprocess.run(argv, env=env, capture_output=True, timeout=300)
                replayed = os.path.exists(work + '/native.o')
        finally:
            shutil.rmtree(t, ignore_errors=True)
    if not replayed:
        if os.path.exists(log):
            os.unlink(log)
        gap(src, work + '/native.o', True, log)

    orig = C.original(addr, size)
    while len(orig) > 4 and orig[-4:] == b'\0\0\0\0':
        orig = orig[:-4]
    try:
        new, rel = C.extract(work + '/native.o', sym, size)
        exe, _ = C.extract(work + '/exe.o', sym, size)
    except Exception as e:
        die('symbol %s not found in the object (%s)' % (sym, e))
    print('explain %s (0x%x, %d bytes): %s' % (sym, addr, size, os.path.relpath(src, R)))
    if new != exe:
        print('WARNING: the native object differs from the exe\'s (%s): the decisions below are the native\'s' %
              ('even with the exe\'s residue replayed' if replayed else 'stack residue'))
    elif replayed:
        print('(the exe\'s stack residue replayed into the native: same object as the exe)')
    tw = [struct.unpack_from('<I', orig, i)[0] for i in range(0, len(orig), 4)]
    ow = [struct.unpack_from('<I', new, i)[0] for i in range(0, len(new), 4)]
    tt, ot = disasm(tw, addr), disasm(ow, addr)

    funcs = parse_log(log)
    if sym not in funcs:
        die('function %s not in the diagnostic log (native built without patches/mwcc-diag?)' % sym)
    F = funcs[sym]
    final = F.listings[-1]
    if final[0] != 'Final layout':
        die('no "Final layout" listing: rebuild the native with the current patches/mwcc-diag')
    # final pcode by byte offset (BE_LayoutAndEncode): alignment padding and the like have no pcode
    at = {}
    for b in final[1]:
        for x in b['ins']:
            if not x['op'].startswith('.') and not (x['flags'] & 0x100000):
                at.setdefault(x['off'], (b['n'], x))
    seq = [at.get(4 * k, (None, None)) for k in range(len(ow))]
    nomap = sum(1 for x in seq if x[1] is None)
    if nomap:
        print('note: %d of %d words have no pcode instruction (padding)' % (nomap, len(ow)))
    # the listing just before colouring: virtual registers by instruction id
    precolor = None
    for i, (label, blocks) in enumerate(F.listings):
        if label.startswith('After register coloring'):
            precolor = F.listings[i - 1] if i else None
            break
    vregs = {}
    if precolor:
        for b in precolor[1]:
            for ins in b['ins']:
                vregs[ins['id']] = ins['args']
    nodes = {}   # (class, vreg) -> colouring record
    rounds = {}
    for rd in F.color:
        for n in rd['nodes']:
            nodes[(rd['class'], n['n'])] = (rd, n)
        rounds[rd['class']] = rd

    # ---- alignment
    def mn(t):
        return t.split(' ')[0]
    sm = difflib.SequenceMatcher(None, [mn(x) for x in tt], [mn(x) for x in ot], autojunk=False)
    pairs = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal' or (tag == 'replace' and i2 - i1 == j2 - j1):
            pairs += [(i1 + k, j1 + k) for k in range(i2 - i1)]
        else:
            pairs += [(i, None) for i in range(i1, i2)] + [(None, j) for j in range(j1, j2)]
    if len(tw) != len(ow):
        print('length: target %d words, ours %d' % (len(tw), len(ow)))

    findings = []
    slot_of = {s['slot']: s for s in F.slots if s['slot']}

    def preds_rule(s):
        """the predecessor rule for slot record s: what the filler saw (patches/mwcc-diag 0003)"""
        cfg = F.slotcfg.get(s['block'])
        if not cfg:
            return ''
        tgt, preds = cfg[0]
        empty = [p for p in preds if p.endswith('/0')]
        return (' [the branch target %s has predecessors %s%s: %s]' %
                (tgt, ','.join(preds) or 'none', ' (/0 = an empty block, e.g. the rest of a branch after a call)'
                 if empty else '', 'one, so its first instruction is MOVED into a branch-likely slot' if len(preds) == 1
                 else 'two or more, so its first instruction is COPIED and the branch skips it'))

    def describe_vreg(cls, v):
        rec = nodes.get((cls, v))
        if not rec:
            return 'n%d' % v
        rd, n = rec
        return 'n%d%s' % (v, ' (var %s)' % n['var'] if n['var'] != '-' else (' (temp, def @%s)' % n['def'] if n['def'] != '0' else ' (temp)'))

    def explain_reg(j, field, cls, ours_r, want_r):
        bn, ins = seq[j] if j < len(seq) else (None, None)
        if ins is None:
            return 'reg-nopcode', 'no pcode for this word (padding)'
        out = []
        pre = vregs.get(ins['id'])
        if ins['flags'] & 0x40000000 and ins['id'] in slot_of:
            pass
        if not pre:
            return 'reg-postcolour', ('%s=%s: instruction @%s was made after colouring (peephole/CSE/delay-slot copy), no '
                                      'virtual register' % (field, rname(cls, ours_r), ins['id']))
        # the operand of this class whose final register is ours_r
        fin = reg_operands(ins['args'])
        cand = [(p, c, r, f) for (p, c, r, f) in fin if c == cls and r == ours_r]
        if not cand:
            return 'reg-nopcode', '%s=%s: no operand of @%s holds it' % (field, rname(cls, ours_r), ins['id'])
        p = cand[0][0]
        m = re.match(r'r(\d+):(-?\d+)', pre[p]) if p < len(pre) else None
        if not m:
            return 'reg-nopcode', '%s: operand %d of @%s has no virtual register' % (field, p, ins['id'])
        v = int(m.group(2))
        rec = nodes.get((cls, v))
        if not rec:
            return 'reg-physical', ('%s=%s comes from n%d, a physical register before colouring (an argument/return/call register): '
                    'the target uses %s there, so the value is in another register when the code is selected' %
                    (field, rname(cls, ours_r), v, rname(cls, want_r)))
        rd, n = rec
        out.append('%s: %s got %s (colour order #%d of %d in class %d), target wants %s' %
                   (field, describe_vreg(cls, v), rname(cls, ours_r), n['pos'] + 1, len(rd['nodes']), cls,
                    rname(cls, want_r)))
        cat = 'reg-taken'
        holders = [nb for (c, nb) in n['taken'] if c == want_r]
        free_at = bool(n['avail'] >> want_r & 1)
        if holders:
            hb = holders[0]
            hrec = nodes.get((cls, hb))
            if hrec:
                out.append('   %s was already taken by %s (coloured #%d, before it, and they interfere)' %
                           (rname(cls, want_r), describe_vreg(cls, hb), hrec[1]['pos'] + 1))
                out.append('   -> fix: colour %s before %s, i.e. make it the later-created of the two (the colouring stack '
                           'pops the last pushed first; ties in simplify go by creation number)' %
                           (describe_vreg(cls, v), describe_vreg(cls, hb)))
            else:
                cat = 'reg-physical'
                out.append('   %s is held by n%d (a precoloured/physical register live across it): the target has no '
                           'such overlap there' % (rname(cls, want_r), hb))
        elif free_at:
            cat = 'reg-lowerfree'
            out.append('   %s was free when it was coloured; %s was chosen because it is lower in the allocation order' %
                       (rname(cls, want_r), rname(cls, ours_r)))
            out.append('   -> fix: in the target %s is busy at that point: a node interfering with it is coloured '
                       'earlier there (or it interferes with one more value, e.g. a longer live range)' %
                       rname(cls, ours_r))
        else:
            cat = 'reg-callee-order'
            g = rd['grow'].get(v)
            out.append('   %s was not yet in the class\'s register set%s' %
                       (rname(cls, want_r), ' (this node added %s)' % ', '.join(rname(cls, x) for x in g) if g else ''))
            out.append('   -> fix: the callee-saved registers are handed out in colour order: the node that gets %s '
                       'in the target must be coloured before this one' % rname(cls, want_r))
        return cat, '\n'.join(out)

    def explain_slot(j, ti):
        bn, ins = seq[j]
        if ins is None:
            return None
        recs = [s for s in F.slots if s['slot'] == ins['id']]
        if not recs:
            return None
        s = recs[0]
        cat = 'slot-own'
        kind = 'copied from the branch target block (the branch became branch-likely)' if s['copy'] else \
            'its own block\'s instruction' if s['own'] else 'moved from another block'
        line = 'delay slot of B%d\'s %s: ours %s (%s)%s' % (s['block'], s['op'], ot[j], kind, preds_rule(s))
        if ti is not None:
            line += '; target slot: %s' % tt[ti]
            # where would the target's instruction come from in ours?
            if s['copy'] or not s['own']:
                elsewhere = [k for k in range(len(tt)) if tt[k] == tt[ti] and k != ti]
                if elsewhere:
                    cat = 'slot-copy'
                    line += ('\n   -> the target copied "%s" (it is also at +%x): the branch target block begins with it '
                             'there; make ours begin with that value' % (tt[ti], 4 * elsewhere[0]))
                else:
                    cat = 'slot-move'
                    line += ('\n   -> the target MOVED "%s" into the slot (it is nowhere else): in the target the branch '
                             'goes to a block of its own (reached only by this branch, b198 moves then folds its jump) that '
                             'starts with it, where ours %s. Give that path its own statement: an else branch / a result '
                             'variable set on that path only' % (tt[ti], 'copies from a shared block' if s['copy'] else
                                                                 'moves another instruction'))
            else:
                line += '\n   -> the slot filler took another instruction of the block: compare the block\'s schedule'
        return cat, line

    def explain_order(ti, j):
        """ours has instruction j where the target has a different one: find the scheduler pick"""
        bn, ins = seq[j]
        if ins is None:
            return None
        want = tt[ti]
        # the target's instruction among ours (same text, another position)
        others = [k for k in range(len(ot)) if ot[k] == want and k != j]
        if not others:
            return None
        k = min(others, key=lambda x: abs(x - j))
        bk, other = seq[k] if k < len(seq) else (None, None)
        if not other or bk != bn:
            return 'order-block', '%s is at word %d in ours (another block)' % (want, k)
        for pas in reversed(F.sched):
            sb = pas['blocks'].get(bn)
            if not sb:
                continue
            for pk in sb['picks']:
                ids = {r['id']: r for r in pk['ready']}
                if pk['pick'] == ins['id'] and other['id'] in ids:
                    x, y = ids[ins['id']], ids[other['id']]
                    t = pk['t']
                    if pk['P']:
                        rule = ('register-pressure mode: p %d < %d (lower frees more)' % (x['p'], y['p'])) if x['p'] < y['p'] \
                            else 'register-pressure mode: equal p %d, earlier in the block\'s original order' % x['p']
                    elif (y['L'] > t) and x['L'] <= t:
                        rule = 'ours is on the critical path (latest %d <= t%d)' % (x['L'], t)
                    elif x['u'] != y['u']:
                        rule = 'uncovers %d > %d' % (x['u'], y['u'])
                    elif x['h'] != y['h']:
                        rule = 'height %d > %d' % (x['h'], y['h'])
                    elif pas['coloring'] and x['k'] != y['k']:
                        rule = 'kind %d < %d' % (x['k'], y['k'])
                    else:
                        rule = 'all equal: earlier in the block\'s original order'
                    order = sb['order']
                    fix = ''
                    if 'original order' in rule:
                        fix = ('\n   -> fix: the tie goes to source order: put the C that makes "%s" before the C that makes '
                               '"%s"' % (want, ot[j]))
                    elif 'p ' in rule:
                        fix = ('\n   -> fix: pressure mode picks the instruction that frees the most registers; the target '
                               'issues "%s" first, so at that point it frees more there (a value dying earlier, or one '
                               'live value fewer)' % want)
                    else:
                        fix = '\n   -> fix: the dependence graph differs (height/latency): change what feeds the two'
                    cat = 'sched-tie' if 'original order' in rule else 'sched-pressure' if 'p ' in rule else 'sched-dag'
                    return cat, ('scheduler (pass %s) at t%d picked ours "%s" over "%s" [%s]; values ours %s, target\'s %s%s' %
                            ('before colouring' if pas['coloring'] else 'after colouring', t, ot[j], want, rule,
                             {k2: x[k2] for k2 in 'Luhkp'}, {k2: y[k2] for k2 in 'Luhkp'}, fix))
                if pk['pick'] == ins['id'] and other['id'] in pk['waiting']:
                    return 'sched-notready', ('scheduler at t%d picked "%s"; "%s" was not ready yet (earliest t%d: latency of its input)' %
                            (pk['t'], ot[j], want, pk['waiting'][other['id']]))
        return 'order', 'order: "%s" is at word %d in ours' % (want, k)

    out = []   # findings: {cat, t, o, text, head}

    full = []   # --brief: the full per-word output, written to a file instead of stdout

    def add(cat, head, text):
        out.append({'cat': cat, 'head': head, 'text': text})
        if a.brief and not a.json_only:
            full.append(head)
            full.extend('      ' + l for l in (text or '').split('\n') if l)
        elif not a.json_only:
            print(head)
            for l in (text or '').split('\n'):
                if l:
                    print('      ' + l)

    def regs_of(t):
        return re.findall(r'\b(%s|f\d+)\b' % '|'.join(GPR), t)

    for ti, j in pairs:
        if ti is not None and j is not None:
            same = tw[ti] == ow[j]
            if not same and j in rel:
                m = 0xFC000000 if (tw[ti] >> 26) in (2, 3) else 0xFFFF0000
                same = (tw[ti] & m) == (ow[j] & m)
            if same:
                if a.all and not a.json_only:
                    print('   %4x  %-34s | %s' % (4 * ti, tt[ti], ot[j]))
                continue
            if (ti != j or len(tw) != len(ow)) and is_branch(tw[ti]) and (tw[ti] & 0xFFFF0000) == (ow[j] & 0xFFFF0000):
                if a.all and not a.json_only:
                    print('~  %4x  %-34s | %s   (offset: follows the length difference)' % (4 * ti, tt[ti], ot[j]))
                continue
            head = '*  %4x  %-34s | %s' % (4 * ti, tt[ti], ot[j])
            bn, ins = seq[j] if j < len(seq) else (None, None)
            res = None
            norm = lambda t: re.sub(r'\b(%s|f\d+)\b' % '|'.join(GPR), 'R', t)
            regonly = mn(tt[ti]) == mn(ot[j]) and (tw[ti] >> 26) == (ow[j] >> 26) and norm(tt[ti]) == norm(ot[j])
            if j in rel and mn(tt[ti]) == mn(ot[j]) and (tw[ti] >> 26) == (ow[j] >> 26):
                regonly = True   # a relocated immediate (0 in our object until the link): compare the registers only
            if tt[ti] == ot[j] and ti != j and is_branch(tw[ti]):
                continue         # the same branch target from another position
            if tt[ti] == ot[j]:
                res = ('opcode', 'the same disassembly, another encoding (e.g. move as addu/daddu/or): the operation\'s type '
                       'differs (int vs long/pointer width)')
            elif regonly and sorted(regs_of(tt[ti])) == sorted(regs_of(ot[j])):
                res = ('operand-order', 'the same registers in another order: operand order (group A: swap the operands '
                       'of the C expression, or the compare)')
            if res is None and ins and ins['flags'] & 0x40000000 and not regonly:
                res = explain_slot(j, ti)
            if res is None and regonly:
                ft, fo = fields(tw[ti]), fields(ow[j])
                parts = [explain_reg(j, k, fo[k][0], fo[k][1], ft[k][1]) for k in fo if k in ft and ft[k] != fo[k]]
                if parts:
                    res = (parts[0][0], '\n'.join(p[1] for p in parts))
            if res is None:
                res = explain_order(ti, j)
            if res is None:
                if is_branch(tw[ti]) and is_branch(ow[j]) and mn(tt[ti]).rstrip('l') == mn(ot[j]).rstrip('l'):
                    res = ('branch-likely', '%s where the target has %s: the delay-slot filler %s (b198 copies the target '
                           'block\'s first instruction into a branch-likely slot when that block has two or more '
                           'predecessors, moves it when it has one; group D)' % (mn(ot[j]), mn(tt[ti]), 'copied in the '
                           'target' if mn(tt[ti]).endswith('l') else 'copied in ours'))
                elif mn(tt[ti]) != mn(ot[j]):
                    pair = {mn(tt[ti]), mn(ot[j])}
                    signy = any(pair == set(x) for x in (('slt', 'sltu'), ('slti', 'sltiu'), ('lb', 'lbu'), ('lh', 'lhu'),
                                                          ('sra', 'srl'), ('div', 'divu'), ('mult', 'multu')))
                    res = ('sign' if signy else 'opcode', 'another instruction: %s where the target has %s%s' %
                           (mn(ot[j]), mn(tt[ti]), ' (signedness: group J)' if signy else ''))
                else:
                    res = ('imm', 'same instruction, another immediate/offset')
            add(res[0], head, res[1])
        elif ti is not None:
            head = '-  %4x  %-34s | (missing in ours)' % (4 * ti, tt[ti])
            copied = [k for k in range(len(tw)) if tt[ti] != 'nop' and is_branch(tw[k]) and k + 1 < len(tw) and tt[k + 1] == tt[ti]
                      and btarget(tw[k], addr + 4 * k) == addr + 4 * ti + 4]
            if copied:
                k = copied[0]
                ours = [x for x in F.slots if x['slot'] and not x['copy'] and not x['own'] and x['rest'].split()[1:2] and
                        x['rest'].split()[1] != x['op'] and x['rest'].split()[1].endswith('l')]
                if ours:
                    head += '\n      ours: ' + '; '.join('B%d %s -> %s moved %s%s' % (x['block'], x['op'], x['rest'].split()[1],
                                                                                  x['slotop'], preds_rule(x)) for x in ours)
                add('missing-copied-slot', head,
                    'the target COPIED "%s" into the slot of "%s" at +%x and branches one instruction further, so the block '
                    'keeps its first instruction; ours moves it (the block has a single predecessor in ours: b198 moves when '
                    'the target block has one way in, copies when it has two or more)\n-> fix: give that block a second '
                    'predecessor in the flow graph (another path that reaches the same statement: a shared tail, a '
                    'goto/fall-through into it, a case or an if without else that ends there). In the matched code (2690 units) '
                    'the commonest invisible second predecessor is an EMPTY block falling into it: the rest of a branch whose last '
                    'statement is a call, e.g. `if (c) { f(); }` right before the block (371 of 1726 conditional branch-likely copies, scripts/slotcorpus.py 2026-12-16)' % (tt[ti], tt[k], 4 * k))
            elif tt[ti] == 'nop':
                prev = tt[ti - 1] if ti else ''
                prevprev = tt[ti - 2] if ti > 1 else ''
                load = re.match(r'(l[bhwdq]u?|lwc1|ld[lr]|lw[lr]|mfc1|mult|div|mflo|mfhi)\b', mn(prev))
                if (addr + 4 * ti + 4) % 8 == 0 and not load:
                    add('nop-align', head, 'padding before an 8-aligned address: label alignment (CW aligns a label in a '
                        'loop block, weight >= 8, to 8 bytes): in the target the next instruction starts a block at a label '
                        '(a case/else/loop/goto label), in ours that block is a fall-through without one')
                elif re.match(r'(b|j)', mn(prev)):
                    add('nop-branch', head, 'a branch delay slot nop: the slot filler found nothing in the target (ours '
                        'filled it)')
                elif re.match(r'(b|j)', mn(prevprev)) and prev == 'nop':
                    add('nop-branch', head, 'a nop after a branch\'s nop slot')
                else:
                    add('nop-hazard', head, 'a load-delay/hazard nop: in the target the next instruction depends on "%s"' %
                        prev)
            else:
                add('missing', head, '')
        else:
            add('extra-nop' if ot[j] == 'nop' else 'extra', '+  %4s  %-34s | %s (extra in ours)' % ('', '', ot[j]), '')
    # a missing and an extra word with the same text (registers aside) is one instruction at another position
    def key(h):
        m = re.match(r'[-+]\s+\w*\s+(.*?)\s*\|\s*(.*)', h)
        t = m.group(1) if h.startswith('-') else re.sub(r' \(extra in ours\)$', '', m.group(2))
        return re.sub(r'\b(%s|f\d+)\b' % '|'.join(GPR), 'R', re.sub(r'0x[0-9a-f]+', 'X', t.strip()))
    miss = [f for f in out if f['cat'] in ('missing', 'nop-hazard', 'nop-branch')]
    extra = [f for f in out if f['cat'] in ('extra', 'extra-nop')]
    used = set()
    key2 = lambda h: re.sub(r'-?\b\d+\b', 'N', key(h))   # second pass: immediates aside (relocated %lo/%hi are 0 in ours)
    for kf in (key, key2):
        for f in miss:
            if f['cat'] == 'moved':
                continue
            for g in extra:
                if id(g) in used or kf(f['head']) != kf(g['head']):
                    continue
                used.add(id(g)); f['cat'] = 'moved'; g['cat'] = 'moved-pair'
                f['text'] = ('the same instruction is elsewhere in ours (%s): scheduling order (group E); see the '
                             'neighbouring findings for the scheduler pick' % g['head'].split('|')[-1].strip())
                break
    out[:] = [f for f in out if f['cat'] != 'moved-pair']
    nshown = len(out)
    if a.json:
        import json
        json.dump({'addr': '0x%x' % addr, 'sym': sym, 'size': size, 'src': os.path.relpath(src, R),
                   'replayed': replayed, 'native_is_exe': new == exe, 'words_target': len(tw), 'words_ours': len(ow),
                   'findings': out}, open(a.json, 'w'), indent=1)
    if a.brief and nshown and not a.json_only:
        brief(out, full, unit, a.max_groups)
    if not nshown and not a.json_only:
        print('no differences (the native matches the target)')
    if not a.keep:
        shutil.rmtree(work, ignore_errors=True)
    else:
        print('kept: %s' % os.path.relpath(work, R))


if __name__ == '__main__':
    main()
