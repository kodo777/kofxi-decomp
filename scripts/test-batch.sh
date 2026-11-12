#!/usr/bin/env bash
# Regression test for scripts/batch.sh's housekeeping (stray files, dirty tree, STRAY_MAX), with a stub `claude` instead of the real agent.
#   scripts/test-batch.sh [--reuse] [--keep]
# A throwaway git worktree of HEAD (build/test-batch/wt, detached) runs the REAL scripts/batch.sh; the stub `claude` on PATH performs one scripted
# action per item and exits 0. Nothing touches the main checkout: tools/ entries and analysis are symlinked READ-ONLY into the worktree, the permuter
# is disabled (PERM_MIN=101, OPUS_MAX=0, PERM_PARKED_H=0, no build/permuter in the worktree), and at the end the script checks that nothing under the real
# tools/ or analysis/ was modified (PYTHONDONTWRITEBYTECODE=1 keeps python from writing caches there).
#   --reuse  keep using an existing worktree (build/test-batch/wt) instead of recreating it: skips the full rebuild (first run: a few minutes)
#   --keep   leave the worktree in place afterwards (inspect build/test-batch/wt/logs and build/stray/)
# Scenarios (N = items per batch; every stub item otherwise does nothing, so it is an "unmatched" item):
#   zero      item leaves a 0-byte file at the repo root          -> moved to build/stray/<stamp>/, batch finishes (exit 0)
#   tmpnote   item leaves docs/LOG.md.tmpnote                      -> moved, exit 0
#   srcstray  item leaves a non-empty untracked file in src/       -> NOT moved, dirty tree, exit 4
#   three     three items in a row each leave a stray              -> STRAY_MAX, exit 4 after item 3
#   scratch   item writes only build/scratch/note.txt              -> nothing moved, exit 0
#   restart   restart after an item was interrupted mid-attempt (unit started, never committed, symbol declarations added) plus a pending
#             park entry (build/park_pending.tsv for a failed row) -> pre-flight recovers, requeues, parks, commits that bookkeeping, runs, exit 0
#   restartsrc same, plus an untracked src/oops.c that pre-flight did not produce -> nothing committed, "working tree not clean", exit 3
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
cd "$WT" || exit 2; WTHEAD=$(git rev-parse HEAD)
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
  limit)    echo "You've hit your weekly limit · resets Nov 20, 5am (Australia/Melbourne)"; exit 1;;
  scratch)  echo note > build/scratch/note.txt;;
esac
exit 0
EOF
chmod +x "$BASE/bin/claude"

# run NAME N "actions..." EXPECTED_EXIT : one batch in the worktree
run() {   # run NAME N "actions" EXPECTED_EXIT [SETUP_FUNCTION]
  local name=$1 n=$2 acts=$3 want=$4 setup=${5:-} out rc stamp
  git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray build/park_pending.tsv; [ -z "$setup" ] || $setup; : > "$BASE/actions"; for a in $acts; do echo "$a" >> "$BASE/actions"; done
  echo "scenario $name (N=$n, actions: $acts)"
  out=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=${RUN_PARKED_H:-0} ITEM_TIMEOUT=120 KOFXI_NIGHTLY= scripts/batch.sh "$n" 2>&1); rc=$?
  echo "$out" | sed 's/^/    | /' | grep -E 'stray|stopped|batch 2|status:|infrastructure|working tree|dirty|pre-flight|requeued' | head -12
  [ "$rc" = "$want" ] && ok "exit $rc" || bad "exit $rc, expected $want"
  stamp=$(ls -t build/stray 2>/dev/null | head -1)
  LAST_OUT=$out; LAST_STAMP=$stamp
}
expect_moved() { ls build/stray/*/ 2>/dev/null | grep -q "$1" && ok "$1 moved to build/stray/" || bad "$1 not found in build/stray/"; }
expect_count() { local c; c=$(ls build/stray/*/ 2>/dev/null | grep -c .); [ "$c" = "$1" ] && ok "$c file(s) moved" || bad "$c file(s) moved, expected $1"; }

