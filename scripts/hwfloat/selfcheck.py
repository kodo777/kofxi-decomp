#!/usr/bin/env python3
"""Self-check of the real-hardware float harness (docs/PORT.md 'Real-hardware float test harness'), ~15 s, no emulator.

    python3 -I scripts/hwfloat/selfcheck.py            check; exit 0 ok, 1 failed, 3 skipped (a prerequisite missing: named)
    python3 -I scripts/hwfloat/selfcheck.py --record [RESULT]   after a deliberate change: write config/hwfloat_known.tsv from the
                                                         current state, against RESULT (default: the latest hardware result
                                                         build/hwfloat/results/hw-*.bin, else the latest pcsx2-*.bin)

Run by scripts/test-batch.sh (quick mode when scripts/hwfloat/ or scripts/mipsdiff/ee.py changed, and every full run). Checks:
  1. gen.py's address scan is clean and its case-list hash (stub sources + every case) is the recorded one: a change of the
     case list is an explicit --record (and then needs new runs: pcsx2run.py, and the console for a hardware result).
  2. build/hwfloat/cases.bin was built from that case list (its case_hash.txt), so the stored results belong to it.
  3. ee.py on every case (compare.py model, into a scratch file) against the stored result the record names (the hardware run
     since 2026-12-28; PCSX2 before) gives the recorded same /
     differ / no-model counts per group: an ee.py or compare.py change that moves a count must be recorded on purpose.
  4. port/ps2rt/eefloat.c (the port's EE-exact floats, docs/PORT.md 'Exact floats') still equals ee.py: scripts/eefloat_test.py.
  5. against a hardware result: every record where the hardware and ee.py differ meets at least one VU_EDGE rule that is not
     validated (ee.VU0_VALIDATED_RULES), so the port-row gate cannot verify a function through a modelled-wrong path; a rule
     marked 'hardware' too early, or an operation that counts no rule, fails it (2026-12-28: 40285 differing, all explained).
Prerequisites (local, never in git): orig/SLPS_256.60, tools/ps2dev (objdump for the scan), build/hwfloat/cases.bin and the
result named in the record; missing -> exit 3 with the reason (test-batch prints it as a note).
"""
import os, subprocess, sys, tempfile
os.environ['EEFLOAT_ROLLS'] = 'none'; os.environ['EEFLOAT_TABLE'] = 'none'   # the recorded counts are the model's: ee.py and compare.py run without the float table
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(R)
sys.path.insert(0, os.path.join(R, 'scripts', 'hwfloat'))
KNOWN = 'config/hwfloat_known.tsv'
D = 'build/hwfloat'

def skip(m): print('# hwfloat selfcheck: skipped: %s' % m); sys.exit(3)
def fail(lines):
    for l in lines: print('FAIL ' + l)
    print('# hwfloat selfcheck: %d failure(s)' % len(lines)); sys.exit(1)

def known():
    k = {'groups': {}}
    for l in open(KNOWN):
        p = l.rstrip('\n').split('\t')
        if not p[0] or p[0].startswith('#'): continue
        if p[0] == 'group': k['groups'][p[1]] = tuple(int(x) for x in p[2:6])
        else: k[p[0]] = p[1]
    return k

def unexplained(C, res, model):
    """per group: records where the hardware result and the ee.py model differ while the record meets no unvalidated rule"""
    import json, struct, ee as EEM
    _, _, _, cases = C.load_cases(); _, H = C.read_result(res); _, M = C.read_result(model)
    rules = json.load(open(model + '.rules.json')); out = {}
    for c in cases:
        rec, rr = c['rec'], rules.get(str(c['id']), [])
        one = 'sweep' in c['tags'] or 'batch' in c['tags']
        for k in range(c['n']):
            info = rr[0] if one and rr else rr[k] if k < len(rr) else {}
            if 'nomodel' in info or H[c['id']][1][k * rec:(k + 1) * rec] == M[c['id']][1][k * rec:(k + 1) * rec]: continue
            if not set(info.get('rules', {})) - EEM.VU0_VALIDATED_RULES:
                g = c['name'].rsplit('.', 1)[0]; out[g] = out.get(g, 0) + 1
    return out

