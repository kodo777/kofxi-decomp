"""One entry point for the matching loop (so an unattended run needs only `python3 -I scripts/fn.py ...`, make, git add/commit).
  next                      print the first `todo` row of docs/QUEUE.md with disassembly, callers and a C stub hint
  info ADDR                 same for any queue address
  start ADDR [--rodata S E [S E]] create the one-function unit: config/cfiles.tsv row, src/<unit>.c stub, re-split (make split)
  check UNIT                build the unit (gap.sh), link the whole image, `make verify`, objdiff of the unit's function(s)
  done UNIT                 requires a byte-identical image (make verify); marks the queue row `matched`; prints the commit message
  fail UNIT "reason"        moves src/<unit>.c to nonmatching/<unit>.c, drops the unit, re-splits, marks the row `failed`
  draft ADDR                m2c draft (also printed by next/info, unless the row has a nonmatching/ attempt)
  rename ADDR NAME confirmed|likely|guess [--no-split]   symbol + all references (src, calib, queue), then runs `make split` itself
                            (not with --no-split); refuses while a batch is running (except batch.sh's naming step, scripts/naming.py)
  donepending               units `done` marked matched but never committed (interrupted before the commit): batch.sh pre-flight re-checks and commits them
  recover                   drop units whose src was never committed (interrupted run), keeps the attempt in nonmatching/
  skip ADDR "reason" --human  marks a row `skip`: a human decision only (agents and batch.sh never skip; an agent that cannot match a row
                            for a concrete reason the tooling must fix uses `block ADDR "reason"`; without --human it exits 2)
  asm ADDR "reason"         marks a row `asm-only` (nop sled / halt stub with no C equivalent, permanent asm); never picked, no attempts or retries spent
  park ADDR "note" [--keep-note]  marks a row `parked` (stop-loss: failed the batch, Opus and permuter stages; revisit after the struct/naming passes); `parked` lists them; `park-pending` applies the permuter worker's losses
  block ADDR "reason"       marks a row `blocked` (tooling/data layout, not source shape; never picked; listed separately by make status)
  retry ADDR                failed, blocked, parked, deferred or skip row -> `retry`: picked after all `todo` rows; batch.sh runs Opus first (skips Sonnet), then permuter, then parks
  pct ADDR                  best recorded match % of a failed unit (structured: config/queue_pct.tsv, written by `fail`; `fail ... --pct N` overrides the % parsed from the reason)
  gcc ADDR "reason"         marks a row `gcc-unit` (GCC-built code, e.g. contains the div-trap `break 7`); `next` only picks `todo`, so CW batches skip it
  size ADDR                 print the queue size (bytes) of a row
  aliascheck [--fresh]      symbols in calib/symbols.tsv (or D_ labels in src/) inside a struct/array global of include/*.h, with the member form to use;
                            start/check/done refuse while there is one. --fresh: also the struct sizes in calib/symbols.tsv are up to date
  defer ADDR "reason"       parked/failed/retry/blocked row -> `deferred`: given up for now (no tier picks it; make status counts it); `revive ADDR` makes it `parked` again,
                            `retry ADDR` sends it to the retry tier; `deferred` lists them
  peek [--tier retry|todo|parked]  next address a batch would take; parked tier: rows listed in config/parked_order.txt first (file order; with an `only` line, listed rows only), then parked rows by best % (closest first, then smaller), skipping rows
                            already attempted in the current phase (config/parked_phase.txt, attempts in config/parked_attempts.tsv)
  similar ADDR [-n N] [--c K]  matched functions whose target code is most similar (scripts/similar.py), --c K: with the C of the top K
  brief ADDR                the parked tier's prompt context: group cause and techniques (docs/PARKED-GROUPS.md, group from docs/PARKED.tsv /
                            config/parked_groups.tsv) and the row's own notes
  colorsolve ADDR [--src FILE]  register swaps: which value must be created first, or whose use count must change, so the colouring
                            order flips (scripts/colorsolve.py replays the compiler's simplify from the logging native)
  explain ADDR [--full] [--all] [--src FILE]  what the compiler decided (brief: one entry per root cause, per-word output in build/explain/<unit>.txt; --full prints it), word by word, for the working copy (src/<unit>.c after `start`, else the
                            saved attempt in nonmatching/): scripts/explain.py with the logging native (patches/mwcc-diag); a few seconds
  parked-attempt ADDR BEFORE AFTER RESULT   record a parked-tier attempt (batch.sh); parked-phase [new]  print / start the next phase
  inflight save ADDR [TIER] | restore | clear | tier ADDR   every tier: keep the row's queue line and % while an agent works on it
                            (build/inflight.txt); `restore` (batch.sh right after a cut-off item, and pre-flight before requeueing) puts the row back
                            exactly (status, note, %, saved attempt) unless the item matched; a better % recorded before the cut is kept
  requeue ADDR              marks a failed (or blocked, once the blocker is fixed) row `todo` again (note kept, prefixed 'retry:'); `start` then seeds src/ from nonmatching/
Unit name = lower-case function name (fun_00163b80). The unit range is [addr, next 16-aligned function start)."""
import os, csv, glob, json, re, subprocess, sys, time
OFF = 0xFFF00
PY = sys.executable
def sh(cmd, **kw): return subprocess.run(cmd, capture_output=True, text=True, **kw)
def make(*a): return sh(['make', '-s', *a])
def structguard(what):   # refuse while calib/symbols.tsv (or built code's D_ labels) has a symbol inside a struct/array global (config/struct_ranges.tsv)
    r = sh([PY, '-I', 'scripts/structguard.py', '--quiet'])
    if r.returncode: sys.exit(r.stdout.strip() + '\n%s refused: a symbol inside a struct makes splat/objdiff name that address by the alias, so member access no longer diffs clean.'
                              ' Use the member form above, delete the row from calib/symbols.tsv (and its extern), then rerun. (docs/MATCHING-TIPS.md "Struct members, not aliases")' % what)
def batch_running():   # same test as the Makefile guard: build/batch.lock naming a live pid
    try: os.kill(int(open('build/batch.lock').read().split()[0]), 0); return True
    except (OSError, ValueError, IndexError): return False
def rows():
    L = open('docs/QUEUE.md').read().split('\n'); out = []
    for i, l in enumerate(L):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 9 and c[2].startswith('0x'): out.append((i, c))
    return L, out
def setrow(addr, status, note):
    L, R = rows()
    for i, c in R:
        if int(c[2], 16) == addr:
            c[8], c[9] = status, note.replace('|', '/')
            L[i] = '| ' + ' | '.join(c[1:10]) + ' |'; open('docs/QUEUE.md', 'w').write('\n'.join(L)); return
    sys.exit('address not in queue')
def starts():
    lab = json.load(open('build/labels.json')); f = {int(l.split('\t')[0], 0) for l in open('config/false_starts.tsv') if l.strip()} if os.path.exists('config/false_starts.tsv') else set()   # config/false_starts.tsv: Ghidra starts that are mid-function
    return sorted(a for a in (int(k, 16) for k in lab) if a not in f)
def unit_end(a):   # capped at the end of code (0x358400): labels.json also has starts in the data region (0x358350 would otherwise run to 0x358910)
    e = next((s for s in starts() if s > a and s % 16 == 0), 0x358400)
    if e >= 0x358400:   # the last function: its unit ends with its code (16-aligned); the zeros up to 0x358400 (.data alignment) stay an asm piece
        b = open(os.environ.get('ORIG', 'orig/SLPS_256.60'), 'rb').read(); e = 0x358400
        while e > a and b[e - 4 - 0xFFF00:e - 0xFFF00] == bytes(4): e -= 4
        e = (e + 15) & ~15
    return e
