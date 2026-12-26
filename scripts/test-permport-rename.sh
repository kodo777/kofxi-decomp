#!/bin/bash
# Test: permport.py ports a permuter result written against old names (calib/rename_log.tsv, scripts/renamelog.py), and permute_setup.py
# brings a stale seed up to date.
#   scripts/test-permport-rename.sh        (CPU only; a throwaway worktree in build/scratch/pprt; the main checkout is never touched)
# The worktree is built from HEAD plus the working-tree copies of the rename tools (so it can run before they are committed).
# The unit is picked at runtime by property (scripts/tb_pick.py rename; no fixed address): a matched one-function unit whose function, one
# global and one struct member (read as an rvalue) were renamed (calib/rename_log.tsv), with an address-named global and a named callee:
#   1. fn.py fail -> the function is a nonmatching attempt again;
#   2. negative control: a result using a name that exists nowhere (g_doesNotExist) -> not ported, rolled back, port.log written;
#   3. a rename after the dir was made: fn.py rename GLOBAL -> GLOBALTest (appends to the log), committed;
#   4. the result, as a seeded second turn leaves it (2026-12-10): old names from the log (FUN_<addr>, the global's address name ->
#      GLOBAL -> GLOBALTest, the member's old name), address-based names never in the log (D_<HEX> for a g_<hex> global, FUN_<addr> for
#      the callee), a permuter helper inline_fn defined in base.c too, and `since` newer than every log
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
# build inputs: scripts/wt_setup.sh (symlinked tools and shared data, built from scratch; no copy of build/)
"$ROOT/scripts/wt_setup.sh" "$WT" --src "$ROOT" | sed 's/^/  /'; [ "${PIPESTATUS[0]}" = 0 ] || { echo "wt_setup.sh failed"; exit 2; }
printf '.venv\nanalysis\norig\ntools/bin\ntools/dl\ntools/mwccgap\ntools/wibo\ntools/compilers/*\n!tools/compilers/.gitkeep\n' > "$WT.excl"
export GIT_CONFIG_COUNT=1 GIT_CONFIG_KEY_0=core.excludesFile GIT_CONFIG_VALUE_0="$WT.excl"
for f in scripts/renamelog.py scripts/fn.py scripts/membername.py scripts/permport.py scripts/permute_setup.py scripts/tb_pick.py calib/rename_log.tsv; do cp "$ROOT/$f" "$f"; done
git add scripts calib/rename_log.tsv; git commit -qm "test: rename tools" 2>/dev/null
[ -z "$(git status --porcelain)" ] || { echo "worktree not clean:"; git status --short | head; exit 2; }
make -s verify | grep -q MATCH && ok "baseline make verify MATCH" || { bad "baseline verify"; exit 1; }

