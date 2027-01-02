"""Which scripts/test-batch.sh scenario groups a change needs (quick mode).
  python3 -I scripts/tb_groups.py [--base REF]   -> prints `all`, `none` or a comma list of groups on stdout, the reasons on stderr
Changed files = `git diff --name-only BASE HEAD`. BASE: --base REF; on a branch other than master, its merge-base with master; on master,
the commit of the last full pass (build/test-batch/last_full.txt, written by test-batch.sh --full when everything passed). No usable base
(no full pass recorded, or that commit is not an ancestor of HEAD) -> all.
Mapping: MAP below (a script -> the groups that exercise it). scripts/test-batch.sh itself: each changed hunk -> the group block that holds it
(`if tb_group NAME; then` ... `fi  # NAME`); a change outside every block (shared setup, helpers) -> all. Another file under scripts/,
patches/ or tools/, or the Makefile -> all (unknown to the map: safer to run everything). Other files (src/, docs/, config/, ...) need no
test-batch scenario.
Self-checks: scripts/hwfloat/ (the real-hardware float harness, not used by any batch) needs no scenario; a change there, or to
scripts/mipsdiff/ee.py, scripts/mipsdiff/eetable.py, scripts/eefloat_table_c.py, config/hwfloat_known.tsv, config/eefloat_table.txt,
port/ps2rt/eefloat.c or scripts/eefloat_test.py, asks for scripts/hwfloat/selfcheck.py instead (~5 s). The self-checks a change
needs are written to build/test-batch/selfchecks (one name per line), which test-batch.sh reads in quick mode."""
import os, re, subprocess, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
GROUPS = ['stray', 'restart', 'alias', 'permok', 'parked', 'merge', 'auth', 'overnight', 'permute', 'guards', 'naming', 'members', 'readtier', 'doccommit', 'portfix']
BATCH = [g for g in GROUPS if g != 'permute']   # every group that runs batch.sh (guards: its stale batch.lock check)
MAP = {
    'scripts/batch.sh': BATCH, 'scripts/fn.py': BATCH, 'scripts/similar.py': BATCH,   # similar.py: fn.py info / brief (the parked-tier prompt)
    'scripts/overnight.sh': ['overnight'],
    'scripts/permute_only.sh': ['permute', 'overnight'], 'scripts/permute_all.sh': ['permute'], 'scripts/parked_perm.py': ['permute'],
    'scripts/nightly.sh': ['permute'],
    'scripts/mergetier.py': ['merge'], 'scripts/filemerge.py': ['merge'], 'scripts/rangejoin.py': ['merge'],
    'scripts/authcheck.py': ['auth', 'overnight'],
    'scripts/structguard.py': ['alias'],
    'scripts/naming.py': ['naming', 'overnight'], 'scripts/membername.py': ['members', 'overnight'], 'scripts/structtier.py': ['readtier', 'overnight'], 'scripts/permcleantier.py': ['readtier', 'overnight'], 'scripts/tb_tierstub.py': ['readtier', 'overnight'],
    'config/nightly_tiers.tsv': ['overnight'],   # all_empty's tier list (every tier's peek; the all-empty scenario's empty commands)
    'scripts/layoutcheck.py': ['readtier'], 'scripts/permclean.py': ['readtier'], 'scripts/fntrace.py': ['naming'], 'config/naming_fixes.tsv': ['naming'],
    'scripts/progress.py': ['parked'], 'scripts/diffkind.py': ['restart', 'parked', 'permute'],
    'scripts/claimcheck.py': ['parked'], 'scripts/colortier.py': ['parked', 'permute'], 'scripts/trysrc.py': ['parked'],   # pre-flight hooks tested in parked
    'scripts/permport.py': ['stray'],          # runs in every pre-flight; the stray group is the cheapest full pre-flight
    'scripts/ignoreguard.sh': ['guards'],     # batch.sh pre-flight and the pre-commit hook
    'scripts/hooks/pre-commit': ['guards'],
    'scripts/renamelog.py': ['stray', 'naming', 'members'],   # permport (pre-flight), fn.py rename (naming), membername.py (members)
    'scripts/test-permport-rename.sh': [],     # its own worktree test, no batch scenario
    'scripts/test-perm-regions.sh': [],       # its own worktree test, no batch scenario
    'scripts/permregions.py': ['stray'],       # imported by permport.py (every pre-flight)
    'scripts/mipsdiff/fixup.py': [],           # its self-test and check run in every pass
    'scripts/tb_groups.py': ['guards'],
    'scripts/portfixes.py': ['portfix', 'overnight'],
    'scripts/portguard.py': [],               # scripts/test-portguard.sh, run by every test-batch pass
    'scripts/tb_pick.py': ['parked'],          # test fixtures by property: colortier (group parked); test-portguard.sh runs every pass
    'scripts/test-portguard.sh': [],   # batch.sh's post-commit step (overnight: permute_only.sh's colortier)
    'scripts/portunit.py': ['portfix', 'overnight'],    # its port checks of committed units
    'scripts/turnguard.py': ['guards'], 'scripts/commitguard.py': ['guards'], '.claude/settings.json': ['guards'],   # the turn guard hook
    'scripts/regen_check.sh': [],   # run by test-batch.sh itself on every pass
    'scripts/mipsdiff/eetable.py': ['portfix'],   # the float table: ee.py's FPU results (port-row rechecks), eefloat.c's C copy
    'scripts/eefloat_table_c.py': [], 'scripts/fdivcensus.py': [], 'scripts/eefloat_misses.py': [], 'scripts/randfloat_check.py': [], 'scripts/rolltest.py': [],   # native-fight's miss report; the rand_unitFloat check   # the float table's C generator (eefloat_test.py) and the divider census
    'scripts/irqreach.py': [], 'scripts/hwcensus.py': ['portfix'], 'scripts/portdet.sh': [], 'scripts/permstats.py': [], 'scripts/permstatus.py': [], 'scripts/dumpscripts.py': [], 'scripts/parked_rescore.py': [], 'scripts/parked_survey.py': [], 'scripts/optsweep.py': [], 'scripts/fpu_census.py': [], 'scripts/fnstat/fnstat.py': [], 'scripts/fnstat/pine.py': [], 'scripts/fnstat/batch.py': [], 'scripts/fnstat/targets.tsv': [], 'scripts/fnstat/rt/ps2lib.c': [], 'scripts/fnstat/rt/rt.c': [], 'scripts/fnstat/rt/prelude.h': [], 'scripts/fpu_roundcheck.py': [], 'scripts/passthrough_census.py': ['portfix'], 'scripts/sqcensus.py': [], 'scripts/explain.py': [], 'scripts/calibrate.py': [], 'scripts/explain_all.py': [], 'scripts/colorsolve.py': ['parked'], 'scripts/slotcorpus.py': [], 'scripts/nativecheck.py': [], 'scripts/ubprobe.py': [], 'scripts/mipsdiff/mipsdiff.py': ['portfix'], 'scripts/portstale.py': ['portfix'], 'scripts/mipsdiff/ee.py': ['portfix'], 'scripts/mipsdiff/vu0_test.py': ['portfix'], 'scripts/recomp.py': [],  # run by test-batch.sh itself on every pass, no scenario
}
def git(*a): return subprocess.run(['git', *a], capture_output=True, text=True)
def say(*a): print(*a, file=sys.stderr)
SELF = set()      # self-checks the change needs (build/test-batch/selfchecks)
def out(x):
    os.makedirs('build/test-batch', exist_ok=True)
    open('build/test-batch/selfchecks', 'w').write(''.join(c + '\n' for c in sorted(SELF)))
    print(x); sys.exit(0)