# restart state: the first todo row was started (src/<unit>.c, cfiles row, symbol declarations) but never committed; the second todo row is `failed` with
# a pending park entry (committed as the previous batch would have left it). Real fn.py in the worktree.
setup_interrupted() {
  local a b
  read -r a b < <(python3 -I - <<'PY'
rows = [[x.strip() for x in l.split('|')] for l in open('docs/QUEUE.md')]
t = [c[2] for c in rows if len(c) > 9 and c[1].isdigit() and c[8] == 'todo']
print(t[0], t[1])
PY
  )
  [ -n "$b" ] || { echo "setup: no todo rows"; return 1; }
  FAILED_ROW=$b
  sed -i "s/^\(| [0-9]* | $b | [^|]*|[^|]*|[^|]*|[^|]*|[^|]*| \)todo | .*/\1failed | best 50.0%: test |/" docs/QUEUE.md
  git commit -qam "test: row $b failed" || return 1
  python3 -I scripts/fn.py start "$a" > /dev/null || { echo "setup: fn.py start $a failed"; return 1; }
  echo "extern int g_test_decl; /* test: left by the interrupted attempt */" >> src/symbols.h
  printf '0x9ffff0\tg_test_decl\t-\n' >> calib/symbols.tsv; echo 'g_test_decl = 0x9FFFF0;' >> config/symbol_addrs.txt
  printf '%s\ttest: permuter ended without a candidate\n' "$b" > build/park_pending.tsv
}
setup_restart() { setup_interrupted; }
setup_restartsrc() { setup_interrupted && echo 'int oops;' > src/oops.c; }

run zero 1 "zero" 0;            expect_moved zero-length.txt; [ -z "$(git status --porcelain)" ] && ok "tree clean" || bad "tree dirty"
run tmpnote 1 "tmpnote" 0;      expect_moved LOG.md.tmpnote;  [ -z "$(git status --porcelain)" ] && ok "tree clean" || bad "tree dirty"
run scratch 1 "scratch" 0;      expect_count 0;               [ -f build/scratch/note.txt ] && ok "build/scratch note left alone" || bad "scratch note missing"
run srcstray 1 "srcstray" 4;    [ -f src/stray_notes.txt ] && ok "src/stray_notes.txt left in place (not moved)" || bad "src stray was moved or removed"
echo "$LAST_OUT" | grep -q 'dirty tree after' && ok "reported: dirty tree" || bad "no 'dirty tree after' line"
run three 3 "zero tmpnote zero" 4;  expect_count 3
echo "$LAST_OUT" | grep -q 'stray files after 3 items in a row' && ok "reported: STRAY_MAX" || bad "no STRAY_MAX line"
echo "$LAST_OUT" | grep -q '^\[3/3\]' && ok "stopped on item 3" || bad "did not reach item 3"

# restart after an interruption + pending park: pre-flight must commit its own bookkeeping and go on
RUN_PARKED_H=3 run oneoff 1 "none" 0
echo "$LAST_OUT" | grep -q 'one-off batch, no permuter' && ok "one-off batch: reported no permuter" || bad "one-off batch: no 'no permuter' line"
echo "$LAST_OUT" | grep -q 'permuter worker started' && bad "one-off batch started a permuter worker" || ok "one-off batch started no worker"

head0=$(git rev-parse HEAD)
run restart 1 "none" 0 setup_restart
echo "$LAST_OUT" | grep -q 'permuter worker' && bad "pre-flight started a permuter worker with PERM_PARKED_H=0" || ok "no permuter worker started (PERM_PARKED_H=0)"
echo "$LAST_OUT" | grep -q 'pre-flight: requeued' && ok "interrupted item requeued" || bad "no requeue line"
echo "$LAST_OUT" | grep -q 'pre-flight: committing bookkeeping' && ok "pre-flight committed its bookkeeping" || bad "no bookkeeping commit line"
echo "$LAST_OUT" | grep -q 'working tree not clean' && bad "refused: working tree not clean" || ok "no clean-tree refusal"
git log --format=%s "$WTHEAD"..HEAD | grep -q 'pre-flight before batch' && ok "bookkeeping commit in git log" || bad "no bookkeeping commit"
row_status=$(python3 -I - "$FAILED_ROW" <<'PY'
import sys
for l in open('docs/QUEUE.md'):
    c = [x.strip() for x in l.split('|')]
    if len(c) > 9 and c[1].isdigit() and c[2] == sys.argv[1]: print(c[8])
PY
)
[ "$row_status" = parked ] && ok "failed row $FAILED_ROW is parked after pre-flight" || bad "failed row $FAILED_ROW status is '$row_status', expected parked"
[ ! -e build/park_pending.tsv ] && ok "park-pending applied" || bad "park_pending.tsv still there"
[ -z "$(git status --porcelain)" ] && ok "tree clean after the batch" || bad "tree dirty after the batch"
# the same with a leftover pre-flight did not produce: nothing is committed, the batch refuses (exit 3)
run restartsrc 1 "none" 3 setup_restartsrc
echo "$LAST_OUT" | grep -q 'working tree not clean, refusing to start' && ok "refused: working tree not clean" || bad "no refusal line"
git log --format=%s "$WTHEAD"..HEAD | grep -q 'pre-flight before batch' && bad "bookkeeping was committed despite src/oops.c" || ok "nothing committed"
[ -f src/oops.c ] && ok "src/oops.c left in place" || bad "src/oops.c removed"

