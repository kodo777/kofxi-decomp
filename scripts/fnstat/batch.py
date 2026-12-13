"""fnstat batch: install, capture, compare and uninstall a list of functions in turn while a match is played (docs/PORT-STATCHECK.md).

  python3 -I scripts/fnstat/batch.py build [TARGETS]          host: fnstat.py build for every target (with its build options)
  python3 -I scripts/fnstat/batch.py run [TARGETS] [--only a,b] [--timeout S] [--keep] [--no-compare] [--slot N | --socket P]
                                                              PINE side (inside the PCSX2 flatpak): each target in turn
  python3 -I scripts/fnstat/batch.py report BATCHDIR [--keep] host: compare the captures of a --no-compare run (dropping the images of
                                                              MATCH / NOTHING TESTED ones unless --keep) and print the table

Where to run `run`: on the host if it can reach PCSX2's PINE socket (pine.py also looks through /proc/<pid>/root of a running
pcsx2-qt into the flatpak's runtime dir). Otherwise inside the flatpak (`flatpak enter`), with --no-compare: the harness is an i386
binary and the sandbox's seccomp filter refuses 32-bit syscalls (SIGSYS), so `report` does the comparing on the host afterwards.
A --no-compare capture keeps 64 MB of images until then.

Float column: float = EE FPU code in the call chain, sd = libgcc soft double (IEEE round to nearest on the PS2). Verdicts come from
the rz run (round toward zero everywhere: the EE FPU and the game's fp-bit soft double, the port rule of FLOAT-AUDIT.md since
2026-12-13); the rn run is a PC's default and mx the old rule (soft double to nearest, wrong: the library truncates); they show which
rounding PCSX2 agrees with whenever they differ.
TARGETS defaults to scripts/fnstat/targets.tsv: name, subsystem, captures, capture options (fnstat.py capture: --moving, --when,
--a0), build options (--nonmatching ...), note. `run` takes `captures` calls per target, each up to --timeout s (default 120) to
appear, rejected calls included (the 2026-12-13 hang: a per-frame function always had a call waiting, so the old wait never timed
out); a target with no qualifying call by then is reported NO CALL with the calls looked at and the hook entries, and the batch moves
on. --moving and --nonzero are tested in the EE hook (rejected calls run on unparked); --when is tested here, one parked call at a
time, which slows the game while it searches. Captures whose result is MATCH or NOTHING TESTED
lose their 64 MB images (--keep keeps them). The report (BATCHDIR/report.txt, report.tsv): per target the verdicts, and for targets
with float code (EE census) whether the rz and rn runs differ and which of them PCSX2 agrees with. Ctrl-C releases the EE and
restores the function before exiting."""
import contextlib, io, json, os, shlex, shutil, sys, time

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fnstat as F

TARGETS = os.path.join(F.ROOT, 'scripts', 'fnstat', 'targets.tsv')

def usage():
    print(__doc__); sys.exit(2)

def load_targets(path):
    rows = []
    for line in open(path):
        if not line.strip() or line.startswith('#'): continue
        c = line.rstrip('\n').split('\t') + [''] * 6
        rows.append({'name': c[0], 'sub': c[1], 'count': int(c[2] or 1), 'capture': shlex.split(c[3]), 'build': shlex.split(c[4]), 'note': c[5]})
    return rows

def quietly(f, *a):
    """run an fnstat command, its output and its exit (die) captured: (return value or exit code, text)"""
    buf = io.StringIO()
    try:
        with contextlib.redirect_stdout(buf), contextlib.redirect_stderr(buf): r = f(*a)
    except SystemExit as e: r = e.code if isinstance(e.code, int) else 1
    except KeyboardInterrupt:
        for l in buf.getvalue().strip().splitlines()[-4:]: print('   | ' + l)    # where the capture was (calls looked at, hook entries)
        raise
    return r, buf.getvalue()

def cmd_build(path):
    bad = 0
    for t in load_targets(path):
        argv = ['fnstat.py', 'build', t['name']] + t['build']
        r, out = quietly(F.main, argv)
        line = [l.strip() for l in out.splitlines() if 'stubs:' in l or 'fnstat:' in l][:1]
        print('%-36s %s  %s' % (t['name'], 'ok ' if r == 0 else 'FAILED', line[0][:150] if line else ''))
        bad += r != 0
    return 1 if bad else 0

def release(p, m):
    """leave the EE running and the function restored, whatever state the hook is in"""
    if not F.unpark(p, m['cave']): print('   WARNING: mailbox state %d after 2 s: the EE may still be parked' % p.read32(m['cave'] + F.M_STATE))
    for k in range(F.NFILT): p.write32(m['cave'] + F.M_FILT + 4 * k, 0)
    F.write_entry(p, m['addr'], m['entry_orig'])

