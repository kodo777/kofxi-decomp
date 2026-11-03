#!/usr/bin/env bash
# Regression test for scripts/batch.sh's housekeeping (stray files, dirty tree, STRAY_MAX), with a stub `claude` instead of the real agent.
#   scripts/test-batch.sh [--reuse] [--keep]
# A throwaway git worktree of HEAD (build/test-batch/wt, detached) runs the REAL scripts/batch.sh; the stub `claude` on PATH performs one scripted
# action per item and exits 0. Nothing touches the main checkout: tools/ entries and analysis are symlinked READ-ONLY into the worktree, the permuter
# is disabled (PERM_MIN=101, OPUS_MAX=0, no build/permuter in the worktree), and at the end the script checks that nothing under the real
# tools/ or analysis/ was modified (PYTHONDONTWRITEBYTECODE=1 keeps python from writing caches there).
#   --reuse  keep using an existing worktree (build/test-batch/wt) instead of recreating it: skips the full rebuild (first run: a few minutes)
#   --keep   leave the worktree in place afterwards (inspect build/test-batch/wt/logs and build/stray/)
# Scenarios (N = items per batch; every stub item otherwise does nothing, so it is an "unmatched" item):
#   zero      item leaves a 0-byte file at the repo root          -> moved to build/stray/<stamp>/, batch finishes (exit 0)
#   tmpnote   item leaves docs/LOG.md.tmpnote                      -> moved, exit 0
#   srcstray  item leaves a non-empty untracked file in src/       -> NOT moved, dirty tree, exit 4
#   three     three items in a row each leave a stray              -> STRAY_MAX, exit 4 after item 3
#   scratch   item writes only build/scratch/note.txt              -> nothing moved, exit 0
# Exit status 0 only if every scenario behaved as listed.
set -u
ROOT=$(cd "$(dirname "$0")/.." && pwd); cd "$ROOT" || exit 2
REUSE=0; KEEP=0
for a in "$@"; do case "$a" in --reuse) REUSE=1;; --keep) KEEP=1;; *) echo "usage: scripts/test-batch.sh [--reuse] [--keep]"; exit 2;; esac; done
if [ -f build/batch.lock ] && kill -0 "$(cut -d' ' -f1 build/batch.lock)" 2>/dev/null; then echo "a real batch is running, refusing"; exit 9; fi
[ -z "$(git status --porcelain)" ] || { echo "main working tree not clean: the worktree is built from HEAD, commit first"; exit 3; }
BASE=$ROOT/build/test-batch; WT=$BASE/wt; mkdir -p "$BASE"
MARK=$BASE/mark; : > "$MARK"; export PYTHONDONTWRITEBYTECODE=1
# .gitignore patterns like `tools/bin/` do not match a symlink: ignore the symlinked entries for every git command of this test (env config; no repo file is touched)
printf '.venv\ntools/bin\ntools/dl\ntools/mwccgap\n' > "$BASE/excludes"; export GIT_CONFIG_COUNT=1 GIT_CONFIG_KEY_0=core.excludesFile GIT_CONFIG_VALUE_0="$BASE/excludes"
fail=0; ok() { echo "  PASS: $*"; }; bad() { echo "  FAIL: $*"; fail=1; }

# ---- worktree ----
if [ $REUSE = 1 ] && [ -d "$WT/.git" -o -f "$WT/.git" ]; then
  echo "reusing $WT"; git -C "$WT" reset -q --hard && git -C "$WT" checkout -q --detach "$(git rev-parse HEAD)" 2>/dev/null
