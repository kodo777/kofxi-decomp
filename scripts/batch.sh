#!/usr/bin/env bash
# Unattended matching: scripts/batch.sh N [attempt-limit]
# Runs up to N queue items, one `claude -p` per item (skill: .claude/skills/match-function), logs each to logs/.
# Pass 1 uses Sonnet. An item that fails with a best attempt >= ESC_MIN percent gets ONE retry with Opus (attempt limit OPUS_LIMIT),
# at most OPUS_MAX Opus retries per batch, so usage stays predictable. Which model matched each function goes to logs/models.tsv
# and, at the end of the batch, docs/MODELS.tsv (committed once).
# Stops on: a non-zero exit of claude or timeout (usage limit included), a dirty git tree or failing `make verify` after an item,
# or INFRA_MAX (3) consecutive infrastructure-like misses (no result recorded: no best % in config/queue_pct.tsv or 0%, or an empty item log;
# ordinary low-match parks do not count). Finishes with make verify and the progress line.
# Retry tier (status `retry`, at the end of the queue): Opus first (no Sonnet pass), permuter if perm_ok (below), otherwise parked.
# Stop-loss: an item that still fails after the Opus retry (and is not routed to the permuter) is parked (fn.py park --keep-note); permuter losses go to
#   build/park_pending.tsv and are applied with `fn.py park-pending` between batches. `fn.py parked` lists them (weekly report).
# Pre-flight (after the lock): recover, restore the cut-off item's row (fn.py inflight), requeue rows left interrupted without a saved row, apply park-pending, commit that bookkeeping, then dirty tree / failing verify -> exit 3,
#   then port permuter score-0 results (scripts/permport.py: verified and committed automatically, else left pending with a note),
#   then the merge tier (scripts/mergetier.py: evidence-backed file merges, CPU only; MERGE_TIER=0 skips it).
# `batch.sh --tier retry N` runs only the retry rows.
# `batch.sh --tier naming N` (overnight.sh falls through to it after the parked tier): N bundles of config/naming_bundles.tsv (scripts/naming.py).
# `batch.sh --tier members N` (after the naming tier): the same flow for struct member names, bundles of config/member_bundles.tsv (scripts/membername.py).
#   For each: naming.py context writes build/naming/<id>.md; $NAMING_MODEL (opus since round 3) reads it and writes only build/scratch/naming-<id>.tsv
#   (tools: Read/Grep/Glob/Write, fn.py info); then batch.sh itself runs `KOFXI_NAMING_APPLY=1 naming.py apply` (validates, fn.py rename,
#   make split + verify, commits or restores to HEAD). Usage limit / timeout / sign-in exits as for items; a failed bundle does not stop the batch.
# `batch.sh --tier parked N` (parked phase; overnight.sh falls through to it when todo and retry are empty): parked rows by best % (closest first,
#   fn.py peek --tier parked), one Opus attempt per row per phase (config/parked_phase.txt, config/parked_attempts.tsv), with the row's group notes
#   (fn.py brief: docs/PARKED-GROUPS.md) in the prompt. After it: matched; perm_ok -> permuter; no attempt recorded -> deferred (a low % alone
#   does not defer since 2026-11-25: rows below 80% matched 29% in phase 1);
#   no gain and an earlier Opus attempt on record (docs/MODELS.tsv or this tier) -> deferred; otherwise parked again with the better attempt.
# Exit codes: 0 all N items ran (or the queue emptied); 3 dirty tree at start; 4 dirty tree after an item; 5 make verify failed;
#   (4 also: stray files left after STRAY_MAX (3) items in a row)
#   9 another batch is running (build/batch.lock; `make` refuses while it exists, `make status` is the read-only progress view);
#   143/130 stopped by SIGTERM/SIGINT (logged as 'stopped by signal ... during <item>'; the next pre-flight recovers the item);
#   6 INFRA_MAX consecutive infrastructure-like misses; 7 claude exited non-zero (usage limit, error); 8 per-item timeout;
#   10 claude sign-in/auth failure: `claude` not signed in at pre-flight (scripts/authcheck.py status), or an item log showing an auth error
#      (or a non-zero exit without a usage-limit 'resets' line while `claude auth status` says signed out). Pre-flight also warns loudly when the
#      sign-in ends within 3 days. overnight.sh stops on 10 (no sleep); docs/TOOLS.md 'Sign-in for the nightly unit' has the long-lived token setup.
# Routing of a failed item (perm_ok): best attempt >= PERM_MIN (95) % and a register-only difference, or at most PERM_NONREG_MAX (4) non-register
#   words at the same length (scripts/diffkind.py) -> appended to build/permuter_queue.tsv
#   (scripts/permute_all.sh is started if not running); otherwise >= ESC_MIN (95) % -> one Opus retry. Opus is for structural/instruction differences.
# Attempt limit (the skill's build/diff rounds): LIMIT (6) for Sonnet on todo rows; OPUS_LIMIT (3) for Opus, raised to OPUS_LIMIT_HI (6) in the
#   retry and parked tiers when the row's best recorded % (config/queue_pct.tsv) is already >= LIMIT_HI_MIN (95): the large rows stop on attempts, not time.
# Environment: ITEM_TIMEOUT (2400 s per started KB of the function, up to ITEM_SCALE_MAX = 3 times; --max-turns 120 scales the same way), PERM_MIN (95), ESC_MIN (95), OPUS_MAX (3, 0 disables escalation), OPUS_LIMIT (3), INFRA_MAX (3), SONNET_MODEL, OPUS_MODEL,
#   PERM_H (2) / PERM_JOBS (3): hours per queued permuter item and its job count, PERM_PARKED_H (0.5, 0 disables): hours of a parked-tier
#   item's first turn, PERM_PARKED_H2 (2, 0: none): hours of the second turn rows that improved without a match get after all first turns.
# Parked-permuter tier: pre-flight starts scripts/permute_all.sh (one worker, PERM_JOBS jobs) if it is not running; when its queue is empty it
#   permutes parked rows (scripts/parked_perm.py) while the nightly run is active. Score-0 results are ported by the permport step below.
# The agent keeps scratch notes in build/scratch/ (gitignored) and creates no other files; clean_strays below is a backstop (moves leftovers to build/stray/<stamp>/).
# Permissions are passed explicitly (docs/HEADLESS.md); nothing here uses cd, downloads, push or destructive git.
set -u
TIER=""; if [ "${1:-}" = --tier ]; then TIER=${2:?usage: scripts/batch.sh --tier retry|todo|parked|naming|members|struct|permclean N}; shift 2; fi   # --tier retry: only the retry rows (Opus first), no 3-in-a-row stop
N=${1:?usage: scripts/batch.sh [--tier retry|todo|parked|naming|members|struct|permclean] N [attempt-limit]}
LIMIT=${2:-6}
ITEM_TIMEOUT=${ITEM_TIMEOUT:-2400}
NAMING_MODEL=${NAMING_MODEL:-opus}; NAMING_TIMEOUT=${NAMING_TIMEOUT:-1800}; NAMING_TURNS=${NAMING_TURNS:-80}   # naming tier (see --tier naming)
# and every make the tools run under it (naming.py, permcleantier.py, structtier.py, mergetier.py, fn.py, permport.py: serial
# `make -s verify` calls, 2026-12-31) inherits -j through MAKEFLAGS
case " ${MAKEFLAGS:-} " in *" -j"*) ;; *) export MAKEFLAGS="${MAKEFLAGS:+$MAKEFLAGS }-j$(nproc 2>/dev/null || echo 4)";; esac
VJ=-j$(nproc 2>/dev/null || echo 4)   # batch.sh's own make verify runs in parallel: after a header change every unit rebuilds (each depends on
                                     # every include/*.h), ~8.5 min serial vs ~50 s at -j16 (test-batch members scenario timed out on it, 2026-12-31)