args = sys.argv[1:]
if args and (args[0] != '--base' or len(args) != 2): sys.exit(__doc__)
base = args[1] if args else None
if not base:
    br = git('rev-parse', '--abbrev-ref', 'HEAD').stdout.strip()
    if br not in ('master', 'HEAD'):
        base = git('merge-base', 'master', 'HEAD').stdout.strip(); say('base: merge-base of %s with master (%s)' % (br, base[:9]))
    else:
        f = 'build/test-batch/last_full.txt'
        base = open(f).read().split()[0] if os.path.exists(f) else ''
        if not base: say('no full pass recorded (build/test-batch/last_full.txt): all'); out('all')
        say('base: last full pass %s' % open(f).read().strip())
if git('merge-base', '--is-ancestor', base, 'HEAD').returncode:
    say('base %s is not an ancestor of HEAD: all' % base[:9]); out('all')
files = [f for f in git('diff', '--name-only', base, 'HEAD').stdout.split('\n') if f]
need = set()
for f in files:
    if f in ('scripts/mipsdiff/ee.py', 'config/hwfloat_known.tsv', 'scripts/mipsdiff/eetable.py', 'scripts/eefloat_table_c.py', 'config/eefloat_table.txt'): SELF.add('hwfloat')   # ee.py moves the harness's known counts
    if f == 'port/ps2rt/eefloat.c': SELF.add('hwfloat')   # the port's EE-exact floats mirror ee.py: the self-check runs eefloat_test.py
    if f == 'scripts/test-batch.sh':
        lines = open(f).read().split('\n'); owner = [None] * (len(lines) + 2); cur = None
        for i, l in enumerate(lines, 1):
            m = re.match(r'if tb_group (\w+); then', l)
            if m: cur = m.group(1)
            owner[i] = cur
            if re.match(r'fi  # \w+$', l): cur = None
        hunks = re.findall(r'^@@ -\S+ \+(\d+)(?:,(\d+))? @@', git('diff', '-U0', base, 'HEAD', '--', f).stdout, re.M)
        gs = set()
        for s, n in hunks:
            s, n = int(s), int(n if n != '' else 1)
            for i in (range(s, s + n) if n else [s]):   # a pure deletion: the line after it
                g = owner[i] if i < len(owner) else None
                if g is None: say('%s: line %d is outside every scenario group (shared code): all' % (f, i)); out('all')
                gs.add(g)
        say('%s: changed in groups %s' % (f, ','.join(sorted(gs)))); need |= gs
    elif f.startswith('scripts/hwfloat/'):     # the hardware float harness: no batch uses it; its own self-check instead
        say('%s -> no scenario, hwfloat self-check' % f); SELF.add('hwfloat')
    elif f == 'scripts/eefloat_test.py':       # the exact-float library's test: part of the hwfloat self-check, no batch uses it
        say('%s -> no scenario, hwfloat self-check' % f); SELF.add('hwfloat')
    elif f.startswith('patches/mwcc-diag/'):   # the diagnostic native's patches: built outside the repo, used by explain.py only
        say('%s -> no scenario' % f)
    elif f in MAP:
        say('%s -> %s' % (f, ','.join(MAP[f]) or 'no scenario')); need |= set(MAP[f])
    elif f.startswith(('scripts/', 'patches/', 'tools/')) or f == 'Makefile':
        say('%s: not in the scripts -> scenarios map: all' % f); out('all')
if not need: say('%d file(s) changed since the base, none exercised by test-batch' % len(files)); out('none')
out(','.join(g for g in GROUPS if g in need))