def cfile_rows():
    return [r for r in csv.reader(open('config/cfiles.tsv'), delimiter='\t')]
def symname(addr):   # the C symbol of the function: calib/symbols.tsv name, else FUN_<addr> (uname() is the lower-case UNIT name)
    for l in open('calib/symbols.tsv'):
        c = l.split('\t')
        if len(c) > 1 and c[0].strip() and int(c[0], 0) == addr: return c[1]
    return 'FUN_%08x' % addr
def uname(addr):   # existing unit at this address, else the address-based name (a renamed symbol must not change where nonmatching/ attempts live)
    for r in cfile_rows():
        if r and not r[0].startswith('#') and r[0] != 'name' and int(r[1], 0) == addr: return r[0]
    for r in cfile_rows():   # a function inside a multi-function unit (a merged source file, scripts/filemerge.py)
        if r and not r[0].startswith('#') and r[0] != 'name' and int(r[1], 0) < addr < int(r[2], 0): return r[0]
    return 'FUN_%08x' % addr
def info(addr):
    sz = unit_end(addr) - addr
    print('function %s at 0x%x, %d bytes (unit range 0x%x-0x%x)' % (uname(addr), addr, sz, addr, addr + sz))
    L, R = rows()
    for _, c in R:
        if int(c[2], 16) == addr: print('queue:', ' | '.join(c[1:10]))
    print(sh([PY, '-I', 'scripts/dis.py', hex(addr), hex(sz)]).stdout.split('>:\n', 1)[-1])
    # game callers
    import struct
    elf = open(os.environ.get('ORIG', 'orig/SLPS_256.60'), 'rb').read(); callers = []
    for p in range(0x100000, 0x358400, 4):
        w = struct.unpack_from('<I', elf, p - OFF)[0]
        if w >> 26 in (2, 3) and (w & 0x3FFFFFF) << 2 == addr: callers.append(p)
    A = starts(); print('callers:', ', '.join('%s+0x%x' % (uname(max(a for a in A if a <= p)), p - max(a for a in A if a <= p)) for p in callers) or 'none (maybe via function pointer / scene table)')
    r = sh([PY, '-I', 'scripts/similar.py', '--brief', hex(addr), '-n', '3'])   # matched functions with the most similar target code
    if r.returncode == 0 and r.stdout.strip():
        print('similar matched functions (scripts/similar.py: opcode-sequence similarity, >= 0.45 is usually the same helper family; their C in src/ is byte-identical, '
              'a reference for types, idioms and declaration order; `fn.py similar %s --c 2` prints it):\n' % hex(addr) + r.stdout.rstrip())
    att = next((f for f in ('nonmatching/fun_%08x.c' % addr, 'nonmatching/%s.c' % uname(addr).lower()) if os.path.exists(f)), None)
    if att:   # the saved attempt is a better start than m2c, and the draft is the largest part of this output
        print('--- m2c draft skipped: an attempt exists (%s, seeded into src/ by fn.py start); `fn.py draft %s` prints the draft ---' % (att, hex(addr)))
    else:
        d = sh([PY, '-I', 'scripts/draft.py', hex(addr)])
        print('--- m2c draft (a starting point only; it does not match CodeWarrior output as is) ---\n' + (d.stdout or d.stderr).strip() + '\n---')
    print('stub: src/%s.c  #include "symbols.h"   (shared externs live in src/symbols.h; addresses of new names go to calib/symbols.tsv)' % uname(addr).lower())
NEXT_CLAIM = re.compile(r"next step|should be a (?:full|complete) match|CODE MATCHES|code matches|\bunverified\b|\[claimcheck |attempt limit hit", re.I)
def next_step(note):   # the newest part of a queue note names a concrete, untried source change (or an unverified claim): the parked tier takes it first
    n = re.sub(r'^\[explain[^\]]*\]\s*', '', note)[:700]
    if NEXT_CLAIM.search(n): return True
    for m in re.finditer(r'\b(?:Next|Untried)\s*(?:\([^)]*\))?:\s*([^.;]{0,160})', n, re.I):
        t = re.sub(r'^(?:the )?permuter\b[^,]*(?:,|\bor\b)?\s*', '', m.group(1).strip(), flags=re.I)
        if len(t) > 10 and not re.match(r'(?:find|look|see|anything)\b', t, re.I) and re.search(r"['`=*()]|\b(?:as|declare|declared|try|swap|pragma|int|unsigned|short|char|local|order|cast|volatile|before|after)\b", t):
            return True
    return False
def read_pct():
    return {int(l.split('\t')[0], 0): float(l.split('\t')[1]) for l in open('config/queue_pct.tsv').read().split('\n') if l.strip()} if os.path.exists('config/queue_pct.tsv') else {}
def write_pct(P): open('config/queue_pct.tsv', 'w').write(''.join('0x%x\t%s\n' % (a, P[a]) for a in sorted(P)))
def phase_info():   # (phase, mode, start date) from config/parked_phase.txt: `N [manual|auto DATE]`; an old one-number file is manual, dated by git
    t = open('config/parked_phase.txt').read().split() if os.path.exists('config/parked_phase.txt') else ['1']
    mode = t[1] if len(t) > 1 else 'manual'
    date = t[2] if len(t) > 2 else subprocess.run(['git', 'log', '-1', '--format=%cs', '--', 'config/parked_phase.txt'], capture_output=True, text=True).stdout.strip() or '1970-01-01'
    return t[0], mode, date
def parked_phase():   # current parked-tier phase number (config/parked_phase.txt; one Opus attempt per row per phase)
    return phase_info()[0]
SIB_MIN = float(os.environ.get('SIBLING_MIN', 0.45))
def sibling_reopen():   # re-eligibility rule 1 (2026-12-23): {addr: (ref addr, score, match date)} for open rows with a parked attempt older than
    # the match of a function of similar target code (build/similar_open.tsv, score >= SIBLING_MIN): one more attempt per new sibling, since
    # that attempt is then newer than the match. Match dates: the newest `match:` commit naming the address (a merge or rename keeps it).
    last = {}
    for a, ph, d, *_ in parked_attempts(): last[a] = max(last.get(a, ''), d)
    if not last or not os.path.exists('build/similar_open.tsv'): return {}
    md = {}
    for l in subprocess.run(['git', 'log', '--format=%cs %s', '--grep=^match:'], capture_output=True, text=True).stdout.splitlines():
        m = re.search(r'\((0x[0-9A-Fa-f]+)\)', l)
        if m: md.setdefault(int(m.group(1), 16), l[:10])   # newest first: the first one seen is the latest match
    out = {}
    for l in open('build/similar_open.tsv'):
        p_ = l.rstrip('\n').split('\t')
        if len(p_) < 4 or not p_[0].startswith('0x'): continue
        try: a, sc, ref = int(p_[0], 16), float(p_[2]), int(p_[3], 16)
        except ValueError: continue
        if sc >= SIB_MIN and a in last and md.get(ref, '') > last[a] and (a not in out or sc > out[a][1]): out[a] = (ref, sc, md[ref])
    return out
def parked_attempts():   # [(addr, phase, date, before, after, result)] from config/parked_attempts.tsv
    if not os.path.exists('config/parked_attempts.tsv'): return []
    out = []
    for l in open('config/parked_attempts.tsv'):
        p = l.rstrip('\n').split('\t')
        if len(p) >= 6 and p[0].startswith('0x'): out.append((int(p[0], 16), p[1], p[2], p[3], p[4], p[5]))
    return out
