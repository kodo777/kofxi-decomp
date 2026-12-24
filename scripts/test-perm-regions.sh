#!/bin/bash
# Test: PERM regions (include/perm.h, scripts/permregions.py, docs/TOOLS.md 'PERM regions').
#   scripts/test-perm-regions.sh   (CPU only; a throwaway worktree in build/scratch/ppreg; the main checkout is never touched)
# Unit fun_0032d170 (scene_GamePlayLoadCommonPack), made a nonmatching attempt again (fn.py fail), then marked: #include "perm.h" and
# its call statement in PERM_RANDOMIZE(...). Checks:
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
# build inputs from the main checkout (read-only symlinks; build outputs, asm, assets copied), as test-batch.sh provision() does
ln -s "$ROOT/orig" orig; [ -e "$ROOT/analysis" ] && ln -s "$ROOT/analysis" analysis; ln -s "$ROOT/.venv" .venv
for d in bin dl mwccgap wibo; do [ -e "$ROOT/tools/$d" ] && ln -s "$ROOT/tools/$d" "tools/$d"; done
for c in "$ROOT"/tools/compilers/*; do b=$(basename "$c"); [ "$b" = .gitkeep ] || [ -e "tools/compilers/$b" ] || ln -s "$c" "tools/compilers/$b"; done
mkdir -p build; for f in "$ROOT"/build/*; do b=$(basename "$f")
  case "$b" in permuter|permuter_seeds|permuter_queue.tsv|test-batch|stray|scratch|batch.lock) continue;; esac
  [ -e "$f/.git" ] && continue; cp -r --reflink=auto "$f" build/; done
for d in asm assets; do cp -r --reflink=auto "$ROOT/$d" "$d"; done; cp "$ROOT/include/macro.inc" include/
printf '.venv\nanalysis\norig\ntools/bin\ntools/dl\ntools/mwccgap\ntools/wibo\ntools/compilers/*\n!tools/compilers/.gitkeep\n' > "$WT.excl"
export GIT_CONFIG_COUNT=1 GIT_CONFIG_KEY_0=core.excludesFile GIT_CONFIG_VALUE_0="$WT.excl"
for f in scripts/permregions.py scripts/permport.py scripts/permute_setup.py include/perm.h; do cp "$ROOT/$f" "$f"; done
git add scripts include/perm.h; git commit -qm "test: perm region tools" 2>/dev/null
[ -z "$(git status --porcelain)" ] || { echo "worktree not clean:"; git status --short | head; exit 2; }
python3 -I scripts/permregions.py --test >/dev/null && ok "permregions self-test" || bad "permregions self-test"

U=fun_0032d170; P=build/permuter/FUN_0032d170
python3 -I scripts/fn.py fail $U "test: perm regions" >/dev/null 2>&1; [ -f nonmatching/$U.c ] || { bad "fn.py fail"; exit 1; }
python3 - "$U" <<'PY'
import sys; u = sys.argv[1]; p = 'nonmatching/%s.c' % u; s = open(p).read()
o = '    g_1dcf368 = file_loadCompressedToNewBlock(g_fightPackPaths + g_settings.arcadeMode * 20, 0x400000);\n'
assert s.count(o) == 1
s = s.replace('#include "symbols.h"\n', '#include "symbols.h"\n#include "perm.h"\n', 1).replace(o, '    PERM_RANDOMIZE(\n' + o + '    )\n')
open(p, 'w').write(s)
PY
git add -A src nonmatching config docs; git commit -qm "test: mark $U"
python3 -I scripts/fn.py start 0x32d170 >/dev/null 2>&1; cp nonmatching/$U.c src/$U.c
python3 -I scripts/fn.py check $U 2>&1 | grep -q 'match 100.0%' && ok "marked attempt compiles to the same code (100%)" || bad "marked attempt does not match"
git checkout -q -- config docs 2>/dev/null; rm -f src/$U.c; make -s split >/dev/null 2>&1
mkdir -p build/target; [ -f build/target/$U.o ] || cp "$ROOT/build/target/$U.o" build/target/
python3 -I scripts/permute_setup.py FUN_0032d170 $U >/dev/null 2>&1
grep -q 'PERM_RANDOMIZE' $P/base.c && ok "permute_setup: base.c keeps the mark" || { bad "mark lost in base.c"; head -20 $P/base.c; }
mkdir -p build/permuter_seeds; S=build/permuter_seeds/FUN_0032d170.c; gcc -E -P -D__MWERKS__ -Isrc -Iinclude -x c nonmatching/$U.c > $S; echo 0 > $S.since
m=$(python3 -I scripts/permute_setup.py FUN_0032d170 $U $S 2>&1 >/dev/null)
echo "$m" | grep -q 'seed .* not used' && grep -q 'PERM_RANDOMIZE' $P/base.c && ok "permute_setup: seed ignored for a marked attempt" || bad "seed used despite marks ($m)"
rm -f $S $S.since
mkdir -p $P/output-0-1; gcc -E -P -D__MWERKS__ -Isrc -Iinclude -x c nonmatching/$U.c > $P/output-0-1/source.c   # what the permuter prints: no marks
[ -z "$(git status --porcelain)" ] || { bad "tree not clean before the port"; git status --short | head; }
r=$(python3 -I scripts/permport.py 0x32D170 2>&1); echo "    port: $r"
git log -1 --format=%s | grep -q 'match: FUN_0032d170 (0x32D170) via permuter' && ok "ported and committed" || bad "not ported"
[ -f src/$U.c ] && ! grep -q 'PERM_RANDOMIZE\|perm\.h' src/$U.c && ok "committed src/ unit has no mark and no perm.h include" || { bad "marks left in src/"; cat src/$U.c; }
make -s verify | grep -q MATCH && ok "make verify MATCH after the port" || bad "verify after the port"
[ -z "$(git status --porcelain)" ] && ok "tree clean after the port" || { bad "tree not clean after the port"; git status --short; }
[ "$fail" = 0 ] && echo "ALL PASS (PERM regions)" || echo "FAILED"
exit $fail
