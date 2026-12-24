"""Can a function be called with interrupts disabled? Static evidence from the original ELF, for interrupt-guard branch directions
(the library's DI helper 0x116EA0 returns 0 when Status.EIE was already clear, and the function then skips its EI: that direction is
reachable only from an interrupt handler, inside a DI...EI section, or before the first EI at boot).
Checks, over the whole code range (0x100000-0x3D4700, function starts from build/labels.json):
  1. callers: every function that reaches a target by direct calls (jal, and j to a function start).
  2. handlers: the functions registered with AddIntcHandler (syscall 16), AddDmacHandler (18) and the vblank-callback setter 0x102000
     (its argument is passed to AddIntcHandler(2)); everything they reach by direct calls must miss the caller set, and their indirect
     calls (jalr) are listed: those read library-registered tables.
  3. address-taken callers (possible jalr targets: lui/addiu of a function start in code, or a data word equal to one): each site
     that builds the address, followed to its first use (argument of a call, tail call, store): every consumer must be game code,
     not a library function (which could register it as a callback). Heuristic: a use not followed is printed as `untraced`.
  4. DI sections: every function with a `di` instruction or a call to the DI helper; a call into the caller set between its DI
     (the helper call or `di`) and its EI (0x116EF0 or `ei`) or return makes the direction reachable.
Boot: the kernel starts the main thread with Status.EIE set (0x70030C13 in the PCSX2 snapshots), and EIE changes only at `di`/`ei`
and exceptions, so the code before the first scene runs is covered by check 4 (every `di` site is listed there).
Verdict `unreachable` when 2-4 find nothing and nothing is untraced; otherwise `check by hand`, with the findings.
Usage: python3 -I scripts/irqreach.py ADDR [ADDR ...]   (e.g. the 9 libvu0 functions: 0x103418 0x1038A8 ...)"""
import bisect, collections, json, os, re, struct, subprocess, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
if len(sys.argv) < 2 or sys.argv[1].startswith('-'):
    print(__doc__); sys.exit(2)
try: TARGETS = [int(a, 16) for a in sys.argv[1:]]
except ValueError: print(__doc__); sys.exit(2)
CODE = (0x100000, 0x3D4700); DATA = (0x3D4700, 0x405700)
DI_HELPER, EI_HELPER, VSYNC_SET = 0x116EA0, 0x116EF0, 0x102000
dis = subprocess.run([sys.executable, '-I', os.path.join(R, 'scripts/dis.py'), hex(CODE[0]), hex(CODE[1] - CODE[0])],
                     capture_output=True, text=True, cwd=R).stdout
labels = json.load(open(os.path.join(R, 'build/labels.json')))
kind = {int(a, 16): v for a, v in labels.items()}
starts = sorted(kind); startset = set(starts)
names = {}
for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
    m = re.match(r'(\w+) = 0x([0-9A-Fa-f]+);', l)
    if m: names.setdefault(int(m.group(2), 16), m.group(1))
def fn_of(a): return starts[bisect.bisect_right(starts, a) - 1]
def nm(a): return '%s(0x%X)' % (names.get(a, 'FUN_%08x' % a), a)
ins = []
for l in dis.splitlines():
    m = re.match(r'\s+([0-9a-f]+):\s+([0-9a-f]{8})\s+(\S+)\s*(.*)', l)
    if m: ins.append((int(m.group(1), 16), m.group(3), m.group(4)))
calls = collections.defaultdict(set); callers = collections.defaultdict(set); jalr = collections.defaultdict(list)
sysno = {}; built = []          # (insn index, function address built, register)
hi = {}
for i, (a, op, arg) in enumerate(ins):
    f = fn_of(a)
    if op in ('jal', 'j') and arg.startswith('0x'):
        t = int(arg, 16)
        if op == 'jal' or (t in startset and t != f): calls[f].add(t); callers[t].add(f)
    elif op == 'jalr': jalr[f].append(a)
    elif op == 'syscall':
        for b in ins[max(0, i - 2):i]:
            m = re.match(r'v1,(-?\d+)$', b[2]) if b[1] == 'li' else None
            if m: sysno[f] = int(m.group(1))
    m = re.match(r'(\w+),0x([0-9a-f]+)$', arg)
    if op == 'lui' and m: hi[m.group(1)] = (int(m.group(2), 16) << 16, a); continue
    m = re.match(r'(\w+),(\w+),(-?\d+|-?0x[0-9a-f]+)$', arg)
    if op in ('addiu', 'daddiu') and m and m.group(2) in hi and a - hi[m.group(2)][1] < 64:
        v = (hi[m.group(2)][0] + int(m.group(3), 0)) & 0xFFFFFFFF
        if v in startset: built.append((i, v, m.group(1)))
elf = open(os.path.join(R, 'orig/SLPS_256.60'), 'rb').read()
data_refs = collections.defaultdict(list)
for va in range(DATA[0], DATA[1], 4):
    v = struct.unpack_from('<I', elf, 0x100 + va - 0x100000)[0]
    if v in startset: data_refs[v].append(va)
def reach(roots):
    seen = set(roots); w = list(roots)
    while w:
        for c in calls.get(w.pop(), ()):
            if c not in seen: seen.add(c); w.append(c)
    return seen
# 1. the caller set
up = set(TARGETS); w = list(TARGETS)
while w:
    for c in callers[w.pop()]:
        if c not in up: up.add(c); w.append(c)