def row_group(a):   # cause group letter: config/parked_groups.tsv (hand) over docs/PARKED.tsv (generated)
    for f in ('config/parked_groups.tsv', 'docs/PARKED.tsv'):
        if os.path.exists(f):
            for l in open(f):
                p = l.rstrip('\n').split('\t')
                if len(p) >= 2 and p[0].startswith('0x') and int(p[0], 16) == a:
                    g = p[1] if f.startswith('config') else p[6]
                    if g and g != '-': return g
    return None
def _usage_error(et, ev, tb):   # a mistyped command line (missing/non-numeric argument) prints the usage and exits 2 instead of dumping a traceback; real bugs keep theirs
    if et in (IndexError, ValueError) and tb is not None and tb.tb_next is None:
        sys.stderr.write('usage error: %s: %s\n\n%s\n' % (et.__name__, ev, __doc__)); sys.exit(2)
    sys.__excepthook__(et, ev, tb)
sys.excepthook = _usage_error
if len(sys.argv) < 2 or sys.argv[1] in ('-h', '--help', 'help'): print(__doc__); sys.exit(0)
cmd = sys.argv[1] if len(sys.argv) > 1 else ''
if cmd == 'next':
    L, R = rows()
    c = next((c for _, c in R if c[8] == 'todo'), None) or next((c for _, c in R if c[8] == 'retry'), None)
    if not c: sys.exit('queue empty')
    info(int(c[2], 16))
elif cmd == 'info': info(int(sys.argv[2], 0))
elif cmd == 'peek':
    L, R = rows()
    if '--tier' in sys.argv:    # peek --tier retry : only that status
        t = sys.argv[sys.argv.index('--tier') + 1]
        if t == 'parked':
            P = read_pct(); ph_, mode_, _ = phase_info(); reopen = sibling_reopen()
            done = {a for a, ph, *_ in parked_attempts() if ph == ph_} - set(reopen)   # rule 1: a new matched sibling reopens a row once
            if mode_ == 'auto':   # rule 3: an automatic phase is for rows whose last parked attempt was a gain (and rows never tried, rule 1 rows)
                lastres = {}
                for a, ph, d, b_, af, res in parked_attempts(): lastres[a] = res
                done |= {a for a, r in lastres.items() if r != 'gain' and a not in reopen}
            # register-only rows (docs/PARKED.tsv kind) go to the parked permuter first; Opus gets them once it has run them (build/permuter/parked_tried.tsv)
            kind = {int(l.split('\t')[0], 16): l.split('\t')[4] for l in open('docs/PARKED.tsv') if l.startswith('0x')} if os.path.exists('docs/PARKED.tsv') else {}
            ptried = {int(l.split('\t')[0], 16) for l in open('build/permuter/parked_tried.tsv') if l.strip()} if os.path.exists('build/permuter/parked_tried.tsv') else set()
            # rows waiting in the permuter queue (build/permuter_queue.tsv) or being permuted now (a permuter.py process on build/permuter/<NAME>) wait for it
            inperm = {l.split()[0].upper() for l in open('build/permuter_queue.tsv') if l.strip()} if os.path.exists('build/permuter_queue.tsv') else set()
            for p in glob.glob('/proc/[0-9]*/cmdline'):
                try: inperm.update(x.upper() for x in re.findall(r'build/permuter/(FUN_[0-9a-fA-F]{8})\b', open(p, 'rb').read().decode('latin-1').replace('\0', ' ')))
                except OSError: pass
            # register-only rows at >= 99% get no Opus attempt at all (the colouring tier, scripts/colortier.py, and the permuter take them)
            cand = [c for _, c in R if c[8] == 'parked' and int(c[2], 16) not in done and not (kind.get(int(c[2], 16)) == 'register' and int(c[2], 16) not in ptried)
                    and not (kind.get(int(c[2], 16)) == 'register' and P.get(int(c[2], 16), 0) >= 99)
                    and ('FUN_%08X' % int(c[2], 16)) not in inperm]
            # config/parked_order.txt (optional): listed rows first, in file order (e.g. phase 2: pragma-sweep rows by % after the pragma, then revived rows)
            order = {int(a, 16): i for i, a in enumerate(l.split()[0] for l in open('config/parked_order.txt') if l.startswith('0x'))} if os.path.exists('config/parked_order.txt') else {}   # rank among listed rows (not line number)
            if os.path.exists('config/parked_order.txt') and any(l.strip() == 'only' for l in open('config/parked_order.txt')):
                cand = [c for c in cand if int(c[2], 16) in order]   # `only` line: unlisted rows wait for a later phase (scripts/parked_rescore.py --order)
            # after the listed rows: 0 = the newest note holds a concrete untried next step or an unverified claim (next_step()),
            # 1 = structural rows with a matched function of similar target code (scripts/similar.py score >= 0.45, build/similar_open.tsv),
            # 2 = the rest; by best % within each
            sim = {}
            if os.path.exists('build/similar_open.tsv'):
                for l in open('build/similar_open.tsv'):
                    p_ = l.rstrip('\n').split('\t')
                    if len(p_) > 2 and p_[0].startswith('0x') and p_[1] == '1': sim[int(p_[0], 16)] = float(p_[2])
            def tier(c):
                a_ = int(c[2], 16)
                if next_step(c[9]): return 0
                if kind.get(a_) != 'register' and sim.get(a_, 0) >= 0.45: return 1
                return 2
            cand.sort(key=lambda c: (order.get(int(c[2], 16), len(order)), tier(c), -P.get(int(c[2], 16), -1), int(c[4]) if c[4].isdigit() else 0, int(c[2], 16)))
            c = cand[0] if cand else None
        else: c = next((c for _, c in R if c[8] == ('todo' if t == 'todo' else t)), None)
    else: c = next((c for _, c in R if c[8] == 'todo'), None) or next((c for _, c in R if c[8] == 'retry'), None)   # retry rows come last
    print(c[2] if c else 'none')
elif cmd == 'status':
    L, R = rows(); a = int(sys.argv[2], 0)
    print(next((c[8] for _, c in R if int(c[2], 16) == a), 'unknown'))
