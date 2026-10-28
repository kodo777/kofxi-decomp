#!/usr/bin/env bash
# Unattended matching: scripts/batch.sh N [attempt-limit]
# Runs up to N queue items, one `claude --model sonnet -p` per item (skill: .claude/skills/match-function), logs each to logs/.
# Stops on: a non-zero exit of claude or timeout (usage limit included), a dirty git tree or failing `make verify` after an item,
# or 3 consecutive items that did not match. Finishes with make verify and the progress line. Commits are made by the skill.
# Permissions are passed explicitly (docs/HEADLESS.md); nothing here uses cd, downloads, push or destructive git.
set -u
N=${1:?usage: scripts/batch.sh N [attempt-limit]}
LIMIT=${2:-6}
ITEM_TIMEOUT=${ITEM_TIMEOUT:-2400}
cd "$(dirname "$0")/.." || exit 2
mkdir -p logs
STAMP=$(date +%Y%m%d-%H%M%S)
SUMMARY=logs/batch-$STAMP.txt
ALLOWED=("Bash(python3 -I scripts/fn.py *)" "Bash(python3 -I scripts/dis.py *)" "Bash(make *)" "Bash(git add *)" "Bash(git commit *)" "Bash(git status*)" "Bash(git diff*)" "Bash(git log*)" "Bash(grep *)" "Bash(ls *)")
say() { echo "$@" | tee -a "$SUMMARY"; }
fails=0; matched=0; failed=0; reason="finished $N items"
say "batch $STAMP: up to $N items, attempt limit $LIMIT, model sonnet"
if [ -n "$(git status --porcelain)" ]; then say "working tree not clean, refusing to start"; git status --short | tee -a "$SUMMARY"; exit 3; fi
for ((i = 1; i <= N; i++)); do
  addr=$(python3 -I scripts/fn.py peek)
  if [ "$addr" = none ]; then reason="queue empty"; break; fi
  log=logs/$STAMP-$addr.txt
  say "[$i/$N] $addr -> $log"
  timeout "$ITEM_TIMEOUT" claude --model sonnet -p "/match-function $addr (attempt limit $LIMIT). Work on this address only, then stop." \
    --permission-mode acceptEdits --max-turns 120 --allowedTools "${ALLOWED[@]}" > "$log" 2>&1
  rc=$?
  if [ $rc -ne 0 ]; then
    reason="claude exited with $rc on $addr (see $log; 124 = per-item timeout, otherwise e.g. usage limit)"
    python3 -I scripts/fn.py recover | tee -a "$SUMMARY"
    break
  fi
  st=$(python3 -I scripts/fn.py status "$addr")
  if [ -n "$(git status --porcelain)" ]; then
    # the skill commits its own work; leftovers mean an unfinished item
    python3 -I scripts/fn.py recover | tee -a "$SUMMARY"
    if [ -n "$(git status --porcelain)" ]; then reason="dirty tree after $addr, stopped (git status below)"; git status --short | tee -a "$SUMMARY"; break; fi
  fi
  if ! make -s verify > "$log.verify" 2>&1; then reason="make verify FAILED after $addr, stopped (see $log.verify)"; break; fi
  say "    status: $st"
  if [ "$st" = matched ]; then matched=$((matched + 1)); fails=0; else failed=$((failed + 1)); fails=$((fails + 1)); fi
  if [ $fails -ge 3 ]; then reason="3 consecutive non-matches"; break; fi
done
say "stopped: $reason"
if make -s verify 2>&1 | tail -1 | tee -a "$SUMMARY" | grep -q MATCH; then :; else say "WARNING: image does not verify"; fi
say "this batch: $matched matched, $failed not matched"
python3 -I scripts/progress.py 2>&1 | head -1 | tee -a "$SUMMARY"
