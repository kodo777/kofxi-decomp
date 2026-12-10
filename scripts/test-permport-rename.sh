#!/bin/bash
# Test: permport.py ports a permuter result written against old names (calib/rename_log.tsv, scripts/renamelog.py), and permute_setup.py
# brings a stale seed up to date.
#   scripts/test-permport-rename.sh        (CPU only; a throwaway worktree in build/scratch/pprt; the main checkout is never touched)
# The worktree is built from HEAD plus the working-tree copies of the rename tools (so it can run before they are committed).
# Unit fun_0032d170 (scene_GamePlayLoadCommonPack: a function rename, g_fightPackPaths (was g_3d1820), g_settings.arcadeMode (was opt0)):
#   1. fn.py fail -> the function is a nonmatching attempt again;
#   2. negative control: a result using a name that exists nowhere (g_doesNotExist) -> not ported, rolled back, port.log written;
#   3. a rename after the dir was made: fn.py rename g_fightPackPaths -> g_fightPackPathsTest (appends to the log), committed;
#   4. the result, as a seeded second turn leaves it (2026-12-10, 0x32C490 / 0x171810): old names from the log (FUN_0032d170, g_3d1820 ->
#      g_fightPackPaths -> g_fightPackPathsTest, g_settings.opt0), address-based names never in the log (D_1DCF368 for g_1dcf368,
#      FUN_0032cf90 for file_loadCompressedToNewBlock), a permuter helper inline_fn defined in base.c too, and `since` newer than every log
#      entry (a seed's base.c is newer than its text) -> the first try fails, the whole-history retry must port, verify and commit;
#   5. permute_setup.py with a stale seed (no <seed>.since): base.c gets the current names (else the permuter exits "Function not found",
#      0x141340) and `since` is written.
ROOT=$(cd "$(dirname "$0")/.." && pwd); cd "$ROOT" || exit 2
WT=$ROOT/build/scratch/pprt; BR=test-pprt-$$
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
for f in scripts/renamelog.py scripts/fn.py scripts/membername.py scripts/permport.py scripts/permute_setup.py calib/rename_log.tsv; do cp "$ROOT/$f" "$f"; done
git add scripts calib/rename_log.tsv; git commit -qm "test: rename tools" 2>/dev/null
[ -z "$(git status --porcelain)" ] || { echo "worktree not clean:"; git status --short | head; exit 2; }
make -s verify | grep -q MATCH && ok "baseline make verify MATCH" || { bad "baseline verify"; exit 1; }

U=fun_0032d170; F=scene_GamePlayLoadCommonPack; P=build/permuter/FUN_0032d170
T=$(cat src/$U.c)
python3 -I scripts/fn.py fail $U "test: permport rename" >/dev/null 2>&1; [ -f nonmatching/$U.c ] && ! grep -q "^$U	" config/cfiles.tsv && ok "fn.py fail: $U is a nonmatching attempt" || bad "fn.py fail"
git add -A src nonmatching config docs; git commit -qm "test: fail $U"
# the result as the permuter writes it: old names, an address-based data label and callee name, and a helper
old_text() { printf '%s\n' "$T" | sed -e "s/\b$F\b/FUN_0032d170/g" -e 's/\bg_fightPackPaths\b/g_3d1820/g' -e 's/g_settings\.arcadeMode \* 20/inline_fn(g_settings.opt0)/' \
  -e 's/\bg_1dcf368\b/D_1DCF368/g' -e 's/\bfile_loadCompressedToNewBlock\b/FUN_0032cf90/' \
  | sed -e '/^int FUN_0032d170/i inline int inline_fn(int x)\n{\n  return x * 20;\n}\n'; }