elif cmd == 'draft': print(sh([PY, '-I', 'scripts/draft.py', sys.argv[2]]).stdout)
elif cmd == 'start':
    addr = int(sys.argv[2], 0)
    structguard('fn.py %s' % cmd)
    if not any(int(c[2], 16) == addr for _, c in rows()[1]): sys.exit('0x%X is not an address in docs/QUEUE.md (mistyped? e.g. 0xaa00 for 0x14aa00); refusing to create a unit' % addr)
    name = uname(addr).lower(); end = unit_end(addr)
    ro = sys.argv[sys.argv.index('--rodata') + 1:] if '--rodata' in sys.argv else []   # START END pairs, any number
    if any(r[0] == name for r in cfile_rows()): sys.exit('unit exists')
    ok = len(ro) % 2 == 0 and all((0x358400 <= int(ro[i], 0) < int(ro[i + 1], 0) <= 0x4056FF or 0x405700 <= int(ro[i], 0) < int(ro[i + 1], 0) <= 0x1DFBF80) and int(ro[i], 0) % 4 == 0 and int(ro[i + 1], 0) % 4 == 0 for i in range(0, len(ro), 2))   # 4-aligned: no SUBALIGN, pieces aligned by their start (scripts/align_pieces.py)
    if ro and not ok:
        sys.exit('--rodata takes START END pairs: 4-aligned addresses inside 0x358400-0x4056FF (.data/.rodata) or 0x405700-0x1DFBF80 (.bss: statics placed by name, scripts/bssplace.py); omit it for strings (use extern char s_xxxxxx[])')
    if ro:   # ranges below 0x3D4700 are the unit's .data, above it its .rodata; one of each kind per unit, no straddling
        kinds = ['.data' if int(ro[i + 1], 0) <= 0x3D4700 else '.rodata' if int(ro[i], 0) < 0x405700 else '.bss' for i in range(0, len(ro), 2)]
        if any(int(ro[i], 0) < 0x3D4700 < int(ro[i + 1], 0) for i in range(0, len(ro), 2)): sys.exit('a range straddles the .data/.rodata split at 0x3D4700')
        if len(set(kinds)) != len(kinds): sys.exit('at most one .data, one .rodata and one .bss range per unit (one object has one such section)')
    with open('config/cfiles.tsv', 'a') as f: f.write('\t'.join([name, hex(addr), hex(end)] + ro) + '\n')
    p = 'src/%s.c' % name
    nm = 'nonmatching/%s.c' % name
    # 8-aligned library functions inside the unit range (nothing else owns them) are INCLUDE_ASM'd after the function: scripts/inc_asm.py, packed by scripts/packtext.py
    stubs = sh([PY, '-I', 'scripts/inc_asm.py', hex(addr)]); stubs = stubs.stdout.strip() if stubs.returncode == 0 else sys.exit('inc_asm.py failed: ' + stubs.stderr[-400:])
    if not os.path.exists(p) and os.path.exists(nm):   # retry: start from the previous best attempt (minus its NON-MATCHING header line)
        open(p, 'w').write(open(nm).read().split('\n', 1)[1]); print('seeded', p, 'from', nm)
        t = open(p).read()
        if stubs and 'build/asm_inc' not in t: open(p, 'w').write(t.replace('#include "symbols.h"\n', '#include "symbols.h"\n#include "include_asm.h"\n', 1) + '\n/* library functions inside the unit range, not part of the queue: keep these lines */\n' + stubs + '\n')
    if not os.path.exists(p):
        open(p, 'w').write('#include "symbols.h"\n' + ('#include "include_asm.h"\n' if stubs else '') + '\n/* %s 0x%X, %d bytes */\nvoid %s(void)\n{\n}\n' % (symname(addr), addr, end - addr, symname(addr)) + ('\n/* library functions inside the unit range, not part of the queue: keep these lines */\n' + stubs + '\n' if stubs else ''))
    r = make('split'); print(r.stdout[-300:], r.stderr[-600:]); print('unit', name, 'created:', p)
elif cmd == 'check':
    u = sys.argv[2]
    structguard('fn.py %s' % cmd)
    if not any(r[0] == u for r in cfile_rows()):   # no unit: the image holds the original asm there and build/src/<u>.c.o (if any)
        sys.exit('%s is not a unit in config/cfiles.tsv: nothing of it is compiled or linked (a deferred/parked attempt lives in '
                 'nonmatching/; fn.py start ADDR first). Refusing to compare.' % u)   # is stale: 0x1775A0's false 100%, 2026-12-24
    if not os.path.exists('build/split.stamp') or max(os.path.getmtime(f) for f in ('config/cfiles.tsv', 'calib/symbols.tsv')) > os.path.getmtime('build/split.stamp'):
        r = make('split'); 
        if r.returncode: print(r.stdout[-800:], r.stderr[-800:]); sys.exit('split failed')
    r = make('all')
    if r.returncode: print('BUILD FAILED\n' + '\n'.join(x for x in (r.stdout + r.stderr).split('\n') if 'MWCIncludes' not in x and 'Usage Warning' not in x and not x.startswith('Traceback') and not x.startswith('  File') and not x.startswith('    '))[-1800:]); sys.exit(1)
    v = sh(['make', '-s', 'verify']); print(v.stdout.strip().split('\n')[-1])
    r = sh([PY, '-I', 'scripts/gen_target_objs.py']); 
    if r.returncode: print(r.stdout[-600:], r.stderr[-600:])
    d = sh(['tools/bin/objdiff-cli', 'diff', '-1', 'build/target/%s.o' % u, '-2', 'build/src/%s.c.o' % u, '-o', '-', '--format', 'json'])
    if d.returncode: print(d.stderr[-800:]); sys.exit(1)
    j = json.loads(d.stdout); L = {s['name']: s for s in j['left']['symbols'] if s.get('kind') == 'SYMBOL_FUNCTION'}; Rt = {s['name']: s for s in j['right']['symbols'] if s.get('kind') == 'SYMBOL_FUNCTION'}
    # score from the linked image first (as progress.py does): a function whose bytes in build/slps.bin equal the original is 100%,
    # whatever objdiff says about symbol names (an anonymous `@6` string label vs the target's s_xxxxxx) or offsets inside a
    # multi-function object (a merged file, docs/FILE-SPLITS.md); objdiff's own % and diff lines are shown only for real differences
    SA = {m.group(1): int(m.group(2), 16) for m in (re.match(r'(\w+) = (0x[0-9A-Fa-f]+);', l) for l in open('config/symbol_addrs.txt')) if m}
    img = open('build/slps.bin', 'rb').read() if os.path.exists('build/slps.bin') else b''; org = open(os.environ.get('ORIG', 'orig/SLPS_256.60'), 'rb').read()
    # the image comparison counts only for bytes the unit's own C object provides (build/slps.map): elsewhere the image holds the
    # original's asm and is identical by construction
    own = []
    for l in open('build/slps.map') if os.path.exists('build/slps.map') else ():
        m = re.match(r'^ \.text\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+build/src/%s\.c\.o$' % re.escape(u), l.rstrip())
        if m: own.append((int(m.group(1), 16), int(m.group(1), 16) + int(m.group(2), 16)))
    def img_same(n, size):
        a = SA.get(n, int(n[4:], 16) if re.match(r'FUN_[0-9a-fA-F]{8}$', n) else None)
        if a is None or not size or not any(lo <= a and a + int(size) <= hi for lo, hi in own): return False
        return img[a - 0xFFF00:a - 0xFFF00 + int(size)] == org[a - 0xFFF00:a - 0xFFF00 + int(size)]
    pcts = []   # per function of the unit, for the batch item's progress record (scripts/turnguard.py)
    for n, s in L.items():
        m = Rt.get(n, {}).get('match_percent')
        pcts.append(100.0 if m is not None and img_same(n, s.get('size')) else float(s.get('match_percent', 0) or 0) if m is not None else 0.0)
        if m is not None and img_same(n, s.get('size')):
            note = '' if s.get('match_percent') == 100.0 else '; objdiff %.1f%% from symbol names/offsets only' % s.get('match_percent', 0)
            print('%-18s match 100.0%%  (target %s bytes, ours %s bytes; image bytes identical%s)' % (n, s.get('size'), Rt.get(n, {}).get('size'), note)); continue
        print('%-18s match %s%%  (target %s bytes, ours %s bytes)' % (n, '%.1f' % s.get('match_percent', 0) if m is not None else 'MISSING in C', s.get('size'), Rt.get(n, {}).get('size')))
        if m == 100.0 and s.get('match_percent') == 100.0: continue
        li, ri = s.get('instructions', []), Rt.get(n, {}).get('instructions', [])
        fmt = lambda i: ('%s %s' % (i.get('instruction', {}).get('formatted', '-'), ('[' + i.get('diff_kind', '') + ']') if i.get('diff_kind') else '')).strip()
        for k in range(max(len(li), len(ri))):
            a = fmt(li[k]) if k < len(li) else ''; b = fmt(ri[k]) if k < len(ri) else ''
            if a != b or 'DIFF' in a + b: print('  %3d  target: %-34s ours: %s' % (k, a, b))
    if os.environ.get('KOFXI_ITEM') and pcts:   # a batch item: the hard stop counts tool calls since the last better check
        os.makedirs('build/turnguard', exist_ok=True)
        with open('build/turnguard/progress.tsv', 'a') as f: f.write('%s\t%.2f\t%d\n' % (u, sum(pcts) / len(pcts), v.returncode == 0))
    sys.exit(0 if v.returncode == 0 else 2)
