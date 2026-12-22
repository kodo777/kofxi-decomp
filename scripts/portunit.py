"""Port checks of matched units committed since the portfixes baseline (scripts/portfixes.py record calls units_findings()).
For each src/<unit>.c added or changed since the baseline commit:
  port-compile            the unit compiled alone with the port's flags (port/Makefile's game-unit rule: `make -C port
                          build/port/gobj/src/<unit>.o`, no link). CodeWarrior accepts what the port's gcc refuses, e.g. a call
                          without a declaration (0x34CC70 and four more net units, 2026-12-22, found only at the next port build).
  port-recomp-dup         the unit defines a function config/port_recomp.tsv runs as a recompiled stopgap: drop the stopgap row
                          (and its recomp: row in config/port_verified.tsv), or the link fails with a multiple definition (0x1A7B70).
  port-host-dup           the unit defines a function the platform layer already defines (port/**.c: a host version): decide which
                          one the port runs and drop the other.
  port-verified-replaced  config/port_verified.tsv still has an attempt row for the unit, now matched: drop the row (0x17A260).
Each finding is (unit, function, kind, subject, detail), as the census's; the match stands."""
import glob, os, re, subprocess

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

def sh(a, **k): return subprocess.run(a, cwd=R, capture_output=True, text=True, **k)

def changed_units(base_head):
    """src/*.c files added or modified between base_head and HEAD (deleted ones skipped)"""
    r = sh(['git', 'diff', '--name-only', '--diff-filter=AM', '%s..HEAD' % base_head, '--', 'src/*.c'])
    return sorted(p for p in r.stdout.split() if p.startswith('src/') and p.endswith('.c') and os.path.exists(os.path.join(R, p)))

DEF = re.compile(r'^(?!\s)(?!static\b)(?:[A-Za-z_][\w\s\*]*?[\s\*])?([A-Za-z_]\w*)\s*\([^;{}]*\)\s*(?:\{|$)', re.M)

def defined_in_source(path):
    """external function definitions in a C file (a line-start declarator not ending in ';'; static functions left out)"""
    try: s = open(path, errors='replace').read()
    except OSError: return set()
    s = re.sub(r'/\*.*?\*/', ' ', s, flags=re.S)
    out = set()
    for m in DEF.finditer(s):
        n = m.group(1)
        if n in ('if', 'while', 'for', 'switch', 'return', 'sizeof'): continue
        rest = s[m.end():m.end() + 400].lstrip()
        if m.group(0).rstrip().endswith('{') or rest.startswith('{'): out.add(n)
    return out

def compile_unit(path):
    """(ok, first error lines) for the port's compile of one game unit"""
    obj = os.path.join(R, 'build', 'port', 'gobj', path[:-2] + '.o')
    if os.path.exists(obj): os.remove(obj)                          # always compile (no stale object)
    r = sh(['make', '-s', '-C', 'port', obj])
    if r.returncode == 0: return True, ''
    text = r.stdout + r.stderr
    errs = [l for l in text.splitlines() if 'error' in l]
    return False, errs[0] if errs else (text.strip().splitlines() or ['make failed'])[-1]

def obj_functions(path):
    obj = os.path.join(R, 'build', 'port', 'gobj', path[:-2] + '.o')
    r = sh(['nm', '-P', '--defined-only', obj]) if os.path.exists(obj) else None
    if r is None or r.returncode: return None
    return {c[0] for c in (l.split() for l in r.stdout.splitlines()) if len(c) >= 2 and c[1] == 'T'}

def symbol_addrs():
    out = {}
    for l in open(os.path.join(R, 'config', 'symbol_addrs.txt'), errors='replace'):
        m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;.*type:func', l)
        if m: out[m.group(1)] = int(m.group(2), 16)
    return out

def recomp_addrs():
    p = os.path.join(R, 'config', 'port_recomp.tsv'); out = {}
    if os.path.exists(p):
        for l in open(p):
            c = l.rstrip('\n').split('\t')
            if c and not l.startswith('#') and c[0].startswith('0x'): out[int(c[0], 16)] = c[1] if len(c) > 1 else ''
    return out

def host_functions():
    """{name: platform file} of functions the port's platform layer defines (port/**/*.c; generated files excluded)"""
    out = {}
    for p in sorted(glob.glob(os.path.join(R, 'port', '**', '*.c'), recursive=True)):
        if '/game/fix/' in p: continue                              # game-code fixes, compiled as game units
        for n in defined_in_source(p): out.setdefault(n, os.path.relpath(p, R))
    return out

def verified_units():
    p = os.path.join(R, 'config', 'port_verified.tsv')
    return {l.split('\t')[0] for l in open(p) if not l.startswith('#') and '\t' in l} if os.path.exists(p) else set()

def units_findings(base_head):
    """{(unit, function, kind, subject): detail} for the units committed since base_head"""
    units = changed_units(base_head)
    if not units: return {}
    out = {}; sa = symbol_addrs(); rc = recomp_addrs(); hf = None; ver = verified_units()
    for u in units:
        ok, err = compile_unit(u)
        if not ok:
            m = re.search(r"function [‘'`](\w+)[’']", err)
            out[(u, '-', 'port-compile', m.group(1) if m else '-')] = err.replace('\t', ' ')[:300]
        fns = obj_functions(u) if ok else None
        if fns is None: fns = defined_in_source(os.path.join(R, u))
        for n in sorted(fns):
            a = sa.get(n)
            if a is None and re.fullmatch(r'FUN_[0-9a-f]{8}', n): a = int(n[4:], 16)
            if a is not None and a in rc:
                out[(u, n, 'port-recomp-dup', '0x%X' % a)] = 'config/port_recomp.tsv runs 0x%X as a recompiled stopgap (%s): drop that row and its recomp: row in config/port_verified.tsv' % (a, rc[a])
            if hf is None: hf = host_functions()
            if n in hf:
                out[(u, n, 'port-host-dup', hf[n])] = 'the platform layer defines %s too (%s): keep one (drop the host version, or keep it and the matched C out of the port)' % (n, hf[n])
        unit = os.path.basename(u)[:-2]
        if unit in ver:
            out[(u, '-', 'port-verified-replaced', unit)] = 'config/port_verified.tsv still has the attempt row %s: the matched C replaces the attempt, drop the row' % unit
    return out
