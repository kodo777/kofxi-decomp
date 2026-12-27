"""Port-fixes list: register pass-through findings that a committed match introduced (docs/PORT-STATCHECK.md 'Register pass-through').
The one post-commit step of every path that commits code (scripts/batch.sh run_item: todo, retry, parked; its pre-flight block:
permport, the merge tier, claimcheck, colortier; scripts/permute_only.sh: colortier). The match stands; nothing here stops a batch.

  python3 -I scripts/portfixes.py baseline        census snapshot before the item (build/portfixes/baseline.json: HEAD + gated keys)
  python3 -I scripts/portfixes.py record LABEL    census again; each src/ finding not in the baseline is appended to
                                                  config/port_fixes.tsv (with the commit that last touched its file since the
                                                  baseline) and the list is committed `port: fixes list after LABEL`; the
                                                  baseline becomes the current state. No baseline: takes one, records nothing.

Findings: `scripts/passthrough_census.py --keys` (the kinds --check gates, known or not), and the port checks of the src/ units
committed since the baseline (scripts/portunit.py: port-compile, the unit compiled alone with the port's flags; port-recomp-dup,
port-host-dup, a function the platform layer already runs; port-verified-replaced, an attempt row the match supersedes), and the
EE hardware census (scripts/hwcensus.py: a raw register literal include/ee_hw.h names is rewritten through EE_HW_R32/EE_HW_W32 and
committed when fn.py check gives MATCH; hw-raw/hw-computed rows for what is left). Only src/ (matched code: what the port
compiles); attempts in nonmatching/ are not port fixes yet. A finding already listed (same unit, function, kind, subject) is not
appended again. Exit 0, also when nothing was found; 2 when the census itself fails (the caller logs it and goes on).
config/port_fixes.tsv: date, label, commit, unit, function, kind, subject, detail, status (open; set by hand to fixed/known/... ).
Fix a row in the C (the real parameter or return) or with include/port.h marks, or review it into config/passthrough_known.tsv."""
import datetime, json, os, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import portunit

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
B = os.path.join(R, 'build', 'portfixes', 'baseline.json')
L = os.path.join(R, 'config', 'port_fixes.tsv')
HDR = '# date\tlabel\tcommit\tunit\tfunction\tkind\tsubject\tdetail\tstatus : new pass-through and port-check findings of committed matches (scripts/portfixes.py)\n'

def sh(a): return subprocess.run(a, cwd=R, capture_output=True, text=True)

def census():
    r = sh([sys.executable, '-I', 'scripts/passthrough_census.py', '--keys'])
    if r.returncode: raise RuntimeError('passthrough_census.py --keys failed: ' + (r.stderr or r.stdout)[-400:])
    out = {}
    for l in r.stdout.splitlines():
        c = l.split('\t')
        if len(c) >= 5: out[tuple(c[:4])] = c[4]
    return out

def head(): return sh(['git', 'rev-parse', 'HEAD']).stdout.strip()

def hw_findings(label):
    """EE hardware census of src/ (scripts/hwcensus.py --keys). A raw literal of a register include/ee_hw.h names is rewritten
    through EE_HW_R32/EE_HW_W32 (hwcensus.py --fix), kept only when fn.py check gives MATCH, and committed `port: EE_HW
    spelling in UNIT`; a failed rewrite is restored. What is left (no name, a symbol, computed, bytes changed) is returned as
    findings {(path, function, kind, subject): detail} for the list. A raw access is a bad memory access in the port (0x31B5E0
    at frame 3824 of the Practice route, 2026-12-28): this is the step that keeps one from landing unnoticed."""
    def keys():
        r = sh([sys.executable, '-I', 'scripts/hwcensus.py', '--keys'])
        if r.returncode: raise RuntimeError('hwcensus.py --keys failed: ' + (r.stderr or r.stdout)[-400:])
        return {tuple(c[:4]): c[4] for c in (l.split('\t') for l in r.stdout.splitlines()) if len(c) >= 5 and c[0].startswith('src/')}
    found = keys()
    for path in sorted({k[0] for k, v in found.items() if k[2] == 'hw-raw'}):
        if sh(['git', 'status', '--porcelain', '--', path]).stdout.strip(): continue      # not ours to touch
        if sh([sys.executable, '-I', 'scripts/hwcensus.py', '--fix', path]).returncode: continue
        unit = os.path.basename(path)[:-2]
        c = sh([sys.executable, '-I', 'scripts/fn.py', 'check', unit])
        if 'MATCH: image is byte-identical' in c.stdout:
            sh(['git', 'add', path])
            r = sh(['git', 'commit', '-q', '-m', 'port: EE_HW spelling in %s after %s (raw hardware address; scripts/hwcensus.py --fix, '
                    'fn.py check MATCH)\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>' % (unit, label), '--', path])
            print('portfixes: %s: raw hardware access rewritten through EE_HW_*%s' % (unit, '' if not r.returncode else ' (commit failed: %s)' % (r.stderr or r.stdout)[-200:]))
        else:
            sh(['git', 'checkout', '--', path]); sh(['make', '-s', 'verify'])
            print('portfixes: %s: EE_HW rewrite changed the bytes, restored; listed' % unit)
    return keys()