elif cmd == 'done':
    structguard('fn.py done')
    u = sys.argv[2]
    v = sh(['make', '-s', 'verify'])
    if v.returncode: sys.exit('make verify FAILED: image is not byte-identical, not marking matched\n' + v.stdout[-300:])
    row = next((r for r in cfile_rows() if r[0] == u), None)
    if row is None: sys.exit('%s is not a unit in config/cfiles.tsv: not marking matched' % u)
    addr = int(row[1], 0); uend = int(row[2], 0)
    # every byte of the unit's range must come from its own C object (build/slps.map; linker fill between its functions aside), and
    # the queue function must not be INCLUDE_ASM: otherwise make verify compares the original's asm with itself
    cov = []
    for l in open('build/slps.map'):
        m = re.match(r'^ (?:\.text\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+build/src/%s\.c\.o|\*fill\*\s+0x([0-9a-f]+)\s+0x([0-9a-f]+))' % re.escape(u), l)
        if m: lo = int(m.group(1) or m.group(3), 16); cov.append((lo, lo + int(m.group(2) or m.group(4), 16)))
    cov.sort(); p_ = addr
    for lo, hi in cov:
        if lo <= p_ < hi: p_ = hi
    t_ = open('src/%s.c' % u).read() if os.path.exists('src/%s.c' % u) else ''
    if p_ < uend or re.search(r'INCLUDE_ASM\(\s*"[^"]*"\s*,\s*%s\s*\)' % re.escape(symname(addr)), t_):
        sys.exit('%s: 0x%X-0x%X is not all compiled from src/%s.c (first byte not from it: 0x%X), or the function is INCLUDE_ASM: not marking matched'
                 % (u, addr, uend, u, p_))
    pr = sh([PY, '-I', 'scripts/progress.py']); print(pr.stdout.strip().split('\n')[0])
    if os.path.exists('nonmatching/%s.c' % u):   # a retry matched: drop the stale attempt (staged deletion goes into the match commit)
        if sh(['git', 'rm', '-q', '-f', 'nonmatching/%s.c' % u]).returncode: os.remove('nonmatching/%s.c' % u)
    setrow(addr, 'matched', 'src/%s.c' % u); print('queue updated; commit: match: %s (0x%X)' % (uname(addr), addr))
elif cmd == 'fail':
    u, why = sys.argv[2], sys.argv[3]
    row = next(r for r in cfile_rows() if r[0] == u); addr = int(row[1], 0)
    os.makedirs('nonmatching', exist_ok=True)
    pct = lambda t: float(m.group(1)) if (m := re.search(r'(\d+(?:\.\d+)?)%', t)) else 0.0
    nm = 'nonmatching/%s.c' % u
    if os.path.exists(nm) and pct(open(nm).readline()) > pct(why):   # a retry that ended worse must not replace the better saved attempt
        print('kept the better attempt already in', nm)
    else:
        open(nm, 'w').write('/* NON-MATCHING best attempt: %s */\n' % why.replace('*/', '* /') + open('src/%s.c' % u).read())
    sh(['git', 'reset', '-q', '--', nm])   # `done` may have staged its deletion (git rm) before an interruption: the attempt is tracked bookkeeping again
    os.remove('src/%s.c' % u)
    keep = ''.join('\t'.join(r) + '\n' for r in cfile_rows() if r[0] != u)   # read BEFORE truncating the file
    if keep.count('\n') < 5: sys.exit('refusing to write an almost empty cfiles.tsv')
    open('config/cfiles.tsv', 'w').write(keep)
    r = make('split'); print(r.stderr[-400:])
    r = make('all'); print(r.stderr[-400:]); print(sh(['make', '-s', 'verify']).stdout.strip().split('\n')[-1])
    # structured best match %: config/queue_pct.tsv (addr, pct); batch.sh routes on `fn.py pct`, never on the note text. --pct N overrides the first N% found in the reason
    pv = float(sys.argv[sys.argv.index('--pct') + 1]) if '--pct' in sys.argv else pct(why)
    P = read_pct(); P[addr] = max(P.get(addr, 0.0), pv); write_pct(P)
    setrow(addr, 'failed', why); print('unit dropped; best attempt kept in nonmatching/%s.c' % u)
elif cmd == 'rename':
    # rename ADDR NEWNAME CONFIDENCE : calib/symbols.tsv (addr, name, confidence), every reference in src/, nonmatching/, calib/, port/, docs/QUEUE.md,
    # config/funcs_exclude.txt, config/native_fightpath.txt
    # batch.sh's own naming step (scripts/naming.py apply, KOFXI_NAMING_APPLY=1 on its command line; agents cannot set it) may rename
    if batch_running() and os.environ.get('KOFXI_NAMING_APPLY') != '1': sys.exit('a batch is running (build/batch.lock); rename rewrites src/, calib/ and re-splits, refusing')
    nosplit = '--no-split' in sys.argv; sys.argv = [x for x in sys.argv if x != '--no-split']   # the caller runs make split once (naming.py apply)
    addr, new, conf = int(sys.argv[2], 0), sys.argv[3], sys.argv[4]
    if conf not in ('confirmed', 'likely', 'guess'): sys.exit('confidence must be confirmed|likely|guess')
    if not re.match(r'^[A-Za-z_]\w*$', new): sys.exit('bad identifier')
    L = [l.split('\t') for l in open('calib/symbols.tsv').read().split('\n') if l.strip()]
    old = None
    for r in L:
        if int(r[0], 0) == addr: old = r[1]; r[1:3] = [new, conf]   # keeps a global's size column
    if old is None: old = 'FUN_%08x' % addr; L.append([hex(addr), new, conf])
    open('calib/symbols.tsv', 'w').write(''.join('\t'.join(r) + '\n' for r in L))
    import glob
    files = glob.glob('src/*.c') + glob.glob('src/*.h') + glob.glob('include/*.h') + glob.glob('nonmatching/*.c') + glob.glob('calib/*.c') + glob.glob('calib/gap/*.c') + glob.glob('calib/gap/*.h') + glob.glob('port/**/*.[ch]', recursive=True)   # port/include/port_protos.h names game functions too
    for f in files:
        t = open(f).read(); u = re.sub(r'\b%s\b' % re.escape(old), new, t)
        if u != t: open(f, 'w').write(u)
    q = open('docs/QUEUE.md').read(); open('docs/QUEUE.md', 'w').write(re.sub(r'(\| 0x%x \| )%s( \|)' % (addr, re.escape(old)), r'\g<1>%s\2' % new, q))
    # config/funcs_exclude.txt names functions kept out of include/funcs.h (scripts/funcs.py): a stale name there would let funcs.py add it back
    if os.path.exists('config/funcs_exclude.txt'):
        x = open('config/funcs_exclude.txt').read(); y = re.sub(r'(?m)^%s\b' % re.escape(old), new, x)
        if y != x: open('config/funcs_exclude.txt', 'w').write(y)
    # config/native_fightpath.txt names the functions native-fight probes (scripts/probegen.py): a stale name fails the probe build,
    # and with it every native-fight gate (permclean, struct; all ten permclean items of 2027-01-01 after three naming renames)
    if os.path.exists('config/native_fightpath.txt'):
        x = open('config/native_fightpath.txt').read(); y = re.sub(r'(?m)^%s$' % re.escape(old), new, x)
        if y != x: open('config/native_fightpath.txt', 'w').write(y)
    # rename history for text written against old names (permuter results: scripts/permport.py); calib/ is committed with the rename
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import renamelog; renamelog.append('sym', old, new, 'fn.py rename 0x%x' % addr)
    print('renamed %s -> %s (%s)' % (old, new, conf))
    if nosplit: sys.exit(0)
    r = make('split'); w = len(re.findall(r'(?m)^(?:Range check triggered|.*warning)', r.stdout + r.stderr))
    print('make split: rc %d, %d warning(s)' % (r.returncode, w))
    if r.returncode: sys.exit(r.stderr[-400:])