mkdir -p $P/output-0-1
old_text | sed 's/inline_fn(g_settings.opt0)/inline_fn(g_doesNotExist)/' > $P/output-0-1/source.c; old_text > $P/base.c
date +%s > $P/since
r=$(python3 -I scripts/permport.py 0x32D170 2>&1); echo "    negative: $r"
git log -1 --format=%s | grep -q 'via permuter' && bad "negative control ported" || ok "negative control (g_doesNotExist): not ported"
[ -z "$(git status --porcelain)" ] && [ -f nonmatching/$U.c ] && [ -s $P/port.log ] && grep -q 'g_doesNotExist' $P/port.log && ok "rolled back, port.log has the error" || bad "negative control left changes or no port.log"
python3 -I scripts/fn.py rename 0x3D1820 g_fightPackPathsTest likely > /dev/null 2>&1
tail -1 calib/rename_log.tsv | grep -q $'sym\tg_fightPackPaths\tg_fightPackPathsTest' && ok "fn.py rename appended to calib/rename_log.tsv" || bad "no log entry from fn.py rename"
git add -A src nonmatching calib config docs include; git commit -qm "test: rename g_fightPackPaths"
[ -z "$(git status --porcelain)" ] || { bad "tree not clean after the rename"; git status --short | head; }
old_text > $P/output-0-1/source.c
grep -q 'g_3d1820' $P/base.c && grep -q 'opt0' $P/base.c && grep -q 'D_1DCF368' $P/base.c && grep -q 'FUN_0032cf90' $P/base.c && grep -q '^inline int inline_fn' $P/base.c \
  && ok "result written with old and address-based names, helper in base.c" || bad "fake permuter result"
echo $(( $(date +%s) + 60 )) > $P/since   # newer than every entry, as a seeded base.c's mtime was
r=$(python3 -I scripts/permport.py --retry 0x32D170 2>&1); echo "    port: $r"
git log -1 --format=%s | grep -q 'match: FUN_0032d170 (0x32D170) via permuter' && ok "ported with the whole-history retry and committed" || bad "not ported"
grep -q "\b$F\b" src/$U.c && grep -q 'g_fightPackPathsTest' src/$U.c && grep -q 'g_settings.arcadeMode' src/$U.c && grep -q '\bg_1dcf368\b' src/$U.c \
  && grep -q 'file_loadCompressedToNewBlock' src/$U.c && grep -q 'static inline int scene_GamePlayLoadCommonPack_inline' src/$U.c && ! grep -q 'opt0\|g_3d1820\|D_1DCF368\|FUN_0032' src/$U.c \
  && ok "ported source has the newest names (log chain, address-based) and the helper" || { bad "names in the ported source"; cat src/$U.c; }
make -s verify | grep -q MATCH && ok "make verify MATCH after the port" || bad "verify after the port"
[ -z "$(git status --porcelain)" ] && ok "tree clean after the port" || { bad "tree not clean after the port"; git status --short; }
# 5. a stale seed through permute_setup.py
mkdir -p build/permuter_seeds; S=build/permuter_seeds/FUN_0032d170.c; old_text > $S; rm -f $S.since; mkdir -p build/target; [ -f build/target/$U.o ] || cp "$ROOT/build/target/$U.o" build/target/ 2>/dev/null
python3 -I scripts/permute_setup.py FUN_0032d170 $U $S >/dev/null 2>&1
grep -q "^int $F(" $P/base.c && grep -q 'g_fightPackPathsTest' $P/base.c && ! grep -q 'FUN_0032d170\|g_3d1820\|D_1DCF368' $P/base.c && grep -q "func_name = \"$F\"" $P/settings.toml \
  && ok "permute_setup: the stale seed's base.c has the current names" || { bad "permute_setup seed names"; grep -n 'FUN_0032\|3d1820\|D_1DCF\|fightPack' $P/base.c | head; }
[ "$(cat $P/since 2>/dev/null)" -ge "$(( $(date +%s) - 120 ))" ] 2>/dev/null && ok "permute_setup wrote since" || bad "no since file"
[ "$fail" = 0 ] && echo "ALL PASS (permport rename history)" || echo "FAILED"
exit $fail