print('targets: %s' % ', '.join(nm(t) for t in TARGETS))
print('1. callers reaching them by direct calls: %d functions' % (len(up) - len(TARGETS)))
problems, untraced = [], []
# 2. handlers
def arg_at(i, reg):
    """the function address in reg at the call ins[i] (lui/addiu in the 12 instructions before, or the delay slot)"""
    h = None
    for j in range(max(0, i - 12), i + 2):
        a, op, arg = ins[j]
        m = re.match(r'%s,0x([0-9a-f]+)$' % reg, arg)
        if op == 'lui' and m: h = int(m.group(1), 16) << 16
        m = re.match(r'%s,%s,(-?\d+)$' % (reg, reg), arg)
        if op in ('addiu', 'daddiu') and m and h is not None: return (h + int(m.group(1))) & 0xFFFFFFFF
    return None
handlers = {}
reg_fns = {f for f, n in sysno.items() if n in (16, 18)}
for i, (a, op, arg) in enumerate(ins):
    if op != 'jal': continue
    t = int(arg, 16)
    if t in reg_fns:
        h = arg_at(i, 'a1')
        if h is not None: handlers[h] = 'syscall %d at 0x%X' % (sysno[t], a)
        elif fn_of(a) != VSYNC_SET: untraced.append('handler argument of %s at 0x%X' % (nm(t), a))
    elif t == VSYNC_SET:
        h = arg_at(i, 'a0')
        if h is not None: handlers[h] = 'vblank callback (0x102000) at 0x%X' % a
        else: untraced.append('vblank callback argument at 0x%X' % a)
print('2. interrupt handlers: %d' % len(handlers))
for h, how in sorted(handlers.items()):
    r = reach([h]); hit = r & up
    js = ['%s@0x%X' % (nm(f), x) for f in sorted(r) for x in jalr.get(f, ())]
    print('   %s (%s): reaches %d functions, caller set %s; indirect calls %s' % (nm(h), how, len(r), sorted(nm(x) for x in hit) or 'none', ', '.join(js) or 'none'))
    if hit: problems.append('handler %s reaches %s' % (nm(h), ', '.join(nm(x) for x in sorted(hit))))
# 3. address-taken functions of the caller set
ARGS = ('a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3')       # EE ABI: eight argument registers
consumers = collections.Counter()
for i, v, r in built:
    if v not in up: continue
    use = None
    pa, pop, parg = ins[i - 1]
    if pop in ('jal', 'j') and r in ARGS: use = int(parg, 16)
    for j in range(i + 1, min(i + 40, len(ins))) if use is None else ():
        b, op2, arg2 = ins[j]
        if op2 in ('sw', 'sd') and arg2.startswith(r + ','): use = 'store'; break
        if op2 in ('jal', 'j') and r in ARGS and arg2.startswith('0x'):
            if op2 == 'j' and int(arg2, 16) not in startset: break
            use = int(arg2, 16)
            if j + 1 < len(ins) and re.match(r'%s,' % r, ins[j + 1][2]) and ins[j + 1][1] not in ('sw', 'sd'): use = None
            break
        if op2 == 'jalr' and r in ARGS: use = 'jalr'; break
        if op2 == 'move' and arg2.endswith(',' + r): r = arg2.split(',')[0]; continue
        if op2 == 'dsll32' and arg2.endswith(',%s,0x0' % r): r = arg2.split(',')[0]; continue   # zero-extend pair into an argument
        if op2 == 'dsrl32' and arg2 == '%s,%s,0x0' % (r, r): continue
        if re.match(r'%s,' % r, arg2) and op2 not in ('sw', 'sd'): break
    if use is None: untraced.append('%s built at 0x%X in %s' % (nm(v), ins[i][0], nm(fn_of(ins[i][0])))); continue
    if isinstance(use, int):
        consumers['%s [%s]' % (nm(use), kind.get(use, '?'))] += 1
        if kind.get(use) == 'lib': problems.append('%s passed to library function %s at 0x%X' % (nm(v), nm(use), ins[i][0]))
    else: consumers[use] += 1
for v in sorted(set(data_refs) & up):
    if v != 0x100008: untraced.append('%s in data words %s' % (nm(v), ', '.join('0x%X' % x for x in data_refs[v])))
print('3. address-taken functions in the caller set: %d; their addresses go to: %s' % (
    len({v for _, v, _ in built if v in up}), ', '.join('%s x%d' % kv for kv in sorted(consumers.items())) or 'nothing'))
# 4. DI sections
di_fns = {fn_of(a) for a, op, _ in ins if op == 'di'} | set(callers[DI_HELPER])
found = 0
for f in sorted(di_fns - {DI_HELPER}):
    i = bisect.bisect_left(ins, (f,))
    end = starts[bisect.bisect_right(starts, f)] if bisect.bisect_right(starts, f) < len(starts) else CODE[1]
    off = False
    while i < len(ins) and ins[i][0] < end:
        a, op, arg = ins[i]
        if op == 'di' or (op == 'jal' and arg == hex(DI_HELPER)): off = True
        elif op == 'ei' or (op in ('jal', 'j') and arg == hex(EI_HELPER)): off = False
        elif op == 'jr' and arg == 'ra': off = False
        elif off and op in ('jal', 'j') and arg.startswith('0x') and int(arg, 16) in startset:
            hit = reach([int(arg, 16)]) & up
            if hit: found += 1; problems.append('DI section of %s calls %s at 0x%X (reaches %s)' % (nm(f), nm(int(arg, 16)), a, ', '.join(nm(x) for x in sorted(hit))))
        i += 1
print('4. DI sections: %d functions with di or the DI helper; calls into the caller set while disabled: %d' % (len(di_fns) - 1, found))
for p in problems: print('   PROBLEM', p)
for u in untraced: print('   untraced', u)
print('verdict: %s' % ('unreachable' if not problems and not untraced else 'check by hand'))