elif cmd == 'donepending':   # units whose src/<unit>.c was never committed but whose row is already `matched` (fn.py done passed, cut off before the commit)
    st = {uname(int(c[2], 16)).lower(): c[8] for _, c in rows()[1]}
    for r in cfile_rows():
        if r and not r[0].startswith('#') and r[0] != 'name' and st.get(r[0]) == 'matched' and sh(['git', 'status', '--porcelain', '--', 'src/%s.c' % r[0]]).stdout.startswith('??'): print(r[0], r[1])
elif cmd == 'recover':
    # after an interrupted run: every unit whose src/<unit>.c was never committed is moved to nonmatching/ and dropped (master must build)
    bad = [r[0] for r in cfile_rows() if r and not r[0].startswith('#') and r[0] != 'name' and sh(['git', 'status', '--porcelain', '--', 'src/%s.c' % r[0]]).stdout.startswith('??')]
    for u in bad: print(sh([PY, '-I', 'scripts/fn.py', 'fail', u, 'interrupted run, never verified']).stdout.strip())
    print('recovered %d unit(s)' % len(bad))
elif cmd == 'skip':     # skip ADDR "reason" --human : human-only, so an agent cannot drop a row from the queue without a stated blocker
    a_ = [x for x in sys.argv[2:] if x != '--human']
    if '--human' not in sys.argv:
        print('fn.py skip is for a human only (--human). An agent does not skip: if the row cannot be matched from C for a concrete reason the tooling'
              ' must fix (asm-only construct, several functions in one row, data not code), run `fn.py block ADDR "reason"`; otherwise attempt it'
              ' and `fn.py fail` with the best %.', file=sys.stderr); sys.exit(2)
    if len(a_) != 2: print('usage: fn.py skip ADDR "reason" --human', file=sys.stderr); sys.exit(2)
    setrow(int(a_[0], 0), 'skip', a_[1])
elif cmd == 'asm':
    a = int(sys.argv[2], 0); c = next((c for _, c in rows()[1] if int(c[2], 16) == a), None)
    if c is None or c[8] == 'matched': sys.exit('0x%X is not in the queue or already matched' % a)
    setrow(a, 'asm-only', sys.argv[3])
elif cmd == 'park':     # park ADDR "note" [--keep-note] : stop-loss after the batch/Opus/permuter stages; revisit after the struct and naming passes
    a = int(sys.argv[2], 0); c = next((c for _, c in rows()[1] if int(c[2], 16) == a), None)
    if c is None or c[8] == 'matched': sys.exit('0x%X is not in the queue or already matched' % a)
    old = c[9]   # --keep-note keeps the old note on every row, an already parked one too (it was dropped there before 2026-12-18)
    sep = ' / ' if c[8] == 'parked' else ' | batch note: '   # setrow writes every '|' as '/' (the cell separator)
    setrow(a, 'parked', (sys.argv[3] if len(sys.argv) > 3 and sys.argv[3] != '--keep-note' else 'stop-loss') + (sep + old if '--keep-note' in sys.argv and old else ''))
elif cmd == 'block':    # block ADDR "reason" : blocked by tooling/data layout, not by source shape; never picked, shown separately in make status
    a = int(sys.argv[2], 0); c = next((c for _, c in rows()[1] if int(c[2], 16) == a), None)
    if c is None or c[8] == 'matched': sys.exit('0x%X is not in the queue or already matched' % a)
    setrow(a, 'blocked', sys.argv[3] + (' | was %s: %s' % (c[8], c[9]) if c[9] and c[8] != 'blocked' and '--keep-note' in sys.argv else ''))
elif cmd == 'retry':    # retry ADDR : failed/blocked/parked row -> `retry`: picked after every `todo`, Opus first (batch.sh), permuter if batch.sh perm_ok (>= 95%, register-only or <= 4 non-register words), then park
    a = int(sys.argv[2], 0); c = next((c for _, c in rows()[1] if int(c[2], 16) == a), None)
    if c is None or c[8] not in ('failed', 'blocked', 'parked', 'deferred', 'skip'): sys.exit('0x%X is not a failed, blocked, parked, deferred or skip row' % a)
    setrow(a, 'retry', 'retry (Opus first): ' + c[9]); print('retry 0x%X' % a)
elif cmd == 'pct':      # pct ADDR : best recorded match % (config/queue_pct.tsv, set by `fail`); empty if none
    a = int(sys.argv[2], 0); P = read_pct()
    if a in P: print('%g' % P[a])
elif cmd == 'interrupted':   # interrupted : addresses of failed rows whose note is the recover marker (usage limit/timeout, not a real failure)
    for _, c in rows()[1]:
        if c[8] == 'failed' and c[9].startswith('interrupted run, never verified'): print(c[2])
elif cmd == 'parked':   # parked : list parked rows (for the weekly report)
    P = [c for _, c in rows()[1] if c[8] == 'parked']
    print('%d parked' % len(P))
    for c in P: print('0x%s %-14s %4sB  %s' % (c[2][2:], c[3], c[4], c[9]))
elif cmd == 'park-pending':   # apply build/park_pending.tsv (permuter worker: ended without a score-0 candidate); run while no batch is running
    f = 'build/park_pending.tsv'
    if os.path.exists(f):
        for l in open(f).read().splitlines():
            a, n = l.split('\t', 1)
            if sh([PY, '-I', 'scripts/fn.py', 'status', a]).stdout.strip() == 'failed': sh([PY, '-I', 'scripts/fn.py', 'park', a, n, '--keep-note'])
        os.remove(f)
elif cmd == 'gcc':
    a = int(sys.argv[2], 0); c = next((c for _, c in rows()[1] if int(c[2], 16) == a), None)
    if c is None or c[8] == 'matched': sys.exit('0x%X is not in the queue or already matched' % a)
    setrow(a, 'gcc-unit', sys.argv[3] + ('' if c[8] == 'gcc-unit' or not c[9] else ' | was %s: %s' % (c[8], c[9]) ))
