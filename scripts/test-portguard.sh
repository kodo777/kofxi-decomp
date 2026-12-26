#!/bin/bash
# Test: the port-row guard (scripts/portguard.py, batch.sh run_item after make verify; docs/TOOLS.md 'Port-row guard').
#   scripts/test-portguard.sh   (~1 min, CPU only; a throwaway worktree in build/scratch/pguard; the main checkout is never touched)
# The unit is picked at runtime by property (scripts/tb_pick.py pguard; no fixed address: rows match and lose their port rows): an open
# queue row with a saved attempt and a port_verified mipsdiff row whose recipe has its base images here; none qualifies: FAIL.
# Checks, each from the same start commit:
#   1. a behaviour change committed as an agent would (the function's body replaced in place by a stub that does nothing, or
#      returns a constant; queue % raised): rejected; the attempt, queue_pct.tsv and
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
for f in scripts/portguard.py scripts/mipsdiff/mipsdiff.py scripts/tb_pick.py config/port_unreachable.tsv; do cp "$ROOT/$f" "$f"; done
git add -A scripts config >/dev/null 2>&1; git commit -q -m "test: tools under test" >/dev/null 2>&1
pick=$(python3 -I scripts/tb_pick.py pguard) || { bad "no unit qualifies: $(python3 -I scripts/tb_pick.py pguard 2>&1 >/dev/null)"; exit 1; }
IFS=$'\t' read -r A U F RT PL NC <<< "$pick"; AX=$(printf '0x%X' "$A")
echo "    | unit $U ($F, $RT, recipe $(grep -P "^$U\t" config/port_recipes.tsv | grep -oE -- '--runs [0-9]+' || echo 'default runs'); $NC qualified)"
T0=$(git rev-parse HEAD)
# 1. behaviour change: the definition's body replaced in place by a stub (nothing, or a constant returned); prototypes untouched
case "$RT" in void) STUB='';; float) STUB='return 0.5f;';; *) STUB='return 0x5A5;';; esac
python3 -I - "nonmatching/$U.c" "$F" "$RT" "$STUB" <<'PY'
import re, sys
p, f, t, stub = sys.argv[1:]
s = open(p).read()
m = re.search(r'^%s %s\([^()]*\)\s*\n\{' % (re.escape(t), f), s, re.M)   # the definition (not a prototype)
assert m, 'definition of %s not found' % f
i, depth = m.end(), 1
while depth:                                     # its closing brace: braces in comments, strings and char literals skipped
    c = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[{}]', re.S).search(s, i)
    assert c, 'unbalanced braces in %s' % f
    i = c.end()
    if c.group(0) == '{': depth += 1
    elif c.group(0) == '}': depth -= 1
open(p, 'w').write(s[:m.end()] + '\n    /* test: behaviour change */ ' + stub + '\n}' + s[i:])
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