def main(argv):
    record = '--record' in argv
    if not os.path.exists('orig/SLPS_256.60'): skip('orig/SLPS_256.60 missing')
    if not os.path.exists('tools/ps2dev/ee/bin/mips64r5900el-ps2-elf-objdump'): skip('tools/ps2dev missing (scripts/hwfloat/build.sh --unpack)')
    with tempfile.TemporaryDirectory() as tmp:
        g = subprocess.run([sys.executable, '-I', 'scripts/hwfloat/gen.py', tmp, '--hash'], capture_output=True, text=True)
        if g.returncode: fail(['gen.py --hash (address scan or case list): ' + (g.stderr or g.stdout).strip().replace('\n', ' | ')[:400]])
        h = g.stdout.strip()
        k = known() if os.path.exists(KNOWN) else None
        if k is None and not record: fail(['%s missing: run selfcheck.py --record after a PCSX2 run' % KNOWN])
        res = ((k or {}).get('result') or (k or {}).get('pcsx2_result')) if not record else None
        if record:
            rd = os.path.join(D, 'results'); files = sorted(os.listdir(rd)) if os.path.isdir(rd) else []
            arg = [a for a in sys.argv[1:] if a != '--record']
            ch = open(os.path.join(D, 'cases.bin'), 'rb').read(32)[24:32].hex() if os.path.exists(os.path.join(D, 'cases.bin')) else ''
            def same_list(f):     # a result of the current cases.bin (header bytes 24-32: its hash)
                try: return open(f, 'rb').read(32)[24:32].hex() == ch
                except OSError: return False
            cands = arg or [os.path.join(rd, f) for f in files if f.startswith('hw-') and f.endswith('.bin') and same_list(os.path.join(rd, f))][-1:] or \
                [os.path.join(rd, f) for f in files if f.startswith('pcsx2-') and f.endswith('.bin') and same_list(os.path.join(rd, f))][-1:]
            if not cands: skip('no build/hwfloat/results/hw-*.bin or pcsx2-*.bin of the current cases.bin to record (a console run, or pcsx2run.py --close)')
            res = cands[0]
        bad = []
        if not record and h != k.get('case_hash'): bad.append('case-list hash %s, recorded %s: the cases changed; if on purpose: build.sh, pcsx2run.py --close, then selfcheck.py --record' % (h, k.get('case_hash')))
        if not os.path.exists(os.path.join(D, 'cases.bin')): skip('build/hwfloat/cases.bin missing (scripts/hwfloat/build.sh)')
        built = open(os.path.join(D, 'case_hash.txt')).read().strip() if os.path.exists(os.path.join(D, 'case_hash.txt')) else '?'
        if built != h: bad.append('build/hwfloat/cases.bin was built from case list %s, the scripts give %s: rerun build.sh (and pcsx2run.py)' % (built, h))
        if bad: fail(bad)
        if not res or not os.path.exists(res): skip('stored result %s missing' % res)
        import compare as C
        ee = os.path.join(tmp, 'eepy.bin')
        C.model(ee, quiet=True)
        groups = {}
        C.compare(res, ee, ee + '.rules.json', 0, quiet=True, result=groups)
        cur = {gname: tuple(v) for gname, v in groups.items()}
        unexpl = unexplained(C, res, ee) if os.path.basename(res).startswith('hw-') else {}
    tot = [sum(v[i] for v in cur.values()) for i in range(4)]
    if record:
        with open(KNOWN, 'w') as f:
            f.write('# scripts/hwfloat/selfcheck.py --record: the harness state test-batch checks (docs/PORT.md "Real-hardware float test harness").\n'
                    '# case_hash: gen.py --hash. result: the stored run, hardware (hw-*) or PCSX2 (build/, local). group: name, records,\n'
                    '# same, differ, no model of that result against ee.py. Rewrite only with --record, after a deliberate change.\n')
            f.write('case_hash\t%s\nresult\t%s\n' % (h, res))
            for gname, v in cur.items(): f.write('group\t%s\t%d\t%d\t%d\t%d\n' % ((gname,) + v))
        print('# hwfloat selfcheck: recorded case list %s, %s, %d groups (%d same, %d differ, %d no model)' % (h, os.path.basename(res), len(cur), tot[1], tot[2], tot[3]))
        return 0
    want = k['groups']; bad = []
    t = subprocess.run([sys.executable, '-I', 'scripts/eefloat_test.py', '20000'], capture_output=True, text=True)
    if t.returncode: bad.append('scripts/eefloat_test.py: port/ps2rt/eefloat.c differs from ee.py: ' + ' | '.join(l for l in t.stdout.split('\n') if 'differ' in l and not ' 0 differ' in l)[:400])
    for gname in sorted(set(want) | set(cur)):
        if want.get(gname) != cur.get(gname):
            bad.append('%s: records/same/differ/no model %s, recorded %s' % (gname, '/'.join(map(str, cur.get(gname, ()))) or 'absent', '/'.join(map(str, want.get(gname, ()))) or 'absent'))
    for gname, n in sorted(unexpl.items()):
        bad.append('%s: %d records differ from the hardware under validated rules only (a rule marked hardware too early, or an operation that counts no rule)' % (gname, n))
    if bad: fail(bad + (['(an ee.py or compare.py change moved these counts: if intended, selfcheck.py --record)'] if any(not x.startswith('scripts/eefloat_test.py') for x in bad) else []))
    print('# hwfloat selfcheck: case list %s, address scan clean, ee.py vs %s as recorded (%d same, %d differ, %d no model)%s, eefloat.c = ee.py' % (h, os.path.basename(res), tot[1], tot[2], tot[3], ', every difference under an open rule' if os.path.basename(res).startswith('hw-') else ''))
    return 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
