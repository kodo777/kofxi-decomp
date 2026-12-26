#!/bin/bash
# Test: the port-row guard (scripts/portguard.py, batch.sh run_item after make verify; docs/TOOLS.md 'Port-row guard').
#   scripts/test-portguard.sh   (~1 min, CPU only; a throwaway worktree in build/scratch/pguard; the main checkout is never touched)
# The unit is picked at runtime by property (no fixed address: rows match and lose their port rows): an open queue row with a
# saved attempt and a port_verified row (a mipsdiff method) whose stored recipe has every base image here, the attempt defining the
# function once as `TYPE FUN_x(...)` with TYPE void, an integer type or float; the cheapest recipe (fewest runs) first. None: FAIL.
# Checks, each from the same start commit:
#   1. a behaviour change committed as an agent would (the function's body replaced by a stub that does nothing, or returns a
#      constant; the original renamed and kept; queue % raised): rejected; the attempt, queue_pct.tsv and
#      the port tables are back as at the start, the row note says "higher score rejected: behaviour differs", build/rejected/ holds
#      the attempt and a summary with the differences;
#   2. a change without a behaviour change (a comment): stands, the recheck commit `port: recheck after 0x330970` follows;
#   3. an unchanged attempt: nothing runs, no commit.
# Exit 3: skipped (the checkout has no mipsdiff base images, build/mipsdiff/argdump: they are local, never in git).
ROOT=$(cd "$(dirname "$0")/.." && pwd); cd "$ROOT" || exit 2
WT=$ROOT/build/scratch/pguard; BR=test-pguard-$$
fail=0; ok() { echo "  PASS: $*"; }; bad() { echo "  FAIL: $*"; fail=1; }
[ -d build/mipsdiff/argdump ] || { echo "# port guard: skipped (no build/mipsdiff/argdump in this checkout)"; exit 3; }
cleanup() { cd "$ROOT" && git worktree remove --force "$WT" 2>/dev/null; git branch -D "$BR" >/dev/null 2>&1; rm -f "$WT.excl"; }
trap cleanup EXIT; [ -n "$PG_KEEP" ] && trap - EXIT
cleanup; mkdir -p build/scratch
git worktree add -q -b "$BR" "$WT" HEAD || exit 2
cd "$WT" || exit 2
[ "$(git rev-parse --show-toplevel)" = "$WT" ] || { echo "not in the test worktree"; exit 2; }
"$ROOT/scripts/wt_setup.sh" "$WT" --src "$ROOT" --no-build >/dev/null || exit 2
make build/labels.json >/dev/null 2>&1 || { echo "labels.json failed"; exit 2; }
printf '.venv\nanalysis\norig\ntools/bin\ntools/dl\ntools/mwccgap\ntools/wibo\ntools/compilers/*\n!tools/compilers/.gitkeep\n' > "$WT.excl"
export GIT_CONFIG_COUNT=1 GIT_CONFIG_KEY_0=core.excludesFile GIT_CONFIG_VALUE_0="$WT.excl"
for f in scripts/portguard.py scripts/mipsdiff/mipsdiff.py config/port_unreachable.tsv; do cp "$ROOT/$f" "$f"; done
git add -A scripts config >/dev/null 2>&1; git commit -q -m "test: tools under test" >/dev/null 2>&1
pick=$(python3 -I - <<'PY'
import os, re
OPEN = {'todo', 'retry', 'failed', 'parked', 'deferred', 'blocked'}
st = {}
for l in open('docs/QUEUE.md'):
    c = [x.strip() for x in l.split('|')]
    if len(c) > 9 and c[2].startswith('0x'): st[int(c[2], 16)] = c[8]
meth = {l.split('\t')[0]: l.split('\t')[1] for l in open('config/port_verified.tsv') if not l.startswith('#') and l.strip()}
cand = []
for l in open('config/port_recipes.tsv'):
    if l.startswith('#') or not l.strip(): continue
    k, _, args = (l.rstrip('\n').split('\t') + ['', ''])[:3]
    m = re.fullmatch(r'fun_([0-9a-f]{8})', k)
    if not m or not meth.get(k, '').startswith('mipsdiff'): continue
    a = int(m.group(1), 16)
    if st.get(a) not in OPEN or os.path.exists('src/%s.c' % k) or not os.path.exists('nonmatching/%s.c' % k): continue
    bases = re.findall(r'--base (\S+)', args)
    if not bases or not all(os.path.exists(b) for b in bases): continue
    src = open('nonmatching/%s.c' % k).read()
    d = re.search(r'^((?:unsigned |signed )?(?:void|int|short|char|long|float)) FUN_%08x\(([^()]*)\)\s*\n\{' % a, src, re.M)
    if not d or '...' in d.group(2) or len(re.findall(r'^\w[^\n]* FUN_%08x\(' % a, src, re.M)) != 1: continue
    runs = int((re.search(r'--runs (\d+)', args) or [0, 10 ** 9])[1])
    cand.append((runs, a, k, d.group(1), d.group(2).strip() or 'void'))
if cand:
    r, a, k, t, pl = sorted(cand)[0]
    print('0x%x\t%s\t%s\t%s\t%d' % (a, k, t, pl, len(cand)))
PY
)
[ -n "$pick" ] || { bad "no unit qualifies (an open row with a saved attempt, a port_verified mipsdiff row and its base images here)"; exit 1; }
IFS=$'\t' read -r A U RT PL NC <<< "$pick"; F=$(printf 'FUN_%08x' "$A"); AX=$(printf '0x%X' "$A")
echo "    | unit $U ($F, $RT, recipe $(grep -P "^$U\t" config/port_recipes.tsv | grep -oE -- '--runs [0-9]+' || echo 'default runs'); $NC qualified)"
T0=$(git rev-parse HEAD)
# 1. behaviour change: the original renamed (kept), a stub with its signature that does nothing or returns a constant
case "$RT" in void) STUB='{ }';; float) STUB='{ return 0.5f; }';; *) STUB='{ return 0x5A5; }';; esac
python3 -I - "nonmatching/$U.c" "$F" "$RT" "$PL" "$STUB" <<'PY'
import re, sys
p, f, t, pl, stub = sys.argv[1:]
s = open(p).read()
s, n = re.subn(r'^(%s) %s\(' % (re.escape(t), f), r'\1 %s_untested(' % f, s, count=1, flags=re.M)
assert n == 1
open(p, 'w').write(s + '\n/* test: behaviour change */\n%s %s(%s) %s\n' % (t, f, pl, stub))
PY
sed -i -E "s/^($A\t).*/\199.0/I" config/queue_pct.tsv
git add nonmatching/$U.c config/queue_pct.tsv; git commit -q -m "wip: test agent change"
o=$(python3 -I scripts/portguard.py "$T0" "$A"); rc=$?
[ $rc = 0 ] && echo "$o" | grep -qE "change REJECTED \([1-9][0-9]* differences\)" && ok "1: behaviour change rejected ($(echo "$o" | grep -o '([0-9]* differences)'))" || bad "1: not rejected (exit $rc): $o"
for f in nonmatching/$U.c config/queue_pct.tsv config/port_verified.tsv config/port_pending.tsv config/port_uninit.tsv config/port_recipes.tsv; do
  git diff --quiet "$T0" -- "$f" && ok "1: $f as at the start" || bad "1: $f differs from the start"; done