elif cmd == 'defer':    # defer ADDR "reason" : given up for now; out of every tier, counted by make status, revivable
    a = int(sys.argv[2], 0); c = next((c for _, c in rows()[1] if int(c[2], 16) == a), None)
    if c is None or c[8] not in ('parked', 'failed', 'retry', 'blocked'): sys.exit('0x%X is not a parked, failed, retry or blocked row' % a)
    setrow(a, 'deferred', 'deferred: %s / was %s: %s' % (sys.argv[3], c[8], c[9])); print('deferred 0x%X' % a)
elif cmd == 'revive':   # revive ADDR : deferred -> parked (the parked tier can pick it again in its next phase)
    a = int(sys.argv[2], 0); c = next((c for _, c in rows()[1] if int(c[2], 16) == a), None)
    if c is None or c[8] != 'deferred': sys.exit('0x%X is not a deferred row' % a)
    setrow(a, 'parked', 'revived: ' + c[9]); print('revived 0x%X (parked)' % a)
elif cmd == 'deferred':
    D = [c for _, c in rows()[1] if c[8] == 'deferred']; print('%d deferred' % len(D))
    for c in D: print('0x%s %-14s %4sB  %s' % (c[2][2:], c[3], c[4], c[9]))
elif cmd == 'explain':   # explain ADDR [--full] [--all] [--src FILE] : scripts/explain.py on the working copy (agents may run fn.py only)
    a = int(sys.argv[2], 0); c = next((c for _, c in rows()[1] if int(c[2], 16) == a), None)
    if c is None: sys.exit('0x%X is not in the queue' % a)
    ex = sys.argv[3:]
    # brief by default (one entry per root cause, the per-word output in build/explain/<unit>.txt); --full or --all: every word
    if '--full' in ex: ex.remove('--full')
    elif '--all' not in ex and '--brief' not in ex: ex.append('--brief')
    if '--src' not in ex:
        u = uname(a)
        src = next((f for f in ('src/%s.c' % u, 'src/%s.c' % u.lower(), 'nonmatching/fun_%08x.c' % a, 'nonmatching/%s.c' % u.lower())
                    if os.path.exists(f)), None)
        if src is None: sys.exit('0x%X: no src/ or nonmatching/ attempt (fn.py start first)' % a)
        ex += ['--src', src]
    sys.exit(subprocess.run([PY, '-I', 'scripts/explain.py', '0x%x' % a, '--size', c[4]] + ex).returncode)
elif cmd == 'colorsolve':   # colorsolve ADDR [--src FILE] : scripts/colorsolve.py on the working copy
    a = int(sys.argv[2], 0); ex = sys.argv[3:]
    if '--src' not in ex:
        u = uname(a)
        src = next((f for f in ('src/%s.c' % u, 'src/%s.c' % u.lower(), 'nonmatching/fun_%08x.c' % a, 'nonmatching/%s.c' % u.lower())
                    if os.path.exists(f)), None)
        if src is None: sys.exit('0x%X: no src/ or nonmatching/ attempt (fn.py start first)' % a)
        ex += ['--src', src]
    sys.exit(subprocess.run([PY, '-I', 'scripts/colorsolve.py', '0x%x' % a] + ex).returncode)
elif cmd == 'brief':    # brief ADDR : parked-tier prompt context (group notes + the row's notes)
    a = int(sys.argv[2], 0); c = next((c for _, c in rows()[1] if int(c[2], 16) == a), None)
    if c is None: sys.exit('0x%X is not in the queue' % a)
    g = row_group(a); sec = ''
    if g and os.path.exists('docs/PARKED-GROUPS.md'):
        t = open('docs/PARKED-GROUPS.md').read(); m = re.search(r'(?ms)^## %s\b.*?(?=^## |\Z)' % re.escape(g), t)
        if m: sec = m.group(0).strip()
    P = read_pct(); prior = [x for x in parked_attempts() if x[0] == a]
    print('Parked row 0x%X (best %s%%, group %s). Earlier attempts are summarised in its queue note and the header of nonmatching/%s.c (fn.py start seeds src/ from it).'
          % (a, P.get(a, '?'), g or 'unknown', uname(a).lower()))
    if prior: print('Parked-tier attempts so far: ' + '; '.join('phase %s %s %s->%s' % (x[1], x[5], x[3], x[4]) for x in prior))
    print('Queue note: ' + c[9])
    m_ = re.search(r'CODE MATCHES|code matches|should be a (?:full|complete) match|should (?:now )?match|\bunverified\b', c[9])
    if m_: print('UNVERIFIED CLAIM: the note says "%s". Treat it as unverified until `fn.py check` prints MATCH: build the saved attempt first '
                 '(fn.py start seeds it), compare word by word, and do not trust a claim that only reloc names differ (0x13A500 2026-12-18: '
                 'its "CODE MATCHES" hid a wrong data table and three rotated registers).' % m_.group(0))
    if os.path.exists('config/parked_order.txt'):   # this phase's reason for picking the row (scripts/parked_rescore.py --order)
        o = next((l.rstrip('\n').split('\t') for l in open('config/parked_order.txt') if l.startswith('0x') and int(l.split()[0], 16) == a), None)
        if o and len(o) > 3: print('Why this row now: ' + o[3])
    print(sec or 'No group notes; see docs/MWCC-LEARNINGS.md for the difference kind you see (and grep docs/MATCHING-TIPS.md for evidence).')
    if os.path.exists('config/parked_diag.tsv'):   # scripts/explain_all.py: what the compiler decided, word by word
        d = next((l.rstrip('\n').split('\t') for l in open('config/parked_diag.tsv') if l.startswith('0x') and int(l.split('\t')[0], 16) == a), None)
        if d and len(d) > 4 and d[3] != 'error':
            print('Compiler diagnosis (scripts/explain.py on the saved attempt; run `python3 -I scripts/fn.py explain 0x%x` after each change: '
                  'it compiles src/ with the logging native and explains every differing word, in seconds)%s: findings %s. %s'
                  % (a, ' [EASY: few explained differences]' if d[2] == 'easy' else ' [register-only, few words]' if d[2] == 'swap' else '', d[3],
                     d[4].replace(' || ', ' | ')))
            if len(d) > 5 and d[5] not in ('-', '', 'no single-pair solution'):
                print('Colouring solver (scripts/colorsolve.py replays the compiler\'s simplify exactly; `python3 -I scripts/fn.py colorsolve 0x%x` '
                      'for the details on your copy): %s. Values are numbered user variables first (declaration order), then compiler '
                      'temporaries (@NN); among values that leave simplify together the later-numbered is coloured first.' % (a, d[5]))
    r = sh([PY, '-I', 'scripts/similar.py', '--prompt', hex(a), '--c', '2', '--max-chars', '4000'])   # the C of the most similar matched functions
    if r.returncode == 0 and r.stdout.strip(): print(r.stdout.rstrip())
elif cmd == 'similar':   # similar ADDR [similar.py options] : matched functions with the most similar target code (scripts/similar.py)
    int(sys.argv[2], 0)   # a missing / non-numeric ADDR is a usage error (exit 2)
    sys.exit(subprocess.run([PY, '-I', 'scripts/similar.py'] + sys.argv[2:]).returncode)
elif cmd == 'parked-attempt':   # parked-attempt ADDR BEFORE AFTER RESULT : record one parked-tier attempt in the current phase
    a = int(sys.argv[2], 0); new = not os.path.exists('config/parked_attempts.tsv')
    with open('config/parked_attempts.tsv', 'a') as f:
        if new: f.write('# parked-tier attempts (batch.sh --tier parked): addr, phase, date, best % before, after, result\n')
        f.write('0x%x\t%s\t%s\t%s\t%s\t%s\n' % (a, parked_phase(), __import__('datetime').date.today().isoformat(), sys.argv[3] or '-', sys.argv[4] or '-', sys.argv[5]))