NTOOL=scripts/naming.py; [ "$TIER" = members ] && NTOOL=scripts/membername.py   # --tier members: struct member names (scripts/membername.py), same flow
READ_MODEL=${READ_MODEL:-opus}; READ_TIMEOUT=${READ_TIMEOUT:-3600}; READ_TURNS=${READ_TURNS:-150}   # --tier struct / permclean (run_readtier)
RTOOL=scripts/structtier.py; [ "$TIER" = permclean ] && RTOOL=scripts/permcleantier.py
ITEM_SCALE_MAX=${ITEM_SCALE_MAX:-3}
ESC_MIN=${ESC_MIN:-95}
PERM_MIN=${PERM_MIN:-95}
PERM_NONREG_MAX=${PERM_NONREG_MAX:-4}
OPUS_MAX=${OPUS_MAX:-3}
OPUS_LIMIT=${OPUS_LIMIT:-3}
OPUS_LIMIT_HI=${OPUS_LIMIT_HI:-6}
LIMIT_HI_MIN=${LIMIT_HI_MIN:-95}
INFRA_MAX=${INFRA_MAX:-3}
STRAY_MAX=${STRAY_MAX:-3}
PERM_H=${PERM_H:-2}
PERM_JOBS=${PERM_JOBS:-3}
PERM_PARKED_H=${PERM_PARKED_H:-0.5}
PERM_PARKED_H2=${PERM_PARKED_H2:-2}
# one permuter worker at most (capped at PERM_JOBS jobs so the desktop stays responsive); it outlives batch.sh but not the nightly unit.
# Nightly only (KOFXI_NIGHTLY=1, exported by overnight.sh): a one-off batch.sh starts no worker, so nothing keeps running after it; rows it routes stay in build/permuter_queue.tsv for the next nightly run.
# perm_ok PCT KIND: route to the permuter? PCT >= PERM_MIN and the diffkind KIND is register-only, or structural with at most PERM_NONREG_MAX (4)
#   non-register words at the same length ('structural N non-register, M register of W words'; a length difference never qualifies)
perm_ok() { [ -n "$1" ] && awk -v p="$1" -v m="$PERM_MIN" -v k="$2" -v x="$PERM_NONREG_MAX" 'BEGIN{
  if (p+0 < m+0) exit 1; if (k ~ /^register/) exit 0
  if (k ~ /^structural [0-9]+ non-register/) { split(k, w, " "); exit !(w[2]+0 <= x+0) }; exit 1 }'; }
start_worker() { [ -n "${KOFXI_NIGHTLY:-}" ] || return 0; pgrep -f scripts/permute_all.sh >/dev/null || (PARKED_H=$PERM_PARKED_H PARKED_H2=$PERM_PARKED_H2 nohup scripts/permute_all.sh "$PERM_H" "$PERM_JOBS" >/dev/null 2>&1 &); }
strays_in_row=0
SONNET_MODEL=${SONNET_MODEL:-sonnet}
OPUS_MODEL=${OPUS_MODEL:-opus}
cd "$(dirname "$0")/.." || exit 2
mkdir -p logs tmp build/scratch
STAMP=$(date +%Y%m%d-%H%M%S)
SUMMARY=logs/batch-$STAMP.txt
MODELS=logs/models-$STAMP.tsv
ALLOWED=("Bash(python3 -I scripts/fn.py *)" "Bash(python3 -I scripts/dis.py *)" "Bash(make *)" "Bash(git add *)" "Bash(git commit *)" "Bash(git status*)" "Bash(git diff*)" "Bash(git log*)" "Bash(grep *)" "Bash(ls *)")
LOCK=build/batch.lock
STALE=   # a lock naming a dead PID (power cut, kill -9) or a PID that is no longer a scripts/batch.sh (reused after a reboot) is stale: removed, logged
if [ -f "$LOCK" ]; then lp=$(cut -d' ' -f1 "$LOCK")
  if [ -n "$lp" ] && kill -0 "$lp" 2>/dev/null && tr '\0' ' ' < "/proc/$lp/cmdline" 2>/dev/null | grep -q 'scripts/batch\.sh'; then echo "another batch is running ($(cat "$LOCK")), refusing to start"; exit 9; fi
  STALE="stale $LOCK ($(cat "$LOCK"): pid gone or not a batch.sh): removed"; echo "$STALE"; rm -f "$LOCK"