grep -q "| $A | .*higher score rejected: behaviour differs" docs/QUEUE.md && ok "1: row note" || bad "1: no row note"
r=$(ls build/rejected/*-$U.c 2>/dev/null | head -1)
[ -n "$r" ] && grep -q "test: behaviour change" "$r" && grep -q "DIFFERENCE" "${r%.c}.txt" && ok "1: rejected attempt and summary in build/rejected/" || bad "1: build/rejected/ incomplete"
git log -1 --format=%s | grep -q "^port: $AX change rejected" && ok "1: rejection commit" || bad "1: last commit: $(git log -1 --format=%s)"
[ -z "$(git status --porcelain)" ] && ok "1: tree clean" || bad "1: tree dirty: $(git status --short | head -3)"
# 2. no behaviour change
git reset -q --hard "$T0"; rm -rf build/rejected
sed -i "0,/^$RT $F(/s//\/* test comment *\/\n$RT $F(/" nonmatching/$U.c
git add nonmatching/$U.c; git commit -q -m "wip: harmless"; H=$(git rev-parse HEAD)
o=$(python3 -I scripts/portguard.py "$T0" "$A"); rc=$?
[ $rc = 0 ] && echo "$o" | grep -q "behaviour unchanged" && grep -q "test comment" nonmatching/$U.c && ok "2: harmless change stands" || bad "2: (exit $rc) $o"
git log -1 --format=%s | grep -q "^port: recheck after $AX" && ok "2: recheck commit" || bad "2: last commit: $(git log -1 --format=%s)"
[ ! -d build/rejected ] && [ -z "$(git status --porcelain)" ] && ok "2: nothing rejected, tree clean" || bad "2: rejected/ or dirty tree"
# 3. unchanged attempt
git reset -q --hard "$T0"
o=$(python3 -I scripts/portguard.py "$T0" "$A"); rc=$?
[ $rc = 0 ] && [ -z "$o" ] && [ "$(git rev-parse HEAD)" = "$T0" ] && ok "3: unchanged attempt: nothing done" || bad "3: (exit $rc) [$o]"
[ $fail = 0 ] && echo "# port guard: ALL PASS" || echo "# port guard: SOME FAILED"
exit $fail