else
  [ -e "$WT" ] && { git worktree remove --force "$WT" 2>/dev/null || rm -rf "$WT"; }; git worktree prune
  git worktree add -q --detach "$WT" HEAD || exit 2
  ln -s "$ROOT/analysis" "$WT/analysis"; ln -s "$ROOT/.venv" "$WT/.venv"
  for d in bin dl mwccgap; do ln -s "$ROOT/tools/$d" "$WT/tools/$d"; done
  for c in "$ROOT"/tools/compilers/*; do [ "$(basename "$c")" = .gitkeep ] || ln -s "$c" "$WT/tools/compilers/$(basename "$c")"; done
  [ -d "$ROOT/tools/wibo" ] && ln -s "$ROOT/tools/wibo" "$WT/tools/wibo"
  echo "copying build/ (first run) ..."; mkdir -p "$WT/build"
  # build outputs get fresh mtimes (newer than the checkout), so make does not rebuild what is already there; permuter/test dirs are not copied
  for f in "$ROOT"/build/*; do case "$(basename "$f")" in permuter|permuter_seeds|permuter_queue.tsv|test-batch|stray|scratch|batch.lock) ;; *) cp -r --reflink=auto "$f" "$WT/build/";; esac; done
  # ignored but needed files of the main checkout
  cp -r --reflink=auto "$ROOT/asm" "$WT/asm"; cp -r --reflink=auto "$ROOT/assets" "$WT/assets"; cp --reflink=auto "$ROOT/include/macro.inc" "$WT/include/macro.inc"
fi
cd "$WT" || exit 2
echo "pre-building (make verify) ..."; make -s verify 2>&1 | tail -1 | sed 's/^/  /'
[ -z "$(git status --porcelain)" ] || { echo "worktree not clean after the build:"; git status --short; exit 3; }

# ---- stub claude ----
mkdir -p "$BASE/bin"; cat > "$BASE/bin/claude" <<'EOF'
#!/usr/bin/env bash
# stub: pops the next action from $STUB_ACTIONS and performs it in the cwd (the worktree), prints a log line, exits 0
act=$(head -n1 "$STUB_ACTIONS"); sed -i 1d "$STUB_ACTIONS"; echo "stub claude: ${act:-none} ($*)" | cut -c1-160
case "$act" in
  zero)     : > zero-length.txt;;
  tmpnote)  echo note > docs/LOG.md.tmpnote;;
  srcstray) echo x > src/stray_notes.txt;;
  scratch)  echo note > build/scratch/note.txt;;
esac
exit 0
EOF
chmod +x "$BASE/bin/claude"

# run NAME N "actions..." EXPECTED_EXIT : one batch in the worktree
run() {
  local name=$1 n=$2 acts=$3 want=$4 out rc stamp
  git reset -q --hard; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray; : > "$BASE/actions"; for a in $acts; do echo "$a" >> "$BASE/actions"; done
  echo "scenario $name (N=$n, actions: $acts)"
  out=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 ITEM_TIMEOUT=120 scripts/batch.sh "$n" 2>&1); rc=$?
  echo "$out" | sed 's/^/    | /' | grep -E 'stray|stopped|batch 2|status:|infrastructure|working tree|dirty' | head -12
  [ "$rc" = "$want" ] && ok "exit $rc" || bad "exit $rc, expected $want"
  stamp=$(ls -t build/stray 2>/dev/null | head -1)
  LAST_OUT=$out; LAST_STAMP=$stamp
}
expect_moved() { ls build/stray/*/ 2>/dev/null | grep -q "$1" && ok "$1 moved to build/stray/" || bad "$1 not found in build/stray/"; }
expect_count() { local c; c=$(ls build/stray/*/ 2>/dev/null | grep -c .); [ "$c" = "$1" ] && ok "$c file(s) moved" || bad "$c file(s) moved, expected $1"; }

run zero 1 "zero" 0;            expect_moved zero-length.txt; [ -z "$(git status --porcelain)" ] && ok "tree clean" || bad "tree dirty"
run tmpnote 1 "tmpnote" 0;      expect_moved LOG.md.tmpnote;  [ -z "$(git status --porcelain)" ] && ok "tree clean" || bad "tree dirty"
run scratch 1 "scratch" 0;      expect_count 0;               [ -f build/scratch/note.txt ] && ok "build/scratch note left alone" || bad "scratch note missing"
run srcstray 1 "srcstray" 4;    [ -f src/stray_notes.txt ] && ok "src/stray_notes.txt left in place (not moved)" || bad "src stray was moved or removed"
echo "$LAST_OUT" | grep -q 'dirty tree after' && ok "reported: dirty tree" || bad "no 'dirty tree after' line"
run three 3 "zero tmpnote zero" 4;  expect_count 3
echo "$LAST_OUT" | grep -q 'stray files after 3 items in a row' && ok "reported: STRAY_MAX" || bad "no STRAY_MAX line"
echo "$LAST_OUT" | grep -q '^\[3/3\]' && ok "stopped on item 3" || bad "did not reach item 3"

# ---- nothing written into the real tools/ or analysis/ ----
cd "$ROOT" || exit 2
touched=$(find tools analysis/ -follow -newer "$MARK" -type f 2>/dev/null | head -5)
[ -z "$touched" ] && ok "nothing modified under the real tools/ or analysis/" || { bad "modified since the test started:"; echo "$touched" | sed 's/^/    /'; }
[ -z "$(env -u GIT_CONFIG_COUNT git status --porcelain)" ] && ok "main working tree still clean" || bad "main working tree changed"
if [ $KEEP = 0 ]; then git worktree remove --force "$WT" 2>/dev/null || rm -rf "$WT"; git worktree prune; else echo "kept $WT"; fi
[ $fail = 0 ] && echo "ALL PASS" || echo "SOME FAILED"
exit $fail