# overnight.sh: a usage limit that resets after the runtime cap -> permuter only until the cap (stub worker), no further Claude calls
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray build/park_pending.tsv "$BASE/fw.log"
cat > "$BASE/bin/fakeworker" <<'EOF'
#!/usr/bin/env bash
echo "started PERMUTE_ONLY_END=${PERMUTE_ONLY_END:+set}" >> "$(dirname "$0")/../fw.log"
trap 'echo stopped >> "$(dirname "$0")/../fw.log"; exit 0' TERM
sleep 600 & wait $!
EOF
chmod +x "$BASE/bin/fakeworker"; printf 'limit\nzero\nzero\n' > "$BASE/actions"; echo "scenario overnight past-cap limit (stub worker, 20 s permuter-only)"; t0=$(date +%s)
out=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 ITEM_TIMEOUT=120 PERMUTE_ONLY_MAX=20 PERMUTE_WORKER="$BASE/bin/fakeworker" scripts/overnight.sh 3 2>&1); rc=$?
el=$(( $(date +%s) - t0 )); echo "$out" | grep -E 'usage limit|permute-only|stopping' | sed 's/^/    | /' | head -6
[ "$rc" = 7 ] && ok "exit 7" || bad "exit $rc, expected 7"
echo "$out" | grep -q 'past the runtime cap: permuter only' && ok "past-cap limit: permuter only, unit not stopped at once" || bad "no 'permuter only' line"
grep -q '^started PERMUTE_ONLY_END=set' "$BASE/fw.log" 2>/dev/null && ok "worker started with the deadline" || bad "stub worker not started"
grep -q '^stopped' "$BASE/fw.log" 2>/dev/null && ok "worker stopped at the cap" || bad "stub worker not stopped"
[ "$(grep -c . "$BASE/actions")" = 2 ] && ok "one Claude call only (none after the limit)" || bad "Claude called $((3 - $(grep -c . "$BASE/actions"))) times"
pgrep -f "$BASE/bin/fakeworker" >/dev/null && bad "stub worker still running" || ok "no worker left running"
# permute_only.sh on its own (what the kofxi-permute unit runs) and the permute-start argument check
rm -f "$BASE/fw.log"; PERMUTE_WORKER="$BASE/bin/fakeworker" scripts/permute_only.sh 5 >/dev/null 2>&1; rc=$?
[ "$rc" = 0 ] && grep -q '^stopped' "$BASE/fw.log" 2>/dev/null && ok "permute_only.sh runs the worker and stops it after 5 s" || bad "permute_only.sh: exit $rc, worker log: $(cat "$BASE/fw.log" 2>/dev/null)"
scripts/nightly.sh permute-start 0 >/dev/null 2>&1; [ $? = 2 ] && ok "permute-start rejects HOURS=0 (no unit started)" || bad "permute-start accepted HOURS=0"

# parked-permuter tier: the candidate picker (read-only on the queue) returns a parked row with a nonmatching/ attempt
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; cand=$(python3 -I scripts/parked_perm.py); rc=$?
if [ $rc = 0 ] && [[ "$cand" =~ ^FUN_[0-9a-f]{8}\ fun_[0-9a-f]{8} ]]; then
  set -- $cand; st=$(python3 -I scripts/fn.py status "0x${1#FUN_}")
  [ "$st" = parked ] && [ -f "nonmatching/$2.c" ] && ok "parked_perm.py picks a parked row ($1)" || bad "parked_perm.py picked $1: status $st"
else bad "parked_perm.py: exit $rc, output '$cand'"; fi
[ -z "$(git status --porcelain)" ] && ok "tree clean after parked_perm.py" || bad "parked_perm.py dirtied the tree"

# ---- nothing written into the real tools/ or analysis/ ----
cd "$ROOT" || exit 2
touched=$(find tools analysis/ -follow -newer "$MARK" -type f 2>/dev/null | head -5)
[ -z "$touched" ] && ok "nothing modified under the real tools/ or analysis/" || { bad "modified since the test started:"; echo "$touched" | sed 's/^/    /'; }
[ -z "$(env -u GIT_CONFIG_COUNT git status --porcelain)" ] && ok "main working tree still clean" || bad "main working tree changed"
if [ $KEEP = 0 ]; then git worktree remove --force "$WT" 2>/dev/null || rm -rf "$WT"; git worktree prune; else echo "kept $WT"; fi
[ $fail = 0 ] && echo "ALL PASS" || echo "SOME FAILED"
exit $fail
