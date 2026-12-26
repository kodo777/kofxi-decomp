#!/bin/bash
# Test: PERM regions (include/perm.h, scripts/permregions.py, docs/TOOLS.md 'PERM regions').
#   scripts/test-perm-regions.sh   (CPU only; a throwaway worktree in build/scratch/ppreg; the main checkout is never touched)
# The unit is picked at runtime by property (scripts/tb_pick.py region; no fixed address): a matched one-function unit with a one-line
# call statement at the function's top level, made a nonmatching attempt again (fn.py fail), then marked: #include "perm.h" and that
# statement in PERM_RANDOMIZE(...). Checks:
#   0. permregions.py --test;
#   1. the marked attempt still compiles under CodeWarrior to the same object (fn.py start + check: 100%, the mark is the identity);
#   2. permute_setup.py: base.c keeps the mark (preprocessed with PERM_KEEP), and a seed is ignored for a marked attempt;
#   3. permport.py: a score-0 result (the permuter's output has no marks) ports, verifies and commits, and the committed src/ unit
#      has no mark and no perm.h include.
ROOT=$(cd "$(dirname "$0")/.." && pwd); cd "$ROOT" || exit 2
WT=$ROOT/build/scratch/ppreg; BR=test-ppreg-$$
fail=0; ok() { echo "  PASS: $*"; }; bad() { echo "  FAIL: $*"; fail=1; }
cleanup() { cd "$ROOT" && git worktree remove --force "$WT" 2>/dev/null; git branch -D "$BR" >/dev/null 2>&1; rm -f "$WT.excl"; }
trap cleanup EXIT
cleanup; mkdir -p build/scratch
git worktree add -q -b "$BR" "$WT" HEAD || exit 2
cd "$WT" || exit 2
[ "$(git rev-parse --show-toplevel)" = "$WT" ] || { echo "not in the test worktree"; exit 2; }
# build inputs: scripts/wt_setup.sh (symlinked tools and shared data, built from scratch; no copy of build/)
"$ROOT/scripts/wt_setup.sh" "$WT" --src "$ROOT" | sed 's/^/  /'; [ "${PIPESTATUS[0]}" = 0 ] || { echo "wt_setup.sh failed"; exit 2; }
printf '.venv\nanalysis\norig\ntools/bin\ntools/dl\ntools/mwccgap\ntools/wibo\ntools/compilers/*\n!tools/compilers/.gitkeep\n' > "$WT.excl"
export GIT_CONFIG_COUNT=1 GIT_CONFIG_KEY_0=core.excludesFile GIT_CONFIG_VALUE_0="$WT.excl"
for f in scripts/permregions.py scripts/permport.py scripts/permute_setup.py scripts/tb_pick.py include/perm.h; do cp "$ROOT/$f" "$f"; done
git add scripts include/perm.h; git commit -qm "test: perm region tools" 2>/dev/null
[ -z "$(git status --porcelain)" ] || { echo "worktree not clean:"; git status --short | head; exit 2; }
python3 -I scripts/permregions.py --test >/dev/null && ok "permregions self-test" || bad "permregions self-test"

pick=$(python3 -I scripts/tb_pick.py region) || { bad "no unit qualifies: $(python3 -I scripts/tb_pick.py region 2>&1 >/dev/null)"; exit 1; }
IFS=$'\t' read -r A U STMT NC <<< "$pick"; PF=$(printf 'FUN_%08x' "$A"); AX=$(printf '0x%X' "$A")
echo "    | unit $U, statement: $STMT ($NC qualified)"
P=build/permuter/$PF
python3 -I scripts/fn.py fail $U "test: perm regions" >/dev/null 2>&1; [ -f nonmatching/$U.c ] || { bad "fn.py fail"; exit 1; }
python3 - "$U" "$STMT" <<'PY'
import sys; u = sys.argv[1]; p = 'nonmatching/%s.c' % u; s = open(p).read()
o = '    %s\n' % sys.argv[2]
assert s.count(o) == 1
s = s.replace('#include "symbols.h"\n', '#include "symbols.h"\n#include "perm.h"\n', 1).replace(o, '    PERM_RANDOMIZE(\n' + o + '    )\n')
open(p, 'w').write(s)
PY
git add -A src nonmatching config docs; git commit -qm "test: mark $U"
python3 -I scripts/fn.py start $AX >/dev/null 2>&1; cp nonmatching/$U.c src/$U.c
python3 -I scripts/fn.py check $U 2>&1 | grep -q 'match 100.0%' && ok "marked attempt compiles to the same code (100%)" || bad "marked attempt does not match"
git checkout -q -- config docs 2>/dev/null; rm -f src/$U.c; make -s split >/dev/null 2>&1
mkdir -p build/target; [ -f build/target/$U.o ] || cp "$ROOT/build/target/$U.o" build/target/
python3 -I scripts/permute_setup.py $PF $U >/dev/null 2>&1
grep -q 'PERM_RANDOMIZE' $P/base.c && ok "permute_setup: base.c keeps the mark" || { bad "mark lost in base.c"; head -20 $P/base.c; }
mkdir -p build/permuter_seeds; S=build/permuter_seeds/$PF.c; gcc -E -P -D__MWERKS__ -Isrc -Iinclude -x c nonmatching/$U.c > $S; echo 0 > $S.since
m=$(python3 -I scripts/permute_setup.py $PF $U $S 2>&1 >/dev/null)
echo "$m" | grep -q 'seed .* not used' && grep -q 'PERM_RANDOMIZE' $P/base.c && ok "permute_setup: seed ignored for a marked attempt" || bad "seed used despite marks ($m)"
rm -f $S $S.since
mkdir -p $P/output-0-1; gcc -E -P -D__MWERKS__ -Isrc -Iinclude -x c nonmatching/$U.c > $P/output-0-1/source.c   # what the permuter prints: no marks
[ -z "$(git status --porcelain)" ] || { bad "tree not clean before the port"; git status --short | head; }
r=$(python3 -I scripts/permport.py $AX 2>&1); echo "    port: $r"
git log -1 --format=%s | grep -q "match: $PF ($AX) via permuter" && ok "ported and committed" || bad "not ported"
[ -f src/$U.c ] && ! grep -q 'PERM_RANDOMIZE\|perm\.h' src/$U.c && ok "committed src/ unit has no mark and no perm.h include" || { bad "marks left in src/"; cat src/$U.c; }
make -s verify | grep -q MATCH && ok "make verify MATCH after the port" || bad "verify after the port"
[ -z "$(git status --porcelain)" ] && ok "tree clean after the port" || { bad "tree not clean after the port"; git status --short; }
[ "$fail" = 0 ] && echo "ALL PASS (PERM regions)" || echo "FAILED"
exit $fail