elif cmd == 'parked-phase':   # parked-phase [new] : print the current phase / start the next one (every parked row gets one more attempt)
    if sys.argv[2:3] == ['new']:   # read before opening for write: open(..., 'w') truncates, and the old one-liner then read an empty file
        nxt = int(parked_phase()) + 1; open('config/parked_phase.txt', 'w').write('%d manual %s\n' % (nxt, __import__('datetime').date.today().isoformat()))
    elif sys.argv[2:3] == ['auto']:   # parked-phase auto [DAYS] : rule 3 (overnight.sh, every tier empty): a new `auto` phase if the current one is
        # at least DAYS (PARKED_PHASE_DAYS, 7) old; it reopens only rows whose last parked attempt was a gain. Exit 1 (file unchanged) if too young.
        import datetime as dt_
        days = int(sys.argv[3]) if len(sys.argv) > 3 else int(os.environ.get('PARKED_PHASE_DAYS', 7)); ph_, mode_, d_ = phase_info()
        age = (dt_.date.today() - dt_.date.fromisoformat(d_)).days
        if age < days: print('phase %s is %d day(s) old (< %d): no automatic phase' % (ph_, age, days)); sys.exit(1)
        open('config/parked_phase.txt', 'w').write('%d auto %s\n' % (int(ph_) + 1, dt_.date.today().isoformat()))
    print(parked_phase())
elif cmd == 'reopen':   # reopen [--apply] : rule 1 rows (a matched sibling >= SIBLING_MIN newer than the last parked attempt); --apply revives the
    # deferred ones (batch.sh pre-flight), parked ones need nothing (peek --tier parked counts them as not done in this phase)
    R = {int(c[2], 16): c for _, c in rows()[1]}
    for a, (ref, sc, d) in sorted(sibling_reopen().items()):
        c = R.get(a)
        if c is None or c[8] not in ('parked', 'deferred'): continue
        print('0x%X\t%s\tsibling 0x%X (%.2f) matched %s' % (a, c[8], ref, sc, d))
        if '--apply' in sys.argv and c[8] == 'deferred':
            setrow(a, 'parked', 'revived (new matched sibling 0x%X, %.2f, %s): %s' % (ref, sc, d, c[9]))
elif cmd == 'inflight':   # inflight save ADDR [TIER] | restore | clear | tier ADDR   (every tier; build/inflight.txt)
    # an item cut off by a usage limit, timeout or signal leaves the row exactly as it was at the item's start (status and note), never
    # `failed: interrupted run`: `restore` puts back the saved queue line and the recorded % (config/queue_pct.tsv), and the saved attempt
    # nonmatching/<unit>.c as in HEAD, unless the attempt recorded a better % before the cut (then that attempt and % are kept, the line still restored).
    # A partial attempt that is not kept goes to build/interrupted/. batch.sh restores right after the cut (run_item) and again in pre-flight.
    f, old = 'build/inflight.txt', 'build/parked_inflight.txt'   # old: written by batch.sh before 2026-12-12 (parked tier only, 2 lines)
    op = sys.argv[2] if len(sys.argv) > 2 else ''
    def load():
        g = f if os.path.exists(f) else old if os.path.exists(old) else None
        if not g: return None
        x = open(g).read().split('\n')
        return int(x[0], 16), x[1], (x[2] if len(x) > 2 and x[2] else 'parked'), (x[3] if len(x) > 3 else '?')   # '?': old file, % unknown
    def clear():
        for g in (f, old):
            if os.path.exists(g): os.remove(g)
    if op == 'save':
        a = int(sys.argv[3], 0); tier = sys.argv[4] if len(sys.argv) > 4 else 'todo'; L, R = rows()
        i = next(i for i, c in R if int(c[2], 16) == a); P = read_pct()
        clear(); open(f, 'w').write('%x\n%s\n%s\n%s\n' % (a, L[i], tier, repr(P[a]) if a in P else ''))
    elif op == 'clear': clear()
    elif op == 'tier':
        d = load(); print(d[2] if d and d[0] == int(sys.argv[3], 0) else '')
    elif op == 'restore':
        d = load()
        if d is None: sys.exit(0)
        a, line, tier, spct = d; L, R = rows()
        i, c = next((i, c) for i, c in R if int(c[2], 16) == a)
        if c[8] == 'matched' or L[i] == line: clear(); sys.exit(0)   # a match (finish_done commits it) or nothing changed
        u = uname(a).lower(); nm = 'nonmatching/%s.c' % u
        P = read_pct(); before = float(spct) if spct not in ('', '?') else None; now = P.get(a)
        better = now is not None and now > (before if before is not None else 0.0)
        kept = ''
        if spct == '?':   # old marker without the %: as before 2026-12-12 (keep the attempt and the %, unstage a deletion)
            sh(['git', 'reset', '-q', '--', nm])
        elif better:
            sh(['git', 'reset', '-q', '--', nm]); kept = '; the attempt reached %g%% before the cut: kept in %s' % (now, nm)
        else:
            if before is None: P.pop(a, None)
            else: P[a] = before
            write_pct(P)
            in_head = sh(['git', 'cat-file', '-e', 'HEAD:' + nm]).returncode == 0
            cur = open(nm).read() if os.path.exists(nm) else None
            head = sh(['git', 'show', 'HEAD:' + nm]).stdout if in_head else None
            if cur is not None and cur != head:
                os.makedirs('build/interrupted', exist_ok=True)
                keep = 'build/interrupted/%s-%s.c' % (u, time.strftime('%Y%m%d-%H%M%S')); open(keep, 'w').write(cur); kept = '; partial attempt moved to ' + keep
            if in_head: sh(['git', 'checkout', '-q', 'HEAD', '--', nm])   # also undoes a staged deletion (fn.py done's git rm): no D + ??
            elif cur is not None: os.remove(nm)
        L[i] = line; open('docs/QUEUE.md', 'w').write('\n'.join(L))
        print('restored %s row 0x%X exactly (status %s; the interrupted attempt is not counted%s)' % (tier, a, line.split('|')[8].strip(), kept))
        clear()
    else: sys.exit('inflight save ADDR [TIER] | restore | clear | tier ADDR')
elif cmd == 'requeue':
    a = int(sys.argv[2], 0); L, R = rows(); c = next((c for _, c in R if int(c[2], 16) == a), None)
    if c is None or c[8] not in ('failed', 'blocked'): sys.exit('0x%X is not a failed or blocked row' % a)
    setrow(a, 'todo', 'retry: ' + c[9]); print('requeued 0x%X' % a)
elif cmd == 'aliascheck':   # aliascheck [--fresh] : list symbols inside struct/array globals (scripts/structguard.py); exit 1 if any
    r = sh([PY, '-I', 'scripts/structguard.py'] + sys.argv[2:3]); print(r.stdout.strip()); sys.exit(r.returncode)
elif cmd == 'size': print(next((c[4] for _, c in rows()[1] if int(c[2], 16) == int(sys.argv[2], 0)), ''))
elif cmd == 'unitof': print(uname(int(sys.argv[2], 0)).lower())
elif cmd == 'note':      # note ADDR : print the queue note of a row (batch.sh parses the leading percentage)
    print(next((c[9] for _, c in rows()[1] if int(c[2], 16) == int(sys.argv[2], 0)), ''))
else: print(__doc__)