def save(keys):
    os.makedirs(os.path.dirname(B), exist_ok=True)
    json.dump({'head': head(), 'keys': sorted(keys)}, open(B, 'w'))

def listed():
    if not os.path.exists(L): return set()
    return {tuple(c[3:7]) for c in (l.rstrip('\n').split('\t') for l in open(L) if not l.startswith('#')) if len(c) >= 7}

def record(label):
    if not os.path.exists(B): save(census()); print('portfixes: no baseline, took one'); return 0
    base = json.load(open(B)); cur = census()
    new = [k for k in sorted(set(cur) - {tuple(k) for k in base['keys']}) if k[0].startswith('src/') and k not in listed()]
    if base.get('head'):                                       # port checks of the src/ units committed since the baseline
        try: pu = portunit.units_findings(base['head'])
        except Exception as e: print('portfixes: port unit checks failed: %s' % e); pu = {}
        for k, v in sorted(pu.items()):
            if k not in listed() and k not in new: new.append(k); cur[k] = v
    try: hw = hw_findings(label)
    except Exception as e: print('portfixes: hardware census failed: %s' % e); hw = {}
    for k, v in sorted(hw.items()):
        if k not in listed() and k not in new: new.append(k); cur[k] = v
    if new and sh(['git', 'status', '--porcelain', '--', 'config/port_fixes.tsv']).stdout.strip():
        print('portfixes: config/port_fixes.tsv has uncommitted changes, not recording (baseline kept)'); return 2
    rows = []
    for k in new:
        c = sh(['git', 'log', '-1', '--format=%h', '%s..HEAD' % base['head'], '--', k[0]]).stdout.strip() if base.get('head') else ''
        rows.append('\t'.join([datetime.date.today().isoformat(), label, c or '-'] + list(k) + [cur[k], 'open']) + '\n')
    if rows:
        new_file = not os.path.exists(L)
        with open(L, 'a') as f:
            if new_file: f.write(HDR)
            f.writelines(rows)
        sh(['git', 'add', 'config/port_fixes.tsv'])
        r = sh(['git', 'commit', '-q', '-m', 'port: fixes list after %s (%d new finding%s)\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>'
                % (label, len(rows), '' if len(rows) == 1 else 's'), '--', 'config/port_fixes.tsv'])
        if r.returncode: print('portfixes: commit failed: ' + (r.stderr or r.stdout)[-300:]); return 2
        for x in rows: print('portfixes: NEW ' + '\t'.join(x.split('\t')[2:8]))
    save({k: v for k, v in cur.items() if not k[2].startswith(('port-', 'hw-'))})   # census keys only: the unit checks look at commits
    print('portfixes: %s: %d new finding%s' % (label, len(rows), '' if len(rows) == 1 else 's'))
    return 0

if __name__ == '__main__':
    a = sys.argv[1:]
    try:
        if a == ['baseline']: save(census()); sys.exit(0)
        if len(a) == 2 and a[0] == 'record': sys.exit(record(a[1]))
    except RuntimeError as e: print('portfixes: ' + str(e)); sys.exit(2)
    print(__doc__); sys.exit(2)