def cmd_run(path, args):
    only = set(x for x in F.opt(args, '--only', '').split(',') if x)
    timeout = F.opt(args, '--timeout', '120')
    pargs = [a for k in ('--slot', '--socket') if k in args for a in (k, F.opt(args, k, ''))]
    rows = [t for t in load_targets(path) if not only or t['name'] in only]
    bd = os.path.join(F.OUT, 'batch-' + time.strftime('%Y%m%d-%H%M%S')); os.makedirs(bd)
    p = F.pine(pargs)
    print('PCSX2: %s; %d targets; results in %s' % (p.title(), len(rows), os.path.relpath(bd, F.ROOT)))
    try:
        with F.soft_sigint(): return run_rows(rows, bd, p, pargs, timeout, args)   # one connection for the whole batch (F.session)
    finally: p.close()

def run_rows(rows, bd, p, pargs, timeout, args):
    log = open(os.path.join(bd, 'captures.tsv'), 'w')
    for i, t in enumerate(rows, 1):
        name = t['name']
        print('[%d/%d] %s (%s): %s' % (i, len(rows), name, t['sub'], t['note']), flush=True)
        if not os.path.exists(os.path.join(F.OUT, name, 'hook.json')):
            print('   NOT BUILT (batch.py build on the host)'); log.write('%s\t\tNOT BUILT\n' % name); continue
        m = F.load_meta(name)
        r, out = quietly(F.cmd_install, name, pargs, p)
        if r not in (None, 0):
            print('   install failed: %s' % out.strip().splitlines()[-1]); log.write('%s\t\tINSTALL FAILED\n' % name); continue
        try:
            for k in range(t['count']):
                while time.strftime('%Y%m%d-%H%M%S') == getattr(cmd_run, 'last', ''): time.sleep(0.1)   # one directory per second
                F.checkpoint()
                r, out = quietly(F.cmd_capture, name, pargs + t['capture'] + ['--no-noise', '--timeout', timeout], p)
                cmd_run.last = time.strftime('%Y%m%d-%H%M%S')
                d = next((l.split('compare ')[-1].strip() for l in out.splitlines() if 'compare on the host' in l), None)
                if not d:
                    msg = (out.strip().splitlines() or ['?'])[-1].replace('fnstat: ', '')
                    print('   capture %d: NO CALL (%s)' % (k + 1, msg)); log.write('%s\t\tNO CALL\t%s\n' % (name, msg)); break
                d = os.path.join(F.ROOT, d)
                if '--no-compare' in args:
                    print('   capture %d: %s' % (k + 1, os.path.relpath(d, F.ROOT))); log.write('%s\t%s\tCAPTURED\n' % (name, d)); continue
                verdict = compare(d)
                print('   capture %d: %s' % (k + 1, verdict), flush=True); log.write('%s\t%s\t%s\n' % (name, d, verdict))
                if verdict.startswith(('MATCH', 'NOTHING')) and '--keep' not in args: drop_images(d)
        except KeyboardInterrupt:
            print('\ninterrupted: releasing the EE and restoring %s' % name); release(p, m); log.close()
            report(bd, '--keep' in args, '--no-compare' not in args); return 130
        finally:
            if not log.closed: log.flush()     # (the Ctrl-C path above has closed it: flushing raised ValueError after the report)
        release(p, m)
    log.close()
    report(bd, '--keep' in args, '--no-compare' not in args)
    if '--no-compare' in args: print('compare on the host: python3 -I scripts/fnstat/batch.py report %s' % os.path.relpath(bd, F.ROOT))
    return 0

def compare(d):
    r, out = quietly(F.cmd_compare, d)
    open(os.path.join(d, 'compare.txt'), 'w').write(out)
    res = os.path.join(d, 'result.json')
    if os.path.exists(res): return json.load(open(res))['verdict']
    return 'COMPARE FAILED: ' + ((out.strip().splitlines() or ['?'])[-1])

def drop_images(d):
    for f in ('before.bin', 'after.bin', 'native_mx.bin', 'native_rz.bin', 'native_rn.bin', 'noise.bin'):
        if os.path.exists(os.path.join(d, f)): os.unlink(os.path.join(d, f))

