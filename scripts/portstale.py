"""Source hashes for the port's verification tables, so a changed attempt cannot keep a verification it no longer has.

  python3 -I scripts/portstale.py            list every row's source and state
  python3 -I scripts/portstale.py --check    exit 1 if a row's source changed since it was checked (STALE) or has no hash (NOHASH)
  python3 -I scripts/portstale.py --stamp    write the current hash into rows that have none (backfill; never overwrites one)

Tables and their source column (path@sha1-12):
  config/port_verified.tsv  unit, method, date, base image, SOURCE, notes. A unit row (fun_xxxxxxxx) hashes the whole attempt
                            file (nonmatching/<unit>.c); a host:NAME row the text of NAME's definition in port/sdk/pure/*.c;
                            a recomp:NAME row the text of NAME in build/port/gen/recomp.c (scripts/recomp.py output).
  config/port_pending.tsv   unit, date, base image, SOURCE, result: attempts checked by mipsdiff but not verified (what is left);
                            listed, a changed source marked `re-check`, never a failure (the gate already refuses them).
  config/port_uninit.tsv    7th column SOURCE on rows whose side is `attempt` (the pc is in the attempt's code).
Rows of config/port_unreachable.tsv name the original's branches only, so they need no hash.
A unit that is matched now (src/<unit>.c) is no longer an attempt: its row is listed as `matched` (remove it), not a failure.
scripts/mipsdiff/mipsdiff.py --record writes the column; scripts/passthrough_census.py --check runs --check (docs/PORT.md)."""
import hashlib, os, re, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
VERIFIED, PENDING, UNINIT = (os.path.join(R, 'config', f) for f in ('port_verified.tsv', 'port_pending.tsv', 'port_uninit.tsv'))
V_HEAD = '# unit\tmethod\tdate\tbase image\tsource (path@sha1-12, scripts/portstale.py)\tfunction: runs, branch directions covered, modelled library functions (docs/PORT.md "Verifying attempts")\n'
P_HEAD = '# unit\tdate\tbase image\tsource (path@sha1-12)\tresult: what is left before it can be verified (scripts/mipsdiff/mipsdiff.py --record on a NOT VERIFIED run)\n'


def func_text(path, name):
    """the definition of `name` in a C file: from the start of its line to the matching brace, or None"""
    t = open(os.path.join(R, path), errors='replace').read()
    m = re.search(r'^[^\n;{}]*\b%s\s*\([^;{]*\)\s*\{' % re.escape(name), t, re.M)
    if not m: return None
    i = m.end(); depth = 1
    while i < len(t) and depth: depth += {'{': 1, '}': -1}.get(t[i], 0); i += 1
    return t[m.start():i]


_recomp = None
def recomp_c():
    """build/port/gen/recomp.c, the port build's copy; where it was never built (a fresh worktree, test-batch) the same
    deterministic scripts/recomp.py output is generated into build/portstale/recomp.c (0.1 s). Rows keep the build path."""
    global _recomp
    if _recomp is None:
        if os.path.exists(os.path.join(R, 'build/port/gen/recomp.c')): _recomp = 'build/port/gen/recomp.c'
        else:
            import subprocess
            os.makedirs(os.path.join(R, 'build/portstale'), exist_ok=True)
            subprocess.run([sys.executable, '-I', os.path.join(R, 'scripts/recomp.py'), '--out', os.path.join(R, 'build/portstale/recomp.c')],
                           cwd=R, check=True, capture_output=True)
            _recomp = 'build/portstale/recomp.c'
    return _recomp


def source_of(unit, fn=None):
    """(path, function or None) of a table row: unit rows hash the whole file, host:/recomp: rows one function"""
    if unit.startswith('host:'):
        name = unit[5:]; d = os.path.join(R, 'port/sdk/pure')
        for f in sorted(os.listdir(d)):
            if f.endswith('.c') and func_text(os.path.join('port/sdk/pure', f), name): return os.path.join('port/sdk/pure', f), name
        return None, name
    if unit.startswith('recomp:'): return recomp_c(), unit[7:]
    for d in ('nonmatching', 'src'):
        p = os.path.join(d, unit + '.c')
        if os.path.exists(os.path.join(R, p)): return p, None
    return None, None


def digest(path, fn=None):
    if path is None or not os.path.exists(os.path.join(R, path)): return None
    data = (func_text(path, fn) or '').encode() if fn else open(os.path.join(R, path), 'rb').read()
    return hashlib.sha1(data).hexdigest()[:12] if data else None


def stamp_of(unit):
    p, fn = source_of(unit)
    h = digest(p, fn)
    if unit.startswith('recomp:'): p = 'build/port/gen/recomp.c'
    return '%s@%s' % (p, h) if h else '-'


def _rows(path):
    if not os.path.exists(path): return []
    return [l.rstrip('\n').split('\t') for l in open(path) if l.strip() and not l.startswith('#')]