pick=$(python3 -I scripts/tb_pick.py rename) || { bad "no unit qualifies: $(python3 -I scripts/tb_pick.py rename 2>&1 >/dev/null)"; exit 1; }
IFS=$'\t' read -r A U F G GA GOLD M MOLD D C CA NC <<< "$pick"
PF=$(printf 'FUN_%08x' "$A"); AX=$(printf '0x%X' "$A"); CF=$(printf 'FUN_%08x' "$CA"); DL="D_$(echo "${D#g_}" | tr a-f A-F)"; GN=${G}Test
echo "    | unit $U ($F): global $G (was $GOLD), member $M (was $MOLD), data $D, callee $C; $NC qualified"
P=build/permuter/$PF
T=$(cat src/$U.c)
python3 -I scripts/fn.py fail $U "test: permport rename" >/dev/null 2>&1; [ -f nonmatching/$U.c ] && ! grep -q "^$U	" config/cfiles.tsv && ok "fn.py fail: $U is a nonmatching attempt" || bad "fn.py fail"
git add -A src nonmatching config docs; git commit -qm "test: fail $U"
# the result as the permuter writes it: old names (function, global, member), an address-based data label and callee name, and a helper
# (inline_fn, the identity, around one read of the member)
old_text() { printf '%s\n' "$T" | python3 -I -c '
import re, sys
s = sys.stdin.read(); a, f, g, gold, m, mold, d, dl, c, cf, pf = sys.argv[1:]
s = re.sub(r"\b%s\b" % f, pf, s); s = re.sub(r"\b%s\b" % g, gold, s); s = re.sub(r"\b%s\b" % d, dl, s); s = re.sub(r"\b%s\b" % c, cf, s)
rv = re.compile(r"(?<![&\w.])%s(?!\s*(?:=[^=]|\+\+|--|[-+*/|&^]=|\[|\.))" % re.escape(m))
s = rv.sub("inline_fn(%s)" % mold, s, count=1).replace(m, mold)
s = re.sub(r"^(\w[\w \*]*?\b%s\()" % pf, "inline int inline_fn(int x)\n{\n  return x;\n}\n\n\\1", s, count=1, flags=re.M)
sys.stdout.write(s)' "$A" "$F" "$G" "$GOLD" "$M" "$MOLD" "$D" "$DL" "$C" "$CF" "$PF"; }
mkdir -p $P/output-0-1
old_text | sed "s/inline_fn($MOLD)/inline_fn(g_doesNotExist)/" > $P/output-0-1/source.c; old_text > $P/base.c
date +%s > $P/since
r=$(python3 -I scripts/permport.py $AX 2>&1); echo "    negative: $r"
git log -1 --format=%s | grep -q 'via permuter' && bad "negative control ported" || ok "negative control (g_doesNotExist): not ported"
[ -z "$(git status --porcelain)" ] && [ -f nonmatching/$U.c ] && [ -s $P/port.log ] && grep -q 'g_doesNotExist' $P/port.log && ok "rolled back, port.log has the error" || bad "negative control left changes or no port.log"
python3 -I scripts/fn.py rename $GA $GN likely > /dev/null 2>&1
tail -1 calib/rename_log.tsv | grep -q $'sym\t'"$G"$'\t'"$GN" && ok "fn.py rename appended to calib/rename_log.tsv" || bad "no log entry from fn.py rename"
git add -A src nonmatching calib config docs include; git commit -qm "test: rename $G"
[ -z "$(git status --porcelain)" ] || { bad "tree not clean after the rename"; git status --short | head; }
old_text > $P/output-0-1/source.c
grep -qw "$GOLD" $P/base.c && grep -qF "$MOLD" $P/base.c && grep -qw "$DL" $P/base.c && grep -qw "$CF" $P/base.c && grep -q '^inline int inline_fn' $P/base.c \
  && ok "result written with old and address-based names, helper in base.c" || bad "fake permuter result"
echo $(( $(date +%s) + 60 )) > $P/since   # newer than every entry, as a seeded base.c's mtime was
r=$(python3 -I scripts/permport.py --retry $AX 2>&1); echo "    port: $r"
git log -1 --format=%s | grep -q "match: $PF ($AX) via permuter" && ok "ported with the whole-history retry and committed" || bad "not ported"
grep -qw "$F" src/$U.c && grep -qw "$GN" src/$U.c && grep -qF "$M" src/$U.c && grep -qw "$D" src/$U.c && grep -qw "$C" src/$U.c \
  && grep -q "static inline int ${F}_inline" src/$U.c && ! grep -qwE "$PF|$GOLD|$DL|$CF" src/$U.c && ! grep -qF "$MOLD" src/$U.c \
  && ok "ported source has the newest names (log chain, address-based) and the helper" || { bad "names in the ported source"; cat src/$U.c; }
make -s verify | grep -q MATCH && ok "make verify MATCH after the port" || bad "verify after the port"
[ -z "$(git status --porcelain)" ] && ok "tree clean after the port" || { bad "tree not clean after the port"; git status --short; }
# 5. a stale seed through permute_setup.py
mkdir -p build/permuter_seeds; S=build/permuter_seeds/$PF.c; old_text > $S; rm -f $S.since; mkdir -p build/target; [ -f build/target/$U.o ] || cp "$ROOT/build/target/$U.o" build/target/ 2>/dev/null
python3 -I scripts/permute_setup.py $PF $U $S >/dev/null 2>&1
grep -qE "^[[:alpha:]_][[:alnum:]_ *]*\b$F\(" $P/base.c && grep -qw "$GN" $P/base.c && ! grep -qwE "$PF|$GOLD|$DL" $P/base.c && grep -q "func_name = \"$F\"" $P/settings.toml \
  && ok "permute_setup: the stale seed's base.c has the current names" || { bad "permute_setup seed names"; grep -nwE "$PF|$GOLD|$DL|$G" $P/base.c | head; }
[ "$(cat $P/since 2>/dev/null)" -ge "$(( $(date +%s) - 120 ))" ] 2>/dev/null && ok "permute_setup wrote since" || bad "no since file"
[ "$fail" = 0 ] && echo "ALL PASS (permport rename history)" || echo "FAILED"
exit $fail