fi
mkdir -p build; echo "$$ $STAMP" > "$LOCK"; trap 'rm -f "$LOCK"' EXIT   # Makefile refuses to run while this exists (unless BATCH_RUNNING is set)
export BATCH_RUNNING=1
say() { echo "$@" | tee -a "$SUMMARY"; }
# port-fixes list (scripts/portfixes.py): the one post-commit step of every path that commits code. `pf baseline` at pre-flight start;
# `pf record LABEL` once the pre-flight hooks (finish_done, permport, merge tier, claimcheck, colortier) are done and at the top of every
# loop iteration for the item before (todo, retry, parked, with its claimcheck), and after the loop: new src/ pass-through findings go to
# config/port_fixes.tsv (committed by the script). The match stands; a failure here is logged, never stops the batch.
pf() { python3 -I scripts/portfixes.py "$@" 2>&1 | sed 's/^/    /' | tee -a "$SUMMARY"; [ "${PIPESTATUS[0]}" -eq 0 ] || say "    !!!!!! portfixes.py $* failed: the outcome stands, the port-fixes list may miss it"; }
[ -n "$STALE" ] && echo "$STALE" >> "$SUMMARY"
cur=none   # item being worked on (set in the main loop), named in the signal line
# SIGTERM (systemctl stop / make nightly-stop) and SIGINT: write the line straight to the summary (the stdout pipe may already be gone), leave the
# interrupted item for the next pre-flight (recover, then `fn.py inflight restore` puts its row back exactly), exit 143/130. The EXIT trap above removes the lock.
on_sig() { trap '' PIPE; echo "stopped by signal $1 during $cur (batch $STAMP)" >> "$SUMMARY"; echo "stopped by signal $1 during $cur (batch $STAMP)" 2>/dev/null; exit "$2"; }
trap 'on_sig TERM 143' TERM; trap 'on_sig INT 130' INT
fails=0; matched=0; failed=0; opus_used=0; opus_matched=0; perm_routed=0; parked=0; reason="finished $N items"; code=0
say "batch $STAMP${TIER:+ (tier $TIER)}: up to $N items, attempt limit $LIMIT, models $SONNET_MODEL (+$OPUS_MODEL retries >= ${ESC_MIN}%, max $OPUS_MAX, limit $OPUS_LIMIT; retry/parked tiers $OPUS_LIMIT_HI at >= ${LIMIT_HI_MIN}%)"
# claude must be signed in (scripts/authcheck.py: `claude auth status`); an expiry within 3 days is a loud warning, not a stop
auth=$(python3 -I scripts/authcheck.py status 2>&1); arc=$?
if [ $arc -ne 0 ]; then say "!!!!!! CLAUDE SIGN-IN: $auth. Refusing to start (exit 10): run \`claude auth login\` or set up the long-lived token (docs/TOOLS.md 'Sign-in for the nightly unit') !!!!!!"; exit 10; fi
case "$auth" in WARNING*) say "!!!!!! $auth !!!!!!";; *) say "pre-flight: claude $auth";; esac
# doc_strays TAG : tracked docs/ files edited but not committed (anything but docs/QUEUE.md and docs/MODELS.tsv, which are bookkeeping) are saved
#   as a patch in build/stray/<stamp>/ and reverted to HEAD, logged loudly; the batch goes on. Agents do not edit shared docs mid-batch: technique
#   notes go in the row's queue note (fn.py fail reason) or the match's LOG line, and passes update docs/MATCHING-TIPS.md (skill "Learn").
#   config/gap_pad.tsv (per-unit compiler environment pad) config/size_small.txt (size-floor exemptions), config/size_large.txt (large-file pads) config/dstrip_units.txt (dead-stripped stand-ins) and config/port_native_units.txt (game units the port builds with native floats) are guarded the same way, here and in commit_doc_guard: only a human sets a pad.
doc_strays() {
  local f p k dst=build/stray/$STAMP
  for f in $(git diff --name-only HEAD -- docs/ config/gap_pad.tsv config/size_small.txt config/size_large.txt config/dstrip_units.txt config/port_native_units.txt | grep -vxE 'docs/(QUEUE\.md|MODELS\.tsv)'); do
    mkdir -p "$dst"; p=$dst/$1-${f//\//__}.patch; k=1; while [ -e "$p" ]; do k=$((k + 1)); p=$dst/$1-${f//\//__}.$k.patch; done
    git diff HEAD -- "$f" > "$p" && git restore --source=HEAD --staged --worktree -- "$f" && say "!!!!!! uncommitted edit of $f ($1) saved as $p and reverted: agents do not edit shared docs mid-batch (apply it by hand if it is worth keeping: git apply $p) !!!!!!"
  done
}
# commit_doc_guard ADDR PRE : the same rule for the agent's own commits (PRE = HEAD before the item): a docs/ change in PRE..HEAD other than
#   QUEUE.md/MODELS.tsv, and other than a LOG.md change that only adds lines (at most LOG_ADD_MAX, 4: the skill's one LOG line in the match
#   commit, wrapped), is saved as build/stray/<stamp>/<addr>-committed-docs__<file>.patch and amended out of HEAD (the file goes back to its
#   PRE content; only those paths are amended, nothing else staged is taken in). Logged loudly; the batch goes on.
LOG_ADD_MAX=${LOG_ADD_MAX:-4}
commit_doc_guard() {
  local pre=$2 f p k na nd bad=() dst=build/stray/$STAMP
  [ -n "$pre" ] && [ "$(git rev-parse HEAD)" != "$pre" ] || return 0
  for f in $(git diff --name-only "$pre" HEAD -- docs/ config/gap_pad.tsv config/size_small.txt config/size_large.txt config/dstrip_units.txt config/port_native_units.txt | grep -vxE 'docs/(QUEUE\.md|MODELS\.tsv)'); do
    if [ "$f" = docs/LOG.md ]; then read -r na nd _ <<< "$(git diff --numstat "$pre" HEAD -- "$f")"
      [ "${nd:-1}" = 0 ] && [ "${na:-0}" -le "$LOG_ADD_MAX" ] && continue; fi
    bad+=("$f")
  done
  [ ${#bad[@]} -gt 0 ] || return 0
  mkdir -p "$dst"
  for f in "${bad[@]}"; do
    p=$dst/$1-committed-${f//\//__}.patch; k=1; while [ -e "$p" ]; do k=$((k + 1)); p=$dst/$1-committed-${f//\//__}.$k.patch; done
    git diff "$pre" HEAD -- "$f" > "$p"
    if git cat-file -e "$pre:$f" 2>/dev/null; then git restore --source="$pre" --staged --worktree -- "$f"; else git rm -q --cached -- "$f"; rm -f -- "$f"; fi
    say "!!!!!! committed edit of $f by the agent ($1) saved as $p and amended out of HEAD: agents do not edit shared docs (apply it by hand if it is worth keeping: git apply $p) !!!!!!"
  done
  git commit -q --amend --no-edit --only -- "${bad[@]}" || say "!!!!!! amending the docs edit out of HEAD failed after $1 (see git status)"
}
# .gitignore guard (scripts/ignoreguard.sh): build/ (game data dumps), orig/, *.pnach, asm/, assets/, tools ... must stay ignored, or a
# pre-flight or agent commit could take them in; refuses loudly (exit 3) before anything is committed
if ! ig=$(scripts/ignoreguard.sh 2>&1); then
  say "!!!!!! pre-flight: .gitignore NO LONGER IGNORES build/, orig/, *.pnach, asm/ ... (scripts/ignoreguard.sh), refusing to start; restore it (git checkout .gitignore) !!!!!!"
  echo "$ig" | tee -a "$SUMMARY"; exit 3
fi
# pre-flight (safe when there is nothing to do): recover interrupted units, restore the cut-off item's row (fn.py inflight), requeue rows still left
# "interrupted run, never verified" (no saved row: a crash before 2026-12-12's inflight-for-every-tier, or a lost build/inflight.txt),
# apply build/park_pending.tsv, commit the queue/nonmatching bookkeeping, then require a clean tree and a byte-identical image (exit 3 otherwise)
# finish_done TAG : an item cut off after `fn.py done` passed but before its commit (row `matched`, src/<unit>.c untracked): re-check it (fn.py check:
#   build, make verify, objdiff) and commit the match; a cut-off parked-tier item is recorded as matched for its phase. If it no longer verifies,
#   the `fn.py recover` that follows saves it as an attempt as usual. Runs before every recover (pre-flight, and in run_item after a cut-off item).
finish_done() {
local u a
while read -r u a; do
  [ -n "$u" ] || continue
  if python3 -I scripts/fn.py check "$u" > "logs/$STAMP-preflight-$u.check" 2>&1; then
    git add "src/$u.c" config/cfiles.tsv config/splat.yaml docs/QUEUE.md; git add -u -- "nonmatching/$u.c" config/symbol_addrs.txt calib/symbols.tsv src/symbols.h 2>/dev/null
    if [ "$(python3 -I scripts/fn.py inflight tier "$a")" = parked ]; then
      python3 -I scripts/fn.py parked-attempt "$a" "$(python3 -I scripts/fn.py pct "$a")" 100 matched; python3 -I scripts/fn.py inflight clear; git add config/parked_attempts.tsv
    fi
    git commit -q -m "match: $(printf 'FUN_%08x (0x%X)' "$((a))" "$((a))")

Committed by batch.sh: the item was cut off after fn.py done had passed, before its commit; re-checked byte-identical (logs/$STAMP-preflight-$u.check, $1).

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>" && say "$1: committed the verified match $u ($a), cut off after fn.py done"
  else say "$1: $u ($a) was marked matched but no longer verifies (logs/$STAMP-preflight-$u.check); saved as an attempt"; fi
done < <(python3 -I scripts/fn.py donepending)
}
pf baseline
doc_strays pre-flight
finish_done pre-flight
python3 -I scripts/fn.py recover | grep -v '^recovered 0 ' | tee -a "$SUMMARY"
python3 -I scripts/fn.py inflight restore | sed 's/^/pre-flight: /' | tee -a "$SUMMARY"   # an item cut off by a signal (run_item restores the others at once): row back exactly as it was
# the restore puts config/cfiles.tsv and config/splat.yaml back, but build/slps.ld is only rewritten by `make split`: a unit the cut-off agent had
# started (fn.py start) would stay in the link and `make verify` would fail (2026-12-16, 0x14AAF0). Re-split whenever the split config is newer.
if [ ! -e build/split.stamp ] || [ config/cfiles.tsv -nt build/split.stamp ] || [ config/splat.yaml -nt build/split.stamp ]; then
  say "pre-flight: config/cfiles.tsv or config/splat.yaml is newer than the last split (an interrupted item's unit was reverted): make split"
  make -s split > "logs/$STAMP-preflight-split.txt" 2>&1 || say "pre-flight: make split FAILED (logs/$STAMP-preflight-split.txt)"
fi
for a in $(python3 -I scripts/fn.py interrupted); do python3 -I scripts/fn.py requeue "$a" | sed 's/^/pre-flight: /' | tee -a "$SUMMARY"; done
if [ -s build/park_pending.tsv ]; then say "pre-flight: park-pending:"; cut -f1 build/park_pending.tsv | sed 's/^/    /' | tee -a "$SUMMARY"; python3 -I scripts/fn.py park-pending | tee -a "$SUMMARY"; fi
# struct aliases (scripts/structguard.py, ranges from include/*.h): an interrupted attempt's uncommitted alias rows are dropped (logged); a COMMITTED
# symbol inside a struct/array global, or stale config/struct_ranges.tsv, stops the batch loudly (exit 3) - it breaks objdiff for every user of that struct
python3 -I scripts/struct_ranges.py 2>&1 | grep -v 'up to date' | sed 's/^/pre-flight: /' | tee -a "$SUMMARY"   # struct sizes (calib/symbols.tsv) after header changes; committed below if verify MATCHes
python3 -I scripts/structguard.py --drop-new 2>&1 | sed 's/^/pre-flight: /' | tee -a "$SUMMARY"
if ! sg=$(python3 -I scripts/structguard.py --fresh 2>&1); then
  say "!!!!!! pre-flight: SYMBOL INSIDE A STRUCT committed (or struct ranges stale), refusing to start; fix by hand with member access (docs/MATCHING-TIPS.md 'Struct members, not aliases') !!!!!!"
  echo "$sg" | tee -a "$SUMMARY"; exit 3
fi
# what pre-flight may commit: its own queue bookkeeping, plus the symbol declarations an interrupted attempt left behind (calib/symbols.tsv,
# config/symbol_addrs.txt, src/symbols.h; they belong to the nonmatching/ file that is committed with them) - only if make verify still MATCHes.
# Anything else dirty (src/*.c, a stray file...) is not committed: the clean-tree check below refuses.
PF_OK='^( M|\?\?) (docs/QUEUE.md|config/queue_pct.tsv|nonmatching/[^ ]*\.c|calib/symbols.tsv|config/symbol_addrs.txt|src/symbols.h)$'
pf=$(git status --porcelain | grep -E "$PF_OK" | sed 's/^...//')
if [ -n "$pf" ] && [ -z "$(git status --porcelain | grep -vE "$PF_OK")" ]; then
  if make -s $VJ verify > /dev/null 2>&1; then
    say "pre-flight: committing bookkeeping: $(echo $pf | tr '\n' ' ')"; git add $pf && git commit -q -m "queue: pre-flight before batch $STAMP (requeue/park bookkeeping, interrupted attempt's symbols)

Co-Authored-By: Claude Sonnet 5.5 <noreply@anthropic.com>"
  else say "pre-flight: make verify FAILED with the pending bookkeeping, not committing it"; fi
fi
# tools/mwccgap is an untracked clone; the local patch (patches/mwccgap-brokenpipe.patch) must be applied. Succeeds only if it is.
if ! git -C tools/mwccgap apply --check -R ../../patches/mwccgap-brokenpipe.patch 2>/dev/null; then
  say "!!!!!! WARNING: tools/mwccgap is missing patches/mwccgap-brokenpipe.patch (reapply: git -C tools/mwccgap apply ../../patches/mwccgap-brokenpipe.patch; see docs/TOOLS.md 'Local patches') !!!!!!"
fi
if [ -n "$(git status --porcelain)" ]; then say "working tree not clean, refusing to start"; git status --short | tee -a "$SUMMARY"; exit 3; fi
if ! make -s $VJ verify > /dev/null 2>&1; then say "make verify FAILED in pre-flight, refusing to start"; exit 3; fi
# permuter score-0 results are ported automatically (scripts/permport.py: substitute the function, fn.py check, make verify, commit; a failure is rolled back and left pending with a note in build/permuter/<name>/port.txt)
python3 -I scripts/permport.py 2>&1 | sed 's/^/pre-flight: permport: /' | tee -a "$SUMMARY"
if [ "${PIPESTATUS[0]}" -ne 0 ]; then say "permport failed or could not roll back, refusing to start"; exit 3; fi
# merge tier (CPU only): matched units that layout evidence puts in one file are merged (scripts/mergetier.py: filesplit candidates,
# filemerge, commit "merge: ..."; failures recorded in config/merge_attempts.tsv; name-prefix runs only listed in docs/MERGE-REVIEW.md). MERGE_TIER=0 skips it.
if [ "${MERGE_TIER:-1}" = 1 ]; then
  python3 -I scripts/mergetier.py 2>&1 | sed 's/^/pre-flight: merge: /' | tee -a "$SUMMARY"
  if [ "${PIPESTATUS[0]}" -ne 0 ]; then say "merge tier failed (tree not clean or make verify not MATCH), refusing to start"; exit 3; fi
fi
# references for the parked pick order: matched functions with similar target code (scripts/similar.py --open -> build/similar_open.tsv, < 1 s)
python3 -I scripts/similar.py --open > /dev/null 2>&1 || say "pre-flight: similar.py --open failed (the parked pick order goes without references)"
# re-eligibility rule 1 (2026-12-23): a deferred row whose matched sibling (similar.py >= 0.45) is newer than its last parked attempt is revived
# (one more parked attempt; a phase-done parked row with one is reopened by fn.py peek itself). REOPEN=0 skips.
if [ "${REOPEN:-1}" = 1 ] && [ -z "$(git status --porcelain -- docs/QUEUE.md)" ]; then
  rv=$(python3 -I scripts/fn.py reopen --apply 2>&1 | grep -P '^0x[0-9A-F]+\tdeferred\t')
  if [ -n "$rv" ]; then
    echo "$rv" | sed 's/^/pre-flight: reopen: revived /; s/\tdeferred\t/ /' | tee -a "$SUMMARY"
    git add docs/QUEUE.md && git commit -q -m "queue: revive $(echo "$rv" | cut -f1 | tr '\n' ' ')(new matched sibling since the last parked attempt)

$(echo "$rv" | tr '\t' ' ')" || say "pre-flight: reopen: commit failed"
  fi
fi
# claims in notes ("CODE MATCHES", "should be a full match", "unverified") are built: a match is committed, else the note says what the build gave
# (scripts/claimcheck.py; once per version of an attempt). CLAIMCHECK replaces the command (test-batch.sh).
${CLAIMCHECK:-python3 -I scripts/claimcheck.py} --all 2>&1 | sed 's/^/pre-flight: claimcheck: /' | tee -a "$SUMMARY"
[ "${PIPESTATUS[0]}" -eq 3 ] && { say "claimcheck could not restore the tree or image, refusing to start"; exit 3; }
# colouring tier (CPU only, no Claude): scripts/colorsolve.py's suggestions applied to register-only rows as variants, a match committed
# `match: ... via colortier` (scripts/colortier.py; once per version of an attempt); COLOR_TIER_MIN minutes at most (default 20, 0 skips).
if [ "${COLOR_TIER_MIN:-20}" != 0 ]; then
  ${COLORTIER:-python3 -I scripts/colortier.py} --max-min "${COLOR_TIER_MIN:-20}" 2>&1 | sed 's/^/pre-flight: colortier: /' | tee -a "$SUMMARY"
  [ "${PIPESTATUS[0]}" -eq 3 ] && { say "colortier could not restore the tree or image, refusing to start"; exit 3; }
fi
if [ -n "$(git status --porcelain)" ] || ! make -s $VJ verify > /dev/null 2>&1; then say "tree dirty or make verify FAILED after permport, refusing to start"; exit 3; fi
pf record pre-flight
if [ -z "${KOFXI_NIGHTLY:-}" ]; then
  awk -v h="$PERM_PARKED_H" 'BEGIN{exit !(h+0 > 0)}' && say "pre-flight: one-off batch, no permuter started (nightly only; routed rows wait in build/permuter_queue.tsv)"
elif awk -v h="$PERM_PARKED_H" 'BEGIN{exit !(h+0 > 0)}' && [ -x tools/dl/permuter/venv/bin/python ]; then
  pgrep -f scripts/permute_all.sh >/dev/null && say "pre-flight: permuter worker already running" || { start_worker; say "pre-flight: permuter worker started (parked tier ${PERM_PARKED_H}h/item, $PERM_JOBS jobs)"; }
fi

# clean_strays ADDR : untracked leftovers of the agent are MOVED (never deleted) to build/stray/<stamp>/ and logged. A leftover is
#   (a) any untracked file whose name contains .tmp/.new/.bak/.orig/.rej (symbols.h.tmp, LOG.md.tmpnote ...), or
#   (b) a 0-byte untracked file outside src/ include/ nonmatching/ calib/ config/.
# Anything else untracked (e.g. a non-scratch file under src/) is left alone and trips the dirty-tree stop (exit 4).
# strays_in_row counts consecutive items that left any; STRAY_MAX (3) in a row stops the batch (exit 4): the agent is not following the scratch rule.
clean_strays() {
  local addr=$1 f dst t k n=0
  while IFS= read -r f; do
    if [[ "$f" =~ \.(tmp|new|bak|orig|rej) ]] || { [ ! -s "$f" ] && [[ ! "$f" =~ ^(src|include|nonmatching|calib|config)/ ]]; }; then
      dst=build/stray/$STAMP; mkdir -p "$dst"
      t=$dst/$addr-${f//\//__}; k=1; while [ -e "$t" ]; do k=$((k + 1)); t=$dst/$addr-${f//\//__}.$k; done   # never overwrite an earlier stray (same address retried)
      mv -- "$f" "$t" && say "    stray file after $addr: moved $f ($(stat -c %s -- "$t") bytes) to $dst/" && n=$((n + 1))
    fi
  done < <(git ls-files --others --exclude-standard)
  if [ $n -gt 0 ]; then strays_in_row=$((strays_in_row + 1)); else strays_in_row=0; fi
}

# tier_limit ADDR : Opus attempt limit in the retry and parked tiers: OPUS_LIMIT_HI when the row's best recorded % is >= LIMIT_HI_MIN, else OPUS_LIMIT
tier_limit() { local p; p=$(python3 -I scripts/fn.py pct "$1"); if [ -n "$p" ] && awk -v p="$p" -v m="$LIMIT_HI_MIN" 'BEGIN{exit !(p+0 >= m+0)}'; then echo "$OPUS_LIMIT_HI"; else echo "$OPUS_LIMIT"; fi; }

# run_item MODEL ADDR LIMIT TAG : one headless attempt, then the housekeeping checks. Returns 0 to continue, 1 to stop the batch (code/reason set).
run_item() {
  local model=$1 addr=$2 limit=$3 tag=$4 log rc sz kb tmo turns pre
  log=logs/$STAMP-$addr$tag.txt; pre=$(git rev-parse HEAD)
  # the row as it is now (status, note, %): a cut-off item (usage limit, timeout, signal) puts it back exactly, in every tier (ITEM_TIER: todo/retry/parked)
  python3 -I scripts/fn.py inflight save "$addr" "${ITEM_TIER:-todo}"
  # time and turn budget scale with the function: ITEM_TIMEOUT / 120 turns per started KB of the row, at most ITEM_SCALE_MAX (3) times that
  sz=$(python3 -I scripts/fn.py size "$addr" 2>/dev/null); kb=$(( (${sz:-0} + 1023) / 1024 )); [ "$kb" -lt 1 ] && kb=1; [ "$kb" -gt "$ITEM_SCALE_MAX" ] && kb=$ITEM_SCALE_MAX
  tmo=$((ITEM_TIMEOUT * kb)); turns=$((120 * kb))
  say "    [$model] $addr -> $log${sz:+ (${sz} bytes: timeout ${tmo}s, $turns turns)}"
  # turn guard (scripts/turnguard.py, a PreToolUse hook in .claude/settings.json): after TURNGUARD_MAX (40) tool calls without a better
  # fn.py check result the agent may only record its best attempt; KOFXI_ITEM switches it on for this item only, with a fresh state
  rm -rf build/turnguard
  KOFXI_ITEM=$addr timeout "$tmo" claude --model "$model" -p "/match-function $addr (attempt limit $limit). Work on this address only, then stop.${PROMPT_EXTRA:+

$PROMPT_EXTRA}" \
    --permission-mode acceptEdits --max-turns "$turns" --allowedTools "${ALLOWED[@]}" > "$log" 2>&1
  rc=$?
  tg=$(python3 -I -c 'import json;s=json.load(open("build/turnguard/state.json"));print("%d %s %s"%(s.get("denied",0),s["calls"],s["best"]))' 2>/dev/null)
  if [ -n "$tg" ]; then read -r tg_denied tg_calls tg_best <<< "$tg"
    [ "$tg_denied" != 0 ] && say "    turn guard: hard stop on $addr after $tg_calls tool calls (best ${tg_best}%; build/turnguard_stops.tsv)"; fi
  if [ $rc -ne 0 ]; then
    reason="claude exited with $rc on $addr (see $log; 124 = per-item timeout, otherwise e.g. usage limit)"
    if [ $rc -eq 124 ]; then code=8; else code=7; fi
    # sign-in/auth failure, distinct from a usage limit: an auth error in the item log, or no 'resets' line and `claude auth status` says signed out
    if [ $rc -ne 124 ] && { python3 -I scripts/authcheck.py log "$log" || { ! grep -qi 'resets' "$log" && ! python3 -I scripts/authcheck.py status > /dev/null 2>&1; }; }; then
      code=10; reason="!!!!!! CLAUDE SIGN-IN/AUTH FAILURE on $addr (claude exited $rc, see $log): not a usage limit, nothing to wait for. Run \`claude auth login\` or set up the long-lived token (docs/TOOLS.md 'Sign-in for the nightly unit'), then restart !!!!!!"
    fi
    commit_doc_guard "$addr" "$pre"; finish_done "    after $addr"; python3 -I scripts/fn.py recover | tee -a "$SUMMARY"
    python3 -I scripts/fn.py inflight restore | sed 's/^/    /' | tee -a "$SUMMARY"   # now, not at the next pre-flight (there may be none, e.g. permuter-only after a weekly limit)
    return 1
  fi
  clean_strays "$addr"; doc_strays "$addr"; commit_doc_guard "$addr" "$pre"
  if [ "$(git status --porcelain)" = " M config/symbol_addrs.txt" ]; then   # generated by `make split`; the only legitimate leftover
    git add config/symbol_addrs.txt && git commit -q -m "build: regenerate symbol_addrs after $addr

Co-Authored-By: Claude Sonnet 5.5 <noreply@anthropic.com>"
  fi
  if [ -n "$(git status --porcelain)" ]; then
    # the skill commits its own work; leftovers mean an unfinished item
    finish_done "    after $addr"; python3 -I scripts/fn.py recover | tee -a "$SUMMARY"
    python3 -I scripts/fn.py inflight restore | sed 's/^/    /' | tee -a "$SUMMARY"
    if [ -n "$(git status --porcelain)" ]; then reason="dirty tree after $addr, stopped (git status below)"; code=4; git status --short | tee -a "$SUMMARY"; return 1; fi
  fi
  python3 -I scripts/fn.py inflight clear   # the item ran to its end: its outcome stands
  if ! make -s $VJ verify > "$log.verify" 2>&1; then reason="make verify FAILED after $addr, stopped (see $log.verify)"; code=5; return 1; fi
  # port-row guard (scripts/portguard.py): a changed attempt of a unit with a port_verified/port_pending row is kept only if its mipsdiff
  # recheck (stored recipe) finds the original's behaviour; otherwise the previous attempt is restored and the new one saved in build/rejected/
  python3 -I scripts/portguard.py "$pre" "$addr" 2>&1 | sed 's/^/    /' | tee -a "$SUMMARY"
  if [ "${PIPESTATUS[0]}" -ne 0 ]; then reason="portguard.py could not restore the attempt of $addr (git status below)"; code=4; git status --short | tee -a "$SUMMARY"; return 1; fi
  if [ $strays_in_row -ge "$STRAY_MAX" ]; then reason="stray files after $STRAY_MAX items in a row (moved to build/stray/$STAMP/); the agent is ignoring the scratch rule (build/scratch/)"; code=4; return 1; fi
  return 0
}

# run_naming : one naming-tier bundle (agent proposes, batch.sh applies). Returns 1 to stop the batch (code/reason set), 2 when no bundle is left.
named=0; named_bundles=0
run_naming() {
  local bid ctx log out rc pre res
  bid=$(python3 -I $NTOOL peek); [ "$bid" = none ] && { reason="naming tier: no todo bundle left"; return 2; }
  ctx=$(python3 -I $NTOOL context "$bid") || { reason="$NTOOL context failed for $bid"; code=6; return 1; }
  log=logs/$STAMP-naming-$bid.txt; out=build/scratch/naming-$bid.tsv; pre=$(git rev-parse HEAD); rm -f "$out"; mkdir -p build/scratch
  say "[$i/$N] naming bundle $bid [$NAMING_MODEL] -> $log"
  timeout "$NAMING_TIMEOUT" claude --model "$NAMING_MODEL" -p "Read $ctx and follow its instructions: write your proposals to $out and nothing else, then stop." \
    --permission-mode acceptEdits --max-turns "$NAMING_TURNS" --allowedTools Read Grep Glob Write "Bash(python3 -I scripts/fn.py info *)" > "$log" 2>&1
  rc=$?
  if [ $rc -ne 0 ]; then
    reason="claude exited with $rc on naming bundle $bid (see $log; 124 = timeout, otherwise e.g. usage limit)"
    if [ $rc -eq 124 ]; then code=8; else code=7; fi
    if [ $rc -ne 124 ] && { python3 -I scripts/authcheck.py log "$log" || { ! grep -qi 'resets' "$log" && ! python3 -I scripts/authcheck.py status > /dev/null 2>&1; }; }; then
      code=10; reason="!!!!!! CLAUDE SIGN-IN/AUTH FAILURE on naming bundle $bid (claude exited $rc, see $log): not a usage limit, nothing to wait for. Run \`claude auth login\` or set up the long-lived token (docs/TOOLS.md 'Sign-in for the nightly unit'), then restart !!!!!!"
    fi
    commit_doc_guard "naming-$bid" "$pre"; return 1
  fi
  clean_strays "naming-$bid"; doc_strays "naming-$bid"; commit_doc_guard "naming-$bid" "$pre"
  if [ "$(git rev-parse HEAD)" != "$pre" ] || [ -n "$(git status --porcelain --untracked-files=no)" ]; then
    reason="naming bundle $bid: the agent changed tracked files or committed (it may only write $out), stopped (git status below)"; code=4; git status --short | tee -a "$SUMMARY"; return 1
  fi
  [ -s "$out" ] || say "    naming bundle $bid: no proposals file"
  res=$(KOFXI_NAMING_APPLY=1 NAMING_MODEL="$NAMING_MODEL" python3 -I $NTOOL apply "$bid" "$out" 2>&1); say "    $res"
  named_bundles=$((named_bundles + 1)); named=$((named + $(echo "$res" | sed -n 's/.*, \([0-9]*\) renamed.*/\1/p' | head -1 | grep . || echo 0)))
  if [ -n "$(git status --porcelain --untracked-files=no)" ]; then reason="dirty tree after naming bundle $bid, stopped"; code=4; git status --short | tee -a "$SUMMARY"; return 1; fi
  if ! make -s $VJ verify > "$log.verify" 2>&1; then reason="make verify FAILED after naming bundle $bid, stopped (see $log.verify)"; code=5; return 1; fi
  return 0
}

# run_readtier : one struct or permclean item (scripts/structtier.py, scripts/permcleantier.py): the agent edits the item's files, the
# tool's gate checks the edit set, builds everything (make verify, layout check, census, port build, native-fight) and commits
# `struct: UNIT ...` / `permclean: UNIT ...` or restores. Returns 1 to stop the batch (code/reason set), 2 when no item is left.
read_done=0; read_items=0
run_readtier() {
  local id ctx log rc pre res tools
  id=$(python3 -I $RTOOL peek); [ "$id" = none ] && { reason="$TIER tier: no todo item left"; return 2; }
  ctx=$(python3 -I $RTOOL context "$id") || { reason="$RTOOL context failed for $id"; code=6; return 1; }
  log=logs/$STAMP-$TIER-$id.txt; pre=$(git rev-parse HEAD); mkdir -p build/scratch
  say "[$i/$N] $TIER item $id [$READ_MODEL] -> $log"
  tools=(Read Grep Glob Edit Write "Bash(python3 -I scripts/fn.py check *)" "Bash(python3 -I scripts/fn.py info *)" "Bash(make -s verify)" "Bash(make verify)")
  [ "$TIER" = struct ] && tools+=("Bash(python3 -I scripts/layoutcheck.py add *)" "Bash(python3 -I scripts/layoutcheck.py model)")
  timeout "$READ_TIMEOUT" claude --model "$READ_MODEL" -p "Read $ctx and follow its instructions, then stop." \
    --permission-mode acceptEdits --max-turns "$READ_TURNS" --allowedTools "${tools[@]}" > "$log" 2>&1
  rc=$?
  if [ $rc -ne 0 ]; then
    reason="claude exited with $rc on $TIER item $id (see $log; 124 = timeout, otherwise e.g. usage limit)"
    if [ $rc -eq 124 ]; then code=8; else code=7; fi
    if [ $rc -ne 124 ] && { python3 -I scripts/authcheck.py log "$log" || { ! grep -qi 'resets' "$log" && ! python3 -I scripts/authcheck.py status > /dev/null 2>&1; }; }; then
      code=10; reason="!!!!!! CLAUDE SIGN-IN/AUTH FAILURE on $TIER item $id (claude exited $rc, see $log): not a usage limit, nothing to wait for. Run \`claude auth login\` or set up the long-lived token (docs/TOOLS.md 'Sign-in for the nightly unit'), then restart !!!!!!"
    fi
    # an interrupted edit: the gate restores it (no commit of the edit, the try recorded)
    KOFXI_TIER_APPLY=1 TIER_FORCE_FAIL=1 python3 -I $RTOOL gate "$id" "$pre" 2>&1 | sed 's/^/    /' | tee -a "$SUMMARY"
    commit_doc_guard "$TIER-$id" "$pre"; return 1
  fi
  clean_strays "$TIER-$id"; doc_strays "$TIER-$id"; commit_doc_guard "$TIER-$id" "$pre"
  if [ "$(git rev-parse HEAD)" != "$pre" ]; then
    reason="$TIER item $id: the agent committed (only the gate commits), stopped"; code=4; git log --oneline "$pre"..HEAD | tee -a "$SUMMARY"; return 1
  fi
  res=$(KOFXI_TIER_APPLY=1 python3 -I $RTOOL gate "$id" "$pre" 2>&1); rc=$?; say "    $(echo "$res" | tail -1)"
  read_items=$((read_items + 1)); [ $rc -eq 0 ] && echo "$res" | tail -1 | grep -q ': done' && read_done=$((read_done + 1))
  if [ $rc -eq 4 ]; then reason="$TIER item $id: native-fight's probe build failed (a tooling error, not the item: build/nativediff-build.log); the item stays todo, stopped"; code=6; return 1; fi
  if [ $rc -eq 3 ]; then reason="$TIER item $id: the gate could not restore the tree (git status below)"; code=4; git status --short | tee -a "$SUMMARY"; return 1; fi
  if [ -n "$(git status --porcelain --untracked-files=no)" ]; then reason="dirty tree after $TIER item $id, stopped"; code=4; git status --short | tee -a "$SUMMARY"; return 1; fi
  if ! make -s $VJ verify > "$log.verify" 2>&1; then reason="make verify FAILED after $TIER item $id, stopped (see $log.verify)"; code=5; return 1; fi
  return 0
}

for ((i = 1; i <= N; i++)); do
  if [ "$TIER" = naming ] || [ "$TIER" = members ] || [ "$TIER" = struct ] || [ "$TIER" = permclean ]; then pf baseline   # renames and readability edits: the code is unchanged, a fresh baseline, nothing recorded
  elif [ $i -gt 1 ]; then pf record "$cur"; fi   # the item before (the tree is clean here: a dirty one breaks out of the loop)
  routed=0
  if [ "$TIER" = naming ] || [ "$TIER" = members ]; then run_naming; nr=$?; [ $nr -eq 0 ] && continue; [ $nr -eq 2 ] && code=0; break; fi
  if [ "$TIER" = struct ] || [ "$TIER" = permclean ]; then run_readtier; nr=$?; [ $nr -eq 0 ] && continue; [ $nr -eq 2 ] && code=0; break; fi
  addr=$(python3 -I scripts/fn.py peek ${TIER:+--tier $TIER})
  if [ "$addr" = none ]; then reason="queue empty"; break; fi
  say "[$i/$N] $addr"; cur=$addr
  is_retry=0; [ "$(python3 -I scripts/fn.py status "$addr")" = retry ] && is_retry=1
  is_parked=0; [ "$TIER" = parked ] && [ "$(python3 -I scripts/fn.py status "$addr")" = parked ] && is_parked=1
  if [ $is_parked = 1 ]; then   # parked tier: one Opus attempt with the group notes; the outcome is decided below (matched / permuter / deferred / parked)
    pbefore=$(python3 -I scripts/fn.py pct "$addr")
    prior_opus=$(awk -F'\t' -v a="$addr" '$2 == a && $4 == "opus"' docs/MODELS.tsv 2>/dev/null | wc -l)
    prior_nogain=$(awk -F'\t' -v a="$(printf '0x%x' "$addr")" '$1 == a && $6 == "no-gain"' config/parked_attempts.tsv 2>/dev/null | wc -l)
    lim=$(tier_limit "$addr"); opus_used=$((opus_used + 1)); say "    parked tier: $OPUS_MODEL (best ${pbefore:-none}%, attempt limit $lim, earlier Opus attempts $prior_opus, no-gain parked attempts $prior_nogain)"
    ITEM_TIER=parked PROMPT_EXTRA="This is a parked row (the queue gave up on it once). When local variants stop gaining, change the kind of transformation (docs/MWCC-LEARNINGS.md \"Structural levers\"). Context:
$(python3 -I scripts/fn.py brief "$addr")" run_item "$OPUS_MODEL" "$addr" "$lim" "-opus" || break
    model=$OPUS_MODEL; st=$(python3 -I scripts/fn.py status "$addr")
    if [ "$st" != matched ]; then
      pafter=$(python3 -I scripts/fn.py pct "$addr"); unit=$(python3 -I scripts/fn.py unitof "$addr"); size=$(python3 -I scripts/fn.py size "$addr")
      kind=$(python3 -I scripts/diffkind.py "$unit" "$addr" "${size:-0}" 2>>"$SUMMARY"); krc=$?
      gain=$(awk -v b="${pbefore:-0}" -v a="${pafter:-0}" 'BEGIN{print (a+0 > b+0) ? "gain" : "no-gain"}')
      if [ $krc -ne 0 ]; then res=tooling; st=tooling; python3 -I scripts/fn.py park "$addr" "parked tier $STAMP: diffkind exited $krc (tooling)" --keep-note | tee -a "$SUMMARY"
      elif perm_ok "$pafter" "$kind"; then
        res=permuter; routed=1; perm_routed=$((perm_routed + 1)); python3 -I scripts/fn.py park "$addr" "parked tier $STAMP: ${pafter}% ($kind) -> permuter" --keep-note | tee -a "$SUMMARY"
        printf 'FUN_%08x\t%s\n' "$((addr))" "$unit" >> build/permuter_queue.tsv; start_worker; say "    $addr: ${pafter}% ($kind) -> permuter queue"
      elif [ -z "$pafter" ]; then   # no attempt on record at all (a low % alone no longer defers: below 80% matched 29% in phase 1)
        res=deferred; python3 -I scripts/fn.py defer "$addr" "parked tier $STAMP: no attempt recorded after a fresh $OPUS_MODEL attempt" | tee -a "$SUMMARY"
      elif [ "$gain" = no-gain ] && [ $((prior_opus + prior_nogain)) -ge 1 ]; then
        res=deferred; python3 -I scripts/fn.py defer "$addr" "parked tier $STAMP: no gain (${pbefore}% -> ${pafter}%) on a second $OPUS_MODEL attempt" | tee -a "$SUMMARY"
      else
        res=$gain; python3 -I scripts/fn.py park "$addr" "parked tier $STAMP: ${pbefore}% -> ${pafter}% ($gain)" --keep-note | tee -a "$SUMMARY"
      fi
      python3 -I scripts/fn.py parked-attempt "$addr" "$pbefore" "$pafter" "$res"
      git add docs/QUEUE.md config/parked_attempts.tsv && git commit -q -m "queue: parked tier $addr: $res (${pbefore:-none}% -> ${pafter:-none}%)

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>"
      [ "$st" = tooling ] || st=$res
      # a claim the agent left in its note ("should be a full match", "unverified", "CODE MATCHES") is built before the row rests (scripts/claimcheck.py)
      ${CLAIMCHECK:-python3 -I scripts/claimcheck.py} "$addr" 2>&1 | sed 's/^/    /' | tee -a "$SUMMARY"
      case "${PIPESTATUS[0]}" in
        10) st=matched; matched=$((matched + 1)); say "    $addr: the note's claim checked: MATCH (committed)";;
        3) reason="claimcheck could not restore the tree or image after $addr, stopped"; code=3; break;;
      esac
    else
      python3 -I scripts/fn.py parked-attempt "$addr" "$pbefore" 100 matched
      git add config/parked_attempts.tsv && git commit -q -m "queue: parked tier $addr matched

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>"
    fi
  elif [ $is_retry = 1 ]; then   # retry tier (end of the queue): skip Sonnet, Opus first; then permuter if >= PERM_MIN% register-only; then park
    lim=$(tier_limit "$addr"); opus_used=$((opus_used + 1)); say "    retry tier: $OPUS_MODEL first ($opus_used), attempt limit $lim (best $(python3 -I scripts/fn.py pct "$addr" | grep . || echo none)%)"
    ITEM_TIER=retry run_item "$OPUS_MODEL" "$addr" "$lim" "-opus" || break
    model=$OPUS_MODEL; st=$(python3 -I scripts/fn.py status "$addr")
    [ "$st" = retry ] && st=failed   # ended without a result: park below
  else
    ITEM_TIER=todo run_item "$SONNET_MODEL" "$addr" "$LIMIT" "" || break
    st=$(python3 -I scripts/fn.py status "$addr"); model=$SONNET_MODEL
  fi
  if [ $is_parked = 0 ] && [ "$st" = failed ] && { [ $is_retry = 1 ] || [ "$opus_used" -lt "$OPUS_MAX" ]; }; then
    pct=$(python3 -I scripts/fn.py pct "$addr")   # structured (config/queue_pct.tsv, written by fn.py fail), not parsed from the note text
    unit=$(python3 -I scripts/fn.py unitof "$addr"); size=$(python3 -I scripts/fn.py size "$addr")
    kind=$(python3 -I scripts/diffkind.py "$unit" "$addr" "${size:-0}" 2>>"$SUMMARY"); krc=$?
    if [ $krc -ne 0 ]; then   # our own step failed (exit code, not the agent's transcript): a tooling error, not a match miss -> requeue, do not park
      say "    TOOLING ERROR: diffkind exited $krc on $addr; item requeued, not parked"
      python3 -I scripts/fn.py requeue "$addr" | tee -a "$SUMMARY"
      git add docs/QUEUE.md && git commit -q -m "queue: requeue $addr after a diffkind tooling error

Co-Authored-By: Claude Sonnet 5.5 <noreply@anthropic.com>"
      st=tooling
    elif perm_ok "$pct" "$kind"; then
      # >= PERM_MIN% and register-only, or <= PERM_NONREG_MAX non-register words: the permuter is the right tool, not Opus (worker: scripts/permute_all.sh)
      perm_routed=$((perm_routed + 1)); routed=1
      say "    $addr: ${pct}%, differences are register-only or nearly ($kind) -> permuter queue (build/permuter_queue.tsv)"
      printf 'FUN_%08x\t%s\n' "$((addr))" "$unit" >> build/permuter_queue.tsv
      start_worker
    elif [ $is_retry = 0 ] && [ -n "$pct" ] && awk -v p="$pct" -v m="$ESC_MIN" 'BEGIN{exit !(p+0 >= m+0)}'; then
      say "    $addr: ${pct}%, difference kind: ${kind:-unknown}"
      opus_used=$((opus_used + 1))
      say "    escalating $addr to $OPUS_MODEL (best attempt ${pct}%, retry $opus_used/$OPUS_MAX)"
      python3 -I scripts/fn.py requeue "$addr" | tee -a "$SUMMARY"
      git add docs/QUEUE.md && git commit -q -m "queue: retry $addr with $OPUS_MODEL

Co-Authored-By: Claude Sonnet 5.5 <noreply@anthropic.com>"
      ITEM_TIER=retry run_item "$OPUS_MODEL" "$addr" "$OPUS_LIMIT" "-opus" || break
      st=$(python3 -I scripts/fn.py status "$addr"); model=$OPUS_MODEL
      if [ "$st" = todo ]; then   # the retry ended without matching or failing: park it rather than loop on it (never skip: skip is human-only)
        python3 -I scripts/fn.py park "$addr" "parked after batch $STAMP: retry with $OPUS_MODEL ended without a result (see $STAMP logs)" --keep-note | tee -a "$SUMMARY"
        git add docs/QUEUE.md && git commit -q -m "queue: park $addr after interrupted retry

Co-Authored-By: Claude Sonnet 5.5 <noreply@anthropic.com>"; parked=$((parked + 1)); st=parked
      fi
    fi
  fi
  if [ "$st" = failed ] && [ "$routed" != 1 ]; then   # stop-loss: failed every stage (Sonnet, Opus retry) -> parked with its notes, revisit after the struct/naming passes
    python3 -I scripts/fn.py park "$addr" "parked after batch $STAMP" --keep-note | tee -a "$SUMMARY"
    git add docs/QUEUE.md && git commit -q -m "queue: park $addr (stop-loss)

Co-Authored-By: Claude Sonnet 5.5 <noreply@anthropic.com>"; parked=$((parked + 1)); st=parked
  fi
  say "    status: $st ($model)"
  printf '%s\t%s\t%s\n' "$addr" "$st" "$model" >> "$MODELS"
  if [ "$st" = matched ]; then
    matched=$((matched + 1)); fails=0
    [ "$model" = "$OPUS_MODEL" ] && opus_matched=$((opus_matched + 1))
  else
    failed=$((failed + 1))
    # infrastructure-like miss, judged by our own steps and the recorded result, never by the agent's transcript:
    #   tooling error above (diffkind exit code), no attempt recorded (no best % / 0%), empty item log, or the final saved attempt does not compile
    #   (diffkind prints `error` for it). A real attempt that parks at 40% is not one.
    ipct=$(python3 -I scripts/fn.py pct "$addr"); ilog=logs/$STAMP-$addr.txt; { [ $is_retry = 1 ] || [ $is_parked = 1 ]; } && ilog=logs/$STAMP-$addr-opus.txt
    why=""
    if [ "$st" = tooling ]; then why="tooling error"
    elif [ -z "$ipct" ] || awk -v p="$ipct" 'BEGIN{exit !(p+0 <= 0)}'; then why="no attempt recorded (best=${ipct:-none})"
    elif [ ! -s "$ilog" ]; then why="empty item log"
    elif [ -f "nonmatching/$(python3 -I scripts/fn.py unitof "$addr").c" ]; then
      fk=$(python3 -I scripts/diffkind.py "$(python3 -I scripts/fn.py unitof "$addr")" "$addr" "$(python3 -I scripts/fn.py size "$addr")" 2>>"$SUMMARY"); frc=$?
      if [ $frc -ne 0 ]; then why="tooling error (diffkind exit $frc)"; elif [ "$fk" = error ]; then why="final saved attempt does not compile"; fi
    fi
    if [ -n "$why" ]; then fails=$((fails + 1)); say "    infrastructure-like miss ($fails/$INFRA_MAX): $why"; else fails=0; fi
  fi
  if [ $fails -ge "$INFRA_MAX" ]; then reason="$INFRA_MAX consecutive infrastructure-like misses (tooling error, no attempt, or non-compiling final attempt)"; code=6; break; fi
done
[ "$cur" != none ] && [ "$TIER" != naming ] && [ "$TIER" != members ] && [ "$TIER" != struct ] && [ "$TIER" != permclean ] && [ -z "$(git status --porcelain)" ] && pf record "$cur"
say "stopped: $reason"
if make -s $VJ verify 2>&1 | tail -1 | tee -a "$SUMMARY" | grep -q MATCH; then :; else say "WARNING: image does not verify"; [ $code -eq 0 ] && code=5; fi
say "this batch: $matched matched ($opus_matched by $OPUS_MODEL), $failed not matched, $opus_used $OPUS_MODEL retries, $perm_routed routed to the permuter, $parked parked$({ [ "$TIER" = naming ] || [ "$TIER" = members ]; } && echo ", $TIER: $named_bundles bundles, $named renamed")$({ [ "$TIER" = struct ] || [ "$TIER" = permclean ]; } && echo ", $TIER: $read_items items, $read_done committed")"
# one commit for the model log (tracked: docs/MODELS.tsv = batch, address, result, model)
if [ -s "$MODELS" ] && [ -z "$(git status --porcelain)" ]; then
  awk -v b="$STAMP" '{print b "\t" $0}' "$MODELS" >> docs/MODELS.tsv
  git add docs/MODELS.tsv && git commit -q -m "log: models used in batch $STAMP

Co-Authored-By: Claude Sonnet 5.5 <noreply@anthropic.com>"
fi
python3 -I scripts/progress.py 2>&1 | head -1 | tee -a "$SUMMARY"
exit $code