def state(unit, recorded):
    """(state, detail): ok / STALE / NOHASH / matched / missing"""
    p, fn = source_of(unit)
    if p and p.startswith('src/') and not unit.startswith(('host:', 'recomp:')): return 'matched', p
    if p is None: return 'missing', 'no source found'
    now = digest(p, fn)
    if not recorded or recorded == '-' or '@' not in recorded: return 'NOHASH', '%s@%s' % (p, now)
    rp, rh = recorded.rsplit('@', 1)
    if rp != p and not (unit.startswith('recomp:') and rp == 'build/port/gen/recomp.c'):
        return 'STALE', 'source moved: recorded %s, now %s' % (rp, p)
    if now != rh: return 'STALE', 'source changed since the check: recorded %s, now %s' % (rh, now)
    return 'ok', recorded


_host_src = None
def host_source(fn):
    """the port/sdk/pure file that defines host function fn, or None"""
    global _host_src
    if _host_src is None:
        import glob, re as _re
        _host_src = {}
        for f in sorted(glob.glob(os.path.join(R, 'port/sdk/pure/*.c'))):
            for m in _re.finditer(r'^\w[\w \*]*?\b(FUN_[0-9a-f]{8})\s*\(', open(f).read(), _re.M):
                _host_src.setdefault(m.group(1), os.path.relpath(f, R))
    return _host_src.get(fn)

def report():
    """[(table, unit, extra, state, detail)]"""
    out = []
    for c in _rows(VERIFIED):
        c += [''] * 6; out.append(('port_verified', c[0], '', *state(c[0], c[4])))
    for c in _rows(PENDING):
        c += [''] * 5; st, d = state(c[0], c[3])
        out.append(('port_pending', c[0], c[4], 're-check' if st in ('STALE', 'NOHASH') else st, d))
    for c in _rows(UNINIT):
        c += [''] * 7
        if c[2] != 'attempt': continue
        unit = unit_of_function(c[0])
        if not unit and host_source(c[0]):                 # a host version's read (port/sdk/pure): its check row carries the source hash
            out.append(('port_uninit', 'host:' + c[0], '%s %s' % (c[0], c[1]), 'ok', 'host version in ' + host_source(c[0]))); continue
        out.append(('port_uninit', unit or c[0], '%s %s' % (c[0], c[1]), *(state(unit, c[6]) if unit else ('missing', 'no unit defines ' + c[0]))))
    return out


_defs = None
def unit_of_function(fn):
    """the attempt unit whose file defines fn (nonmatching/ first)"""
    global _defs
    if _defs is None:
        _defs = {}
        for d in ('nonmatching', 'src'):
            for f in sorted(os.listdir(os.path.join(R, d))):
                if not f.endswith('.c'): continue
                for m in re.finditer(r'^[^\n;{}#]*\b(\w+)\s*\([^;{]*\)\s*\{', open(os.path.join(R, d, f), errors='replace').read(), re.M):
                    _defs.setdefault(m.group(1), f[:-2])
    return _defs.get(fn)


def stamp():
    """backfill rows without a source column with the current hash (assumes the current source is the checked one)"""
    n = 0
    L = open(VERIFIED).read().split('\n') if os.path.exists(VERIFIED) else []
    out = [V_HEAD.rstrip('\n')]
    for l in L:
        if not l.strip() or l.startswith('#'): continue
        c = l.split('\t')
        if len(c) == 5: c = c[:4] + [stamp_of(c[0])] + c[4:]; n += 1      # the old layout: unit, method, date, base, notes
        elif c[4] in ('', '-'): c[4] = stamp_of(c[0]); n += 1
        out.append('\t'.join(c))
    open(VERIFIED, 'w').write('\n'.join(out) + '\n')
    if os.path.exists(UNINIT):
        L = open(UNINIT).read().split('\n'); out = []
        for l in L:
            if not l.strip(): continue
            if l.startswith('#'):
                out.append(l if 'source' in l else l + '\tsource for side attempt (path@sha1-12, scripts/portstale.py)'); continue
            c = l.split('\t') + [''] * (7 - len(l.split('\t')))
            if c[2] == 'attempt' and c[6] in ('', '-'):
                u = unit_of_function(c[0]); c[6] = stamp_of(u) if u else '-'; n += 1
            out.append('\t'.join(c[:7]).rstrip('\t') if c[2] != 'attempt' else '\t'.join(c[:7]))
        open(UNINIT, 'w').write('\n'.join(out) + '\n')
    if not os.path.exists(PENDING): open(PENDING, 'w').write(P_HEAD)
    return n


def record_pending(unit, base, result):
    """a NOT VERIFIED mipsdiff run: (re)write the unit's row in config/port_pending.tsv"""
    import time
    rows = [c for c in _rows(PENDING) if c[0] != unit]
    rows.append([unit, time.strftime('%Y-%m-%d'), base, stamp_of(unit), result])
    open(PENDING, 'w').write(P_HEAD + ''.join('\t'.join(c) + '\n' for c in rows))