def report(bd, keep=False, compare_now=True):
    rows, order = {}, []
    for line in open(os.path.join(bd, 'captures.tsv')):
        c = line.rstrip('\n').split('\t') + ['', '', '']
        name, d, v = c[0], c[1], c[2]
        if name not in rows: rows[name] = []; order.append(name)
        res = json.load(open(os.path.join(d, 'result.json'))) if d and os.path.exists(os.path.join(d, 'result.json')) else None
        if res: v = res['verdict']        # the latest compare (a capture compared again after a harness fix shows its new verdict)
        elif v == 'CAPTURED' and compare_now and os.path.exists(os.path.join(d, 'before.bin')):
            v = compare(d)
            if v.startswith(('MATCH', 'NOTHING')) and not keep: drop_images(d)
            res = json.load(open(os.path.join(d, 'result.json'))) if os.path.exists(os.path.join(d, 'result.json')) else None
        rows[name].append((v, res))
    targets = {t['name']: t for t in load_targets(TARGETS)} if os.path.exists(TARGETS) else {}
    out, tsv = [], ['name\tsubsystem\tfloat\tcaptures\tmatch\tdifferent\tnothing\tother\trz_vs_rn']
    out.append('%-34s %-10s %-8s %s' % ('function', 'subsystem', 'float', 'verdicts (rz = port rule)  | rz vs rn'))
    for name in order:
        caps = rows[name]
        meta = json.load(open(os.path.join(F.OUT, name, 'hook.json'))) if os.path.exists(os.path.join(F.OUT, name, 'hook.json')) else {}
        fl = 'float+sd' if meta.get('float_fns') and meta.get('softdouble_fns') else 'sd' if meta.get('softdouble_fns') else 'float' if meta.get('float_fns') else ''
        kinds = ['NO CALL' if v.startswith('NO CALL') else v.split(' ')[0] for v, _ in caps]
        n = lambda k: sum(1 for x in kinds if x == k)
        other = len(kinds) - n('MATCH') - n('DIFFERENT') - n('NOTHING')
        rzrn = ''
        rs = [r for _, r in caps if r and 'rz_rn_same' in r]
        diff = [r for r in rs if not r['rz_rn_same']]
        if fl and not rs: rzrn = 'no runs'
        elif fl and not diff: rzrn = 'rz = rn in all %d runs (no rounding-sensitive input seen)' % len(rs)
        elif diff:
            ok = lambda r, m: not r[m].get('differ') and not r[m].get('ret_bad')
            rzrn = 'rz != rn in %d of %d runs: PCSX2 agrees with rz (port rule) in %d, rn in %d, mx (old rule) in %d' % (
                len(diff), len(rs), sum(ok(r, 'rz') for r in diff), sum(ok(r, 'rn') for r in diff), sum(ok(r, 'mx') for r in diff))
        summ = ', '.join('%s x%d' % (k, kinds.count(k)) for k in dict.fromkeys(kinds)) or 'no captures'
        nm = ' [nonmatching callee: %s]' % ','.join(meta['nonmatching']) if meta.get('nonmatching') else ''
        out.append('%-34s %-10s %-8s %s%s%s' % (name, targets.get(name, {}).get('sub', ''), fl, summ, nm, ('  | ' + rzrn) if rzrn else ''))
        for v, _ in caps:
            if not v.startswith(('MATCH', 'NOTHING', 'DIFFERENT')) and v: out.append('%-34s   %s' % ('', v[:110]))
        tsv.append('\t'.join(map(str, [name, targets.get(name, {}).get('sub', ''), fl, len(caps), n('MATCH'), n('DIFFERENT'), n('NOTHING'), other, rzrn])))
    tot = [k.split(' ')[0] for c in rows.values() for k, _ in c]
    out.append('')
    out.append('%d functions, %d captures: MATCH %d, DIFFERENT %d, NOTHING TESTED %d, other %d' % (
        len(order), len(tot), tot.count('MATCH'), tot.count('DIFFERENT'), tot.count('NOTHING'),
        len(tot) - tot.count('MATCH') - tot.count('DIFFERENT') - tot.count('NOTHING')))
    open(os.path.join(bd, 'report.txt'), 'w').write('\n'.join(out) + '\n')
    open(os.path.join(bd, 'report.tsv'), 'w').write('\n'.join(tsv) + '\n')
    print('\n'.join(out))
    print('(%s)' % os.path.relpath(os.path.join(bd, 'report.txt'), F.ROOT))

def main(argv):
    if len(argv) < 2: usage()
    c, rest = argv[1], argv[2:]
    path = rest[0] if rest and not rest[0].startswith('--') else TARGETS
    if c == 'build': return cmd_build(path)
    if c == 'run': return cmd_run(path, rest)
    if c == 'report' and rest and not rest[0].startswith('--'): report(os.path.abspath(rest[0]), '--keep' in rest); return 0
    usage()

if __name__ == '__main__':
    sys.exit(main(sys.argv))