def drop_pending(unit):
    if os.path.exists(PENDING):
        rows = [c for c in _rows(PENDING) if c[0] != unit]
        open(PENDING, 'w').write(P_HEAD + ''.join('\t'.join(c) + '\n' for c in rows))


RECIPES = os.path.join(R, 'config/port_recipes.tsv')
R_HEAD = '# key (port_verified/port_pending unit)\tdate\tmipsdiff check arguments (written by --record; `mipsdiff.py recheck KEY` re-runs them)\n'
def recipes():
    if not os.path.exists(RECIPES): return {}
    return {c[0]: c[2] for c in (l.rstrip('\n').split('\t') for l in open(RECIPES)) if len(c) >= 3 and not c[0].startswith('#')}
def save_recipe(keys, args):   # the arguments a recorded check ran with (bases, --argseed, --runs, --src ...), so a stale row is re-run the same way
    old = recipes(); ks = set(keys); line = ' '.join(args)
    for k in ks: old[k] = line
    import time as t_
    dates = {c[0]: c[1] for c in (l.rstrip('\n').split('\t') for l in open(RECIPES)) if len(c) >= 3} if os.path.exists(RECIPES) else {}
    open(RECIPES, 'w').write(R_HEAD + ''.join('%s\t%s\t%s\n' % (k, t_.strftime('%Y-%m-%d') if k in ks else dates.get(k, '-'), v) for k, v in sorted(old.items())))


def check(quiet=False):
    """lines to print and whether the check fails"""
    lines = []; bad = 0; rcp = recipes()
    for table, unit, extra, st, d in report():
        if st in ('STALE', 'NOHASH'):
            bad += 1; hint = ('re-verify: scripts/mipsdiff/mipsdiff.py recheck %s' % unit) if unit in rcp else 're-verify: scripts/mipsdiff/mipsdiff.py check ... --record; no recipe recorded'
            if unit in rcp:
                a_ = rcp[unit].split(); gone = [a_[i + 1] for i in range(len(a_) - 1) if a_[i] in ('--base', '--argseed', '--src') and not os.path.exists(os.path.join(R, a_[i + 1]))]
                if gone: hint += '; needs %s, not present in this checkout' % ', '.join(gone)
            lines.append('%s\t%s\t%s%s: %s (%s)' % (st, table, unit, ' ' + extra if extra else '', d, hint))
        elif st in ('re-check', 'matched', 'missing'):
            lines.append('%s\t%s\t%s%s: %s' % (st, table, unit, ' ' + extra if extra else '', d))
    # VU0 model level (scripts/mipsdiff/ee.py VU0_VALIDATED): a verified COP2 user recorded at a lower level than the model has now
    # (method +vu0-pcsx2 once the hardware harness has run) is listed for a re-check; informational, not a failure
    try:
        sys.path.insert(0, os.path.join(R, 'scripts', 'mipsdiff')); import ee as _ee
        cur = _ee.VU0_LEVELS.index(_ee.VU0_VALIDATED)
        for c in _rows(VERIFIED):
            lv = next((x[len('vu0-'):] for x in c[1].split('+') if x.startswith('vu0-')), None) if len(c) > 1 else None
            if lv and lv in _ee.VU0_LEVELS and _ee.VU0_LEVELS.index(lv) < cur:   # rows without +vu0- never ran COP2
                lines.append('VU0-UPGRADE\tverified\t%s: verified with the VU0 model at %s, now %s (re-check: scripts/mipsdiff/mipsdiff.py recheck %s)'
                             % (c[0], lv, _ee.VU0_VALIDATED, c[0]))
            if len(c) > 5 and 'validated-inputs' in c[1].split('+'):    # verified on validated-rule inputs: once every excluded
                ex = set(re.findall(r'(\w+)=\d+', ' '.join(re.findall(r'excluded rules: ([\w=,]+)', c[5]))))   # rule is validated,
                if ex and ex <= set(_ee.VU0_VALIDATED_RULES):                   # a re-check counts every run
                    lines.append('VU0-RULES\tverified\t%s: verified on validated-rule inputs; its excluded rules (%s) are validated now '
                                 '(re-check: scripts/mipsdiff/mipsdiff.py recheck %s)' % (c[0], ', '.join(sorted(ex)), c[0]))
    except (ImportError, ValueError): pass
    lines.append('# port sources: %d row%s stale or without a hash' % (bad, '' if bad == 1 else 's'))
    return lines, bad > 0


if __name__ == '__main__':
    a = sys.argv[1:]
    if a == ['--stamp']: print('stamped %d rows' % stamp()); sys.exit(0)
    if a == ['--check']:
        lines, bad = check(); print('\n'.join(lines)); sys.exit(1 if bad else 0)
    if a: print(__doc__); sys.exit(2)
    for r in report(): print('\t'.join(r))
