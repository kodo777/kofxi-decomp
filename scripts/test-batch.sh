#!/usr/bin/env bash
# Regression test for scripts/batch.sh's housekeeping (stray files, dirty tree, STRAY_MAX), with a stub `claude` instead of the real agent.
#   scripts/test-batch.sh [--quick | --full | --only=GROUP,...] [--base=REF] [--fresh] [--clean]
# Quick (default): only the scenario groups the change needs (scripts/tb_groups.py maps the files changed since the last full pass, or since
# the merge-base with master on a branch, to groups; `none` -> nothing to run, exit 0). --full: every group, permuter workers paused by default,
# the pass recorded in build/test-batch/last_full.txt (the quick base on master): run it before merging tool changes to master and weekly.
# Groups (blocks `if tb_group NAME; then` ... `fi  # NAME`): stray restart alias permok parked merge auth overnight permute guards naming members readtier doccommit.
# A throwaway git worktree of HEAD (build/test-batch/wt, detached) runs the REAL scripts/batch.sh; the stub `claude` on PATH performs one scripted
# action per item and exits 0. Nothing touches the main checkout: tools/ entries, orig/ (the ELF) and analysis are symlinked READ-ONLY into the worktree, the permuter
# is disabled (PERM_MIN=101, OPUS_MAX=0, PERM_PARKED_H=0, no build/permuter in the worktree), and at the end the script checks that nothing under the real
# tools/, orig/ or analysis/ was modified (PYTHONDONTWRITEBYTECODE=1 keeps python from writing caches there).
# By default an existing worktree (build/test-batch/wt) is reused (skips copying build/ and the full rebuild; first run: a few minutes) and kept
# afterwards (inspect build/test-batch/wt/logs and build/stray/).  --fresh  recreate it;  --clean  remove it afterwards.  (--reuse/--keep: the
# defaults, accepted.)  Only one test-batch at a time: build/test-batch.lock (the outer run's PID; a second run refuses with exit 9, a stale lock is removed
# with a line). The run is a session of its own: at exit or timeout every process left in it is killed. Permuter workers of this checkout are
# paused (SIGSTOP) for a full run and resumed at exit; a quick run leaves them running (TB_PERMUTER=pause|refuse|run overrides).
# Run from a linked worktree (git worktree add), it first links/copies the main checkout's ignored build inputs into that worktree (provision).
# Scenarios (N = items per batch; every stub item otherwise does nothing, so it is an "unmatched" item):
#   zero      item leaves a 0-byte file at the repo root          -> moved to build/stray/<stamp>/, batch finishes (exit 0)
#   tmpnote   item leaves docs/LOG.md.tmpnote                      -> moved, exit 0
#   srcstray  item leaves a non-empty untracked file in src/       -> NOT moved, dirty tree, exit 4
#   three     three items in a row each leave a stray              -> STRAY_MAX, exit 4 after item 3
#   scratch   item writes only build/scratch/note.txt              -> nothing moved, exit 0
#   restart   restart after an item was interrupted mid-attempt (unit started, never committed, symbol declarations added) plus a pending
#             park entry (build/park_pending.tsv for a failed row) -> pre-flight recovers, requeues, parks, commits that bookkeeping, runs, exit 0
#   restartsrc same, plus an untracked src/oops.c that pre-flight did not produce -> nothing committed, "working tree not clean", exit 3
#   aliasleft  an uncommitted calib/symbols.tsv row inside g_sides (interrupted attempt) -> dropped and logged, batch runs, exit 0
#   aliascommit the same row committed -> pre-flight refuses loudly naming the member form, exit 3; fn.py check refuses too
#   skip       fn.py skip without --human -> exit 2, row unchanged; with --human -> skip
#   retrypark  a 96% failure escalates to the Opus retry, which ends without a result -> parked with the reason, never skipped
#   attempt limits: retry/parked tiers pass (attempt limit 6) for a row already >= 95%, 3 otherwise (prompt recorded by the stub)
#   authout    `claude auth status` says signed out -> pre-flight refuses, exit 10, no item run;  authsoon: ends in 1 day -> loud WARNING, runs
#   parkedrm   a cut-off parked-tier item that left a staged deletion of its saved attempt (D + ??) -> pre-flight restores the row (parked),
#              the attempt is tracked and committed, tree clean, exit 0
#   order      config/parked_order.txt: a listed low-% row is picked before every unlisted one; with `only`, unlisted rows are not picked
#   doneint    a cut-off parked-tier item after `fn.py done` passed (a real matched unit turned back into a parked 99.99% row) that also edited
#              docs/MATCHING-TIPS.md -> the match is committed (and recorded for the phase); the doc edit is saved to build/stray/ as a patch and reverted
#   members    member naming tier (--tier members): one valid + one bad-style + one existing-name proposal -> one member renamed in
#              include/actor.h and its uses, committed `members: bundle ...`, bundle done
#   naming     naming tier: one valid + one bad-style + one Alt proposal -> one applied with its desc comment, committed, bundle done; namingedit: agent edits a tracked file -> exit 4
#   doccommit  the agent commits a docs/ edit (not QUEUE/MODELS, not an appended LOG line) and a config/gap_pad.tsv line -> saved under build/stray/, amended out of HEAD
#   authfail   an item log with an auth error (plus the routine expiry warning every log has) -> exit 10, not 7; overnight.sh stops on it, no sleep
#   allempty   overnight.sh with every tier empty and time left on the cap -> permuter only until the cap (stub worker), no Claude call, exit 0
#   mergecomments  merge tier with the real filemerge on two small units with comments of every kind -> merged, every comment kept above its
#              function, MATCH; a merge that would drop a comment -> REFUSED, exit 2, units untouched
#   mergekr    real filemerge with a K&R definition, a unit's #pragma push/pop, a PORT_UNIT_ guard and a known census row ->
#              MATCH, no forward prototype, pragma stays with its function, guard and row renamed to the merged unit
#   mergezeropad the join rule on synthetic bytes (scripts/rangejoin.py), and real filemerge on an adjacent pair whose data ranges are only
#              zero padding apart (picked at runtime; pairs whose merge does not compile are skipped) -> MATCH,
#              one joined data range in the merged cfiles row
#   (every stub item log starts with the routine "sign-in ends between" warning: the usage-limit scenarios must still exit 7)
# Exit status 0 only if every scenario behaved as listed.
set -u
# hang guard: the whole run under `timeout` (TB_TIMEOUT s, default 10800 = 3 h since 2026-12-29: a full run took 1 h 58 min that day, ~80 min on 2026-12-07, ~55 before; the real-tree checks (port determinism, native fight, port guard) run in the background from the start (doccommit edits config/gap_pad.tsv: two full rebuilds; naming applies a rename: split + verify); on expiry its whole process group is killed, sleeps included),
# and every batch.sh/overnight.sh/permute_only.sh call under SCEN_TIMEOUT s (default 600, function T), so a hang fails loudly
# The outer run (this block) holds the lock, pauses the permuter, runs the inner run in a session of its own and, whatever way that ends
# (pass, fail, timeout, Ctrl-C/TERM), kills every process left in that session: a scenario's `timeout` puts batch.sh in a process group of its
# own, which a group kill misses (2026-12-06: a batch.sh outlived a timed-out run, kept running and blocked the next one).
if [ -z "${TB_INNER:-}" ]; then
  ROOT=$(cd "$(dirname "$0")/.." && pwd); cd "$ROOT" || exit 2; mkdir -p build/test-batch build/permuter
  # mode: quick (default) runs only the scenario groups the change needs (scripts/tb_groups.py: files changed since the last full pass on
  # master, or since the merge-base on a branch); --full runs every group, pauses the permuter by default and records the pass in
  # build/test-batch/last_full.txt; --only=G1,G2 runs those groups; --base=REF sets the quick base
  MODE=quick; ONLY=; TBB=
  for a in "$@"; do case "$a" in --full) MODE=full;; --quick) MODE=quick;; --only=*) MODE=only; ONLY=${a#--only=};; --base=*) TBB=${a#--base=};;
    --fresh|--clean|--reuse|--keep) ;; *) echo "usage: scripts/test-batch.sh [--quick | --full | --only=GROUP,...] [--base=REF] [--fresh] [--clean]"; exit 2;; esac; done
  ALLG="stray restart alias permok parked merge auth overnight permute guards naming members readtier doccommit portfix"
  if [ -n "${TB_LOCKTEST:-}" ] || [ $MODE = full ]; then TB_GROUPS=all; MODE=full
  elif [ $MODE = only ]; then for g in ${ONLY//,/ }; do [[ " $ALLG " == *" $g "* ]] || { echo "unknown group '$g' (groups: $ALLG)"; exit 2; }; done; TB_GROUPS=$ONLY
  else TB_GROUPS=$(python3 -I scripts/tb_groups.py ${TBB:+--base "$TBB"} 2> build/test-batch/groups.why) || { cat build/test-batch/groups.why; exit 2; }
    sed 's/^/quick: /' build/test-batch/groups.why
    [ "$TB_GROUPS" = all ] && MODE=full
    if [ "$TB_GROUPS" = none ]; then   # still run the ~3 s census: src/ prototype changes are exactly what it checks
      pt=$(python3 -I scripts/passthrough_census.py --check 2>&1); prc=$?; rg=$(scripts/regen_check.sh 2>&1); rrc=$?
      sc=$(python3 -I scripts/standin_check.py 2>&1); src=$?
      hw=$(python3 -I scripts/hwcensus.py --check 2>&1); hrc=$?
      # self-checks the change asked for (tb_groups.py -> build/test-batch/selfchecks): hwfloat = scripts/hwfloat/selfcheck.py (~5 s;
      # exit 3 = a local prerequisite missing: a note, not a failure)
      hfc=0; if grep -qx hwfloat build/test-batch/selfchecks 2>/dev/null; then hf=$(python3 -I scripts/hwfloat/selfcheck.py 2>&1); hfc=$?
        case $hfc in 0) echo "ok: ${hf##*# }";; 3) echo "note: ${hf##*# }"; hfc=0;; *) echo "FAIL: hwfloat selfcheck:"; echo "$hf" | grep '^FAIL' | head -10 | sed 's/^/    /'; hfc=1;; esac; fi
      [ $hrc = 0 ] || { echo "FAIL: hw census: raw or computed EE hardware accesses in game C:"; echo "$hw" | grep -v '^#' | head -10 | sed 's/^/    /'; }
      # TB_QUICK_LIGHT=1 (the tb_groups scenario's own quick run, inside the test worktree): only the ~3 s checks; the port runs below take
      # minutes and are covered by the outer run's real-tree checks
      if [ -n "${TB_QUICK_LIGHT:-}" ]; then pd='# port checks skipped (TB_QUICK_LIGHT)'; pdc=3; else pd=$(scripts/portdet.sh 2>&1); pdc=$?; fi
      case $pdc in 0) echo "ok: ${pd##*# }"; pdc=0;; 3) echo "note: ${pd##*# }"; pdc=0;; *) echo "FAIL: ${pd##*# }"; pdc=1;; esac
      fxc=0; if [ -z "${TB_QUICK_LIGHT:-}" ]; then
      fx=$({ python3 -I scripts/mipsdiff/fixup.py --test && python3 -I scripts/mipsdiff/fixup.py check; } 2>&1) || { echo "FAIL: fixup.py (self-test or config/port_unreachable.tsv fix-up rows):"; echo "$fx" | grep -E 'FAIL|NOT A|CLAIMED|rror' | head -10 | sed 's/^/    /'; fxc=1; }
      pg=$(scripts/test-portguard.sh 2>&1); pgc=$?; case $pgc in 0|3) pgc=0;; *) echo "FAIL: port guard:"; echo "$pg" | grep FAIL | head -8 | sed 's/^/    /'; pgc=1;; esac
      else pgc=0; fi
      [ $src = 0 ] || { echo "FAIL: stand-in check: a stand-in reaches shared gameplay state:"; echo "$sc" | grep '^FAIL' | head -10 | sed 's/^/    /'; }
      [ $rrc = 0 ] || { echo "FAIL: regen check (generated files stale):"; echo "$rg" | sed 's/^/    /' | head -12; }
      [ $prc = 0 ] && [ $rrc = 0 ] && [ $src = 0 ] && [ $hrc = 0 ] && [ $fxc = 0 ] && [ $pdc = 0 ] && [ $pgc = 0 ] && [ $hfc = 0 ] && { echo "ok: passthrough census: ${pt##*# passthrough census: }"; echo "ok: ${rg##*# }"; echo "ok: ${sc##*# }"; echo "quick: no scenario needed for the files changed (test-batch.sh --full runs everything)"; exit 0; }
      [ $prc = 0 ] || { echo "FAIL: passthrough census: new findings, not in config/passthrough_known.tsv:"; echo "$pt" | grep -v '^#' | head -20 | sed 's/^/    /'; }
      echo "SOME FAILED (quick: none)"; exit 1
    fi
  fi
  export TB_GROUPS TB_MODE=$MODE; echo "test-batch: $MODE run, groups: $TB_GROUPS"
  # one run at a time: build/test-batch.lock holds the outer run's PID. A lock whose PID is gone (power cut, kill -9) or now belongs to
  # something that is not a test-batch.sh (a PID reused after a reboot) is stale: removed with a line, not a refusal.
  LK=build/test-batch.lock
  if [ -e $LK ]; then lp=$(head -c 32 $LK | tr -dc '0-9')
    if [ -n "$lp" ] && kill -0 "$lp" 2>/dev/null && tr '\0' ' ' < "/proc/$lp/cmdline" 2>/dev/null | grep -q 'test-batch\.sh'; then
      echo "another test-batch.sh is running (pid $lp), refusing"; exit 9; fi
    echo "stale $LK (pid ${lp:-none}: gone or not a test-batch.sh): removed"; rm -f $LK
  fi
  ( set -C; echo $$ > $LK ) 2>/dev/null || { echo "another test-batch.sh took $LK just now, refusing"; exit 9; }
  # permuter workers of this checkout (scripts/permute_all.sh: kofxi-permute, or a nightly's worker) slow every scenario (load ~19 with
  # JOBS=12: retrypark timed out). TB_PERMUTER=pause (default): SIGSTOP them and their children for the run, SIGCONT at exit, the pause logged
  # in build/permuter/pauses.tsv (scripts/permstats.py subtracts it; the paused item's hour cap keeps counting, so its run is cut short);
  # refuse: exit 9 with a message; run: leave them running (warning).
  PZ=build/test-batch/paused.pids
  tree() { local c; echo "$1"; for c in $(pgrep -P "$1"); do tree "$c"; done; }
  resume() {   # resume [log]: SIGCONT the paused processes (also those a killed earlier run left stopped)
    [ -s $PZ ] || { rm -f $PZ $PZ.start; return 0; }
    kill -CONT $(cat $PZ) 2>/dev/null
    if [ "${1:-}" = log ]; then printf '%s\t%s\n' "$(cat $PZ.start)" "$(date '+%F %T')" >> build/permuter/pauses.tsv; echo "test-batch: permuter workers resumed (SIGCONT)"
    else echo "test-batch: resumed processes a previous run left paused ($(wc -w < $PZ))"; fi
    rm -f $PZ $PZ.start
  }
  resume
  # a worker is a bash/sh running scripts/permute_all.sh (argv[1]) in this checkout; never this run's own ancestors (a shell whose command line
  # merely mentions the script, e.g. `pgrep -f scripts/permute_all.sh`, must not be stopped: 2026-12-07 that stopped this run's own parent)
  isworker() { local a; mapfile -d '' -t a < "/proc/$1/cmdline" 2>/dev/null || return 1
    case "${a[0]##*/}" in bash|sh) ;; *) return 1 ;; esac; [[ "${a[1]:-}" == *scripts/permute_all.sh ]]; }
  anc=" $$ "; q=$$; while q=$(ps -o ppid= -p "$q" 2>/dev/null | tr -d ' '); [ -n "$q" ] && [ "$q" -gt 1 ]; do anc="$anc$q "; done
  PW=$(for p in $(pgrep -f 'permute_all\.sh'); do [[ "$anc" == *" $p "* ]] && continue
    [ "$(readlink "/proc/$p/cwd" 2>/dev/null)" = "$ROOT" ] && isworker "$p" && echo "$p"; done)
  if [ -n "$PW" ]; then
    case "${TB_PERMUTER:-$([ $MODE = full ] && echo pause || echo run)}" in   # pausing is the full suite's default only
      refuse) echo "permuter workers are running in this checkout (pids $(echo $PW)): refusing (TB_PERMUTER=pause pauses them for the run; or make permute-stop)"; rm -f $LK; exit 9 ;;
      run) echo "note: permuter workers running (pids $(echo $PW)), left running ($MODE run; TB_PERMUTER=pause pauses them): a scenario may hit SCEN_TIMEOUT under the load" ;;
      *) PIDS=$(for p in $PW; do tree "$p"; done | tr '\n' ' '); date '+%F %T' > $PZ.start; echo "$PIDS" > $PZ; kill -STOP $PIDS 2>/dev/null
         echo "WARNING: permuter workers running (pids $(echo $PW)): paused for this run ($(echo $PIDS | wc -w) processes, SIGSTOP), resumed at exit (TB_PERMUTER=refuse|run)" ;;
    esac
  fi
  sp=; finish() {   # kill what is left of the run's session, resume the permuter, drop the lock
    local n=0 i; if [ -n "$sp" ]; then n=$(pgrep -s "$sp" | wc -l)
      if [ "$n" -gt 0 ]; then pkill -TERM -s "$sp"; for i in $(seq 20); do pgrep -s "$sp" >/dev/null || break; sleep 0.5; done; pkill -KILL -s "$sp"
        echo "test-batch: killed $n process(es) left by the run (session $sp)"; fi; fi
    resume log; rm -f $LK
  }
  trap 'finish; exit 130' INT; trap 'finish; exit 143' TERM
  TB_INNER=1 setsid -w timeout -k 30 "${TB_TIMEOUT:-10800}" "$ROOT/scripts/$(basename "$0")" "$@" & bg=$!
  for i in $(seq 50); do   # the session id: $bg itself once setsid has run in it, or its child if setsid had to fork
    s=$(ps -o sid= -p $bg 2>/dev/null | tr -d ' '); [ "$s" = "$bg" ] && { sp=$bg; break; }
    c=$(pgrep -P $bg | head -1); [ -n "$c" ] && [ "$(ps -o sid= -p "$c" 2>/dev/null | tr -d ' ')" = "$c" ] && { sp=$c; break; }; sleep 0.1; done
  [ -n "$sp" ] || echo "WARNING: test-batch could not find the run's session id: leftovers will not be killed at exit"
  wait $bg; r=$?
  if [ $r = 124 ] || [ $r = 137 ]; then echo "!!!!!! test-batch.sh TIMED OUT after ${TB_TIMEOUT:-10800} s (a scenario hung): SOME FAILED"; r=124; fi
  finish; exit $r
fi
SCEN_TIMEOUT=${SCEN_TIMEOUT:-600}
ROOT=$(cd "$(dirname "$0")/.." && pwd); cd "$ROOT" || exit 2
REUSE=1; KEEP=1
for a in "$@"; do case "$a" in --reuse) REUSE=1;; --keep) KEEP=1;; --fresh) REUSE=0;; --clean) KEEP=0;; --full|--quick|--only=*|--base=*) ;; *) echo "usage: scripts/test-batch.sh [--quick | --full | --only=GROUP,...] [--base=REF] [--fresh] [--clean]"; exit 2;; esac; done
TB_GROUPS=${TB_GROUPS:-all}
# a dirty tree: its status and the first changed lines of each modified file (the symbol_addrs leftovers of 2026-12-27/28 named no line)
dirty() { git status --short | head -6; git diff -U0 | grep -E '^[-+][^-+]' | head -8 | sed 's/^/      /'; }
tb_group() { [ "$TB_GROUPS" = all ] || [[ ",$TB_GROUPS," == *",$1,"* ]]; }   # scenario groups of this run (outer run: quick/full/--only)
# (the lock, build/test-batch.lock, is held by the outer run above)
mkdir -p build
if [ -n "${TB_LOCKTEST:-}" ]; then   # test hook (scenario "guards"): the outer run's lock and pause only; leave a process in a group of its own, as T does, and show the paused states
  timeout 300 bash -c 'sleep 300; :' tb-orphan & echo "orphan $!"
  for p in $(cat build/test-batch/paused.pids 2>/dev/null); do echo "state $p $(awk '{print $3}' "/proc/$p/stat" 2>/dev/null)"; done
  exit 0
fi
export MERGE_TIER=0   # the merge tier (pre-flight) is tested in scenario "merge" only (a real filemerge is a split + verify)
export COLOR_TIER_MIN=0   # the colouring tier (pre-flight, minutes of real compiles) is tested in group "parked" only, with a stub and on one row
export REOPEN=0   # rule-1 revivals in pre-flight (a commit) are tested in group "parked" only (re-eligibility), with REOPEN=1
bp=$(cut -d' ' -f1 build/batch.lock 2>/dev/null)
if [ -n "$bp" ] && kill -0 "$bp" 2>/dev/null && tr '\0' ' ' < "/proc/$bp/cmdline" 2>/dev/null | grep -q 'scripts/batch\.sh'; then echo "a real batch is running, refusing"; exit 9; fi
BASE=$ROOT/build/test-batch; WT=$BASE/wt; mkdir -p "$BASE"
# .gitignore patterns like `tools/bin/` do not match a symlink: ignore the symlinked entries for every git command of this test (env config; no repo file is touched)
# (the user's own global excludes file is replaced by this setting, so its patterns are copied in, e.g. **/.claude/settings.local.json)
GX=$(git config --get core.excludesFile 2>/dev/null || echo "${XDG_CONFIG_HOME:-$HOME/.config}/git/ignore"); GX=${GX/#\~/$HOME}
{ printf '.venv\nanalysis\norig\ntools/bin\ntools/dl\ntools/mwccgap\ntools/wibo\n'; [ -f "$GX" ] && cat "$GX"; } > "$BASE/excludes"; export GIT_CONFIG_COUNT=1 GIT_CONFIG_KEY_0=core.excludesFile GIT_CONFIG_VALUE_0="$BASE/excludes"

# provision SRC DST: set up checkout DST with scripts/wt_setup.sh (tools and inputs symlinked from SRC, the shared read-only data
# (build/fnstat, build/mipsdiff images and argument dumps) symlinked from SRC, everything else built from scratch: make split + verify).
# Before 2026-12-25 it copied SRC's build/ (12-35 GB per checkout on this filesystem).
provision() { "$ROOT/scripts/wt_setup.sh" "$2" --src "$1" | sed 's/^/  /'; return "${PIPESTATUS[0]}"; }
# run from a linked worktree (git worktree add): it has none of those inputs, so take them from the main checkout first
MAIN=$(cd "$(git rev-parse --path-format=absolute --git-common-dir)/.." && pwd)
if [ "$MAIN" != "$ROOT" ] && { [ ! -e "$ROOT/orig" ] || [ ! -e "$ROOT/build/labels.json" ] || [ ! -e "$ROOT/asm" ]; }; then
  echo "linked worktree: setting up from $MAIN (scripts/wt_setup.sh) ..."; provision "$MAIN" "$ROOT" || { echo "wt_setup.sh failed for $ROOT"; exit 2; }
fi
[ -z "$(git status --porcelain)" ] || { echo "main working tree not clean: the worktree is built from HEAD, commit first"; git status --short | head -5; exit 3; }
MARK=$BASE/mark; : > "$MARK"; export PYTHONDONTWRITEBYTECODE=1
fail=0; ok() { echo "  PASS: $*"; }; bad() { echo "  FAIL: $*"; fail=1; }
exec 3>&1; rm -f "$BASE/timeouts"
T() {   # T CMD... : run CMD under SCEN_TIMEOUT; on expiry say so loudly (fd 3 reaches the terminal from inside $(...)) and record it for the summary
  timeout -k 15 "$SCEN_TIMEOUT" "$@"; local r=$?
  if [ $r = 124 ] || [ $r = 137 ]; then echo "  !!!!!! TIMEOUT: $1 ran over ${SCEN_TIMEOUT} s and was killed" >&3; echo "$*" >> "$BASE/timeouts"; fi
  return $r
}

# ---- worktree ----
if [ $REUSE = 1 ] && [ -d "$WT/.git" -o -f "$WT/.git" ]; then
  echo "reusing $WT"; git -C "$WT" reset -q --hard
  # (an interrupted run may also have left untracked files: cleaned like between scenarios, BEFORE the checkout: an untracked file that
  # the new HEAD tracks makes the checkout fail, and until 2026-12-30 that failure was silent and the run tested the old commit)
  git -C "$WT" clean -fdq -e build -e logs -e tmp
  git -C "$WT" checkout -q --detach "$(git rev-parse HEAD)" || { echo "checkout of $(git rev-parse --short HEAD) failed in the reused $WT (try --fresh)"; exit 2; }
  [ "$(git -C "$WT" rev-parse HEAD)" = "$(git rev-parse HEAD)" ] || { echo "the reused $WT is not at $(git rev-parse --short HEAD) (try --fresh)"; exit 2; }
  # its ignored asm/ and build/ come from an older HEAD (renames since then change symbol names): split again, and drop objects a killed
  # compile left empty, before the pre-build
  (cd "$WT" && find build -name '*.o' -size 0 -delete 2>/dev/null; make -s split > /dev/null 2>&1) || { echo "make split failed in the reused $WT (try --fresh)"; exit 2; }
else
  [ -e "$WT" ] && { git worktree remove --force "$WT" 2>/dev/null || rm -rf "$WT"; }; git worktree prune
  git worktree add -q --detach "$WT" HEAD || exit 2
  echo "setting up the test worktree (first run, scripts/wt_setup.sh: built from scratch) ..."; provision "$MAIN" "$WT" || { echo "wt_setup.sh failed for $WT"; exit 2; }
fi
cd "$WT" || exit 2; WTHEAD=$(git rev-parse HEAD)
echo "pre-building (make verify) ..."; make -s verify 2>&1 | tail -1 | sed 's/^/  /'
[ -z "$(git status --porcelain)" ] || { echo "worktree not clean after the build:"; git status --short; exit 3; }
# the fixture queue (scripts/tb_fixture.py): fixed states for a fixed set of rows (4 todo, 4 structural parked at 50/70/85/92%, 3
# register-only parked at 96/98/99.2/99.6%, 1 deferred row with a matched sibling; every other open row skip; no parked attempts, no
# listed rows), chosen by property, so matching progress in the live queue cannot fail a scenario (a test commit; WTHEAD is it)
python3 -I scripts/tb_fixture.py; frc=$?
[ $frc = 0 ] || { echo "test-batch: the fixture queue cannot be built (exit $frc, see above): a setup error, no scenario ran"; exit 3; }
git add docs/QUEUE.md docs/PARKED.tsv config/queue_pct.tsv config/parked_attempts.tsv config/parked_order.txt
git commit -qm "test: fixture queue (scripts/tb_fixture.py)"; WTHEAD=$(git rev-parse HEAD)
# a targeted phase (`only` line in config/parked_order.txt, scripts/parked_rescore.py --order) limits the pick to its listed rows: the parked
# scenarios below choose their own rows, so drop the line here (test commit); the `order` scenario tests `only` itself
if [ -f config/parked_order.txt ] && grep -qx only config/parked_order.txt; then
  sed -i '/^only$/d' config/parked_order.txt; git add config/parked_order.txt; git commit -qm "test: parked_order.txt without the only line"
  WTHEAD=$(git rev-parse HEAD); echo "parked_order.txt had an only line: dropped (test commit)"
fi
# the parked scenarios need a parked row left in the current phase: once a phase is complete in the real queue, start the next one (test commit)
if [ "$(python3 -I scripts/fn.py peek --tier parked)" = none ]; then
  python3 -I scripts/fn.py parked-phase new >/dev/null; git add config/parked_phase.txt; git commit -qm "test: new parked phase (the current one is complete)"
  WTHEAD=$(git rev-parse HEAD); echo "parked phase complete: started phase $(python3 -I scripts/fn.py parked-phase) (test commit)"
fi
PPHASE=$(python3 -I scripts/fn.py parked-phase)
[[ "$PPHASE" =~ ^[0-9]+$ ]] && ok "parked phase is $PPHASE" || bad "parked phase is '$PPHASE' (config/parked_phase.txt empty or broken)"

# ---- real-tree checks, started now in the background (2026-12-29: run one after another at the end they took ~15 min of a run at the
# 2 h cap): port determinism, then (full runs) the native fight check, one after the other in the real tree (both build the port there);
# the port-row guard from the test worktree at WTHEAD (test-portguard.sh adds its own worktree from that HEAD at once: waited for here,
# so no scenario commit can move HEAD first). Results collected after the scenarios; a check with no result fails the run. ----
RTC=$BASE/rtc; rm -rf "$RTC"; mkdir -p "$RTC"; git -C "$WT" worktree remove --force "$WT/build/scratch/pguard" 2>/dev/null   # a killed run's leftover: the wait below must see the new one
# at nice 10: the scenarios' own builds and SCEN_TIMEOUT come first (2026-12-29: restart scenarios timed out on a loaded machine)
( cd "$ROOT" || exit 1; nice -n 10 scripts/portdet.sh > "$RTC/pd.out" 2>&1; echo $? > "$RTC/pd.rc"
  if [ "$TB_GROUPS" = all ]; then nice -n 10 scripts/native_fight.sh > "$RTC/nf.out" 2>&1; echo $? > "$RTC/nf.rc"; fi ) & RTC_PID1=$!
( nice -n 10 scripts/test-portguard.sh > "$RTC/pg.out" 2>&1; echo $? > "$RTC/pg.rc" ) & RTC_PID2=$!
for i in $(seq 240); do [ -e "$WT/build/scratch/pguard/.git" ] || [ -s "$RTC/pg.rc" ] && break; sleep 0.5; done
[ -e "$WT/build/scratch/pguard/.git" ] || [ -s "$RTC/pg.rc" ] || bad "port guard: its worktree did not appear within 2 min"

# ---- stub claude ----
mkdir -p "$BASE/bin"; cat > "$BASE/bin/claude" <<'EOF'
#!/usr/bin/env bash
# stub: pops the next action from $STUB_ACTIONS and performs it in the cwd (the worktree), prints a log line, exits 0
# `claude auth status [--json|--text]` (scripts/authcheck.py) pops nothing: STUB_AUTH ok (default, far expiry) | soon (ends in 1 day) | out (signed out)
if [ "${1:-}" = auth ]; then
  # soon: 2 UTC days ahead; authcheck reads the date back as local (AEDT) midnight, 0.55..1.54 days ahead at any hour (+1 day went negative in the morning)
  case "${STUB_AUTH:-ok}" in ok) d=$(date -u -d '+1 year' +%F);; soon) d=$(date -u -d '+2 days' +%F);; out) echo '{"loggedIn": false}'; exit 1;; esac
  case "$*" in *--text*) echo "Login method: test"; echo "Sign-in ends: between $d and $d (${d}T00:00:00.000Z)";; *) echo "{\"loggedIn\": true, \"authMethod\": \"test\", \"loginExpiresAt\": \"${d}T00:00:00.000Z\"}";; esac
  exit 0
fi
# reset times relative to now, never fixed dates (a fixed date eventually falls inside the runtime cap and overnight.sh really sleeps):
#   LONG (weekly limit, now + 7 days) is always past the cap; SOON (5-hour limit, now + 2 min) is within it
LONG=$(LC_ALL=C TZ=Australia/Melbourne date -d '+7 days' '+%b %-d, %-I%P'); SOON=$(LC_ALL=C TZ=Australia/Melbourne date -d '+2 min' '+%-I:%M%P')
echo "Warning: this sign-in ends between $(date -d '+2 days' +%F) and $(date -d '+5 days' +%F) (in 4 days at the earliest). Renewing it does not move those dates. Run claude auth login before then, or use claude setup-token for unattended jobs."
act=$(head -n1 "$STUB_ACTIONS"); sed -i 1d "$STUB_ACTIONS"; echo "stub claude: ${act:-none} ($*)" | cut -c1-160
printf '%s\n' "${KOFXI_ITEM:-}" > "$STUB_ACTIONS.item"   # the turn guard needs batch.sh to pass the item (group guards)
[ -n "${STUB_ARGS:-}" ] && printf '%s\n' "$*" >> "$STUB_ARGS"
case "$act" in
  zero)     : > zero-length.txt;;
  tmpnote)  echo note > docs/LOG.md.tmpnote;;
  srcstray) echo x > src/stray_notes.txt;;
  limit)    echo "You've hit your weekly limit · resets $LONG (Australia/Melbourne)"; exit 1;;
  startrmlimit) a=$(printf '%s' "$*" | grep -o '/match-function 0x[0-9a-f]*' | cut -d' ' -f2); u=$(printf 'fun_%08x' $((a))); python3 -I scripts/fn.py start "$a" >/dev/null 2>&1
            git rm -q --cached "nonmatching/$u.c" >/dev/null 2>&1; echo "You've hit your 5-hour limit · resets $SOON (Australia/Melbourne)"; exit 1;;
  doneint)  a=$(printf '%s' "$*" | grep -o '/match-function 0x[0-9a-f]*' | cut -d' ' -f2); u=$(python3 -I scripts/fn.py unitof "$a")
            python3 -I scripts/fn.py start "$a" >/dev/null 2>&1; python3 -I scripts/fn.py done "$u" > "$STUB_ACTIONS.done" 2>&1
            echo "- test tip written by an agent mid-batch" >> docs/MATCHING-TIPS.md
            echo "You've hit your 5-hour limit · resets $SOON (Australia/Melbourne)"; exit 1;;
  startlimit) a=$(printf '%s' "$*" | grep -o '/match-function 0x[0-9a-f]*' | cut -d' ' -f2); python3 -I scripts/fn.py start "$a" >/dev/null 2>&1
            echo "You've hit your weekly limit · resets $LONG (Australia/Melbourne)"; exit 1;;
  editlimit) a=$(printf '%s' "$*" | grep -o '/match-function 0x[0-9a-f]*' | cut -d' ' -f2); u=$(python3 -I scripts/fn.py unitof "$a")   # started and edited, then cut off
            python3 -I scripts/fn.py start "$a" >/dev/null 2>&1; printf '\n/* test: partial edit before the limit */\n' >> "src/$u.c"
            echo "You've hit your 5-hour limit · resets $SOON (Australia/Melbourne)"; exit 1;;
  startsleep) a=$(printf '%s' "$*" | grep -o '/match-function 0x[0-9a-f]*' | cut -d' ' -f2); u=$(python3 -I scripts/fn.py unitof "$a")   # started, edited, then waits to be killed
            python3 -I scripts/fn.py start "$a" >/dev/null 2>&1; printf '\n/* test: partial edit before the signal */\n' >> "src/$u.c"
            echo $$ > "$STUB_ACTIONS.pid"; exec sleep 120;;
  limitsoon) echo "You've hit your 5-hour limit · resets $SOON (Australia/Melbourne)"; exit 1;;
  doccommit) echo "- test tip committed by an agent" >> docs/MATCHING-TIPS.md; echo "- test LOG line of the match commit" >> docs/LOG.md
            echo "x" > docs/STRAYDOC.md; printf 'fun_00000000\t1\tset by an agent\n' >> config/gap_pad.tsv
            git add docs/MATCHING-TIPS.md docs/LOG.md docs/STRAYDOC.md config/gap_pad.tsv; git commit -qm "wip: test doc commit" >/dev/null 2>&1;;
  scratch)  echo note > build/scratch/note.txt;;
  ptfind)   IFS=$'\t' read -r pf pr pp pu _ < <(python3 -I scripts/tb_pick.py declorder)   # a function with int and float parameters, by property
            printf '#if 0\nextern %s %s(%s); /* test: a reordered declaration (census decl-order; textual, so #if 0 keeps the image) */\n#endif\n' "$pr" "$pf" "$pp" >> "src/$pu.c"
            git add "src/$pu.c"; git commit -qm "wip: test pass-through finding" >/dev/null 2>&1;;
  naming)   ctx=$(printf '%s' "$*" | sed -n 's/.*Read \([^ ]*\) and follow.*/\1/p'); out=$(printf '%s' "$*" | sed -n 's/.*proposals to \([^ ]*\) and nothing.*/\1/p')
            a=$(grep -m1 -o '^## [A-Za-z0-9_]* (0x[0-9a-f]*' "$ctx" | grep -o '0x[0-9a-f]*'); b=$(grep -o '^## [A-Za-z0-9_]* (0x[0-9a-f]*' "$ctx" | sed -n 2p | grep -o '0x[0-9a-f]*')
            c=$(grep -o '^## [A-Za-z0-9_]* (0x[0-9a-f]*' "$ctx" | sed -n 3p | grep -o '0x[0-9a-f]*'); d=$(grep -o '^## [A-Za-z0-9_]* (0x[0-9a-f]*' "$ctx" | sed -n 4p | grep -o '0x[0-9a-f]*')
            # valid (string: evidence); no evidence column; bad style; Alt; a caller: that is not a caller; a skip line
            printf '%s\ttest_namedByAgent\tlikely\tstring:stub evidence\tstub description\n%s\ttest_noEvidence\tlikely\tno evidence column\n0x1\tbad name\tlikely\tstring:x\tx\n%s\ttest_namedAlt\tlikely\tstring:y\tsecond caller\n%s\ttest_wrongCaller\tlikely\tcaller:tb_noSuchFunction calls it\twrong caller\n%s\tskip\t\t\tno string, caller or trace evidence\n' "$a" "$b" "$c" "$d" "$a" > "$out";;
  namingrules) ctx=$(printf '%s' "$*" | sed -n 's/.*Read \([^ ]*\) and follow.*/\1/p'); out=$(printf '%s' "$*" | sed -n 's/.*proposals to \([^ ]*\) and nothing.*/\1/p')
            # valid; a name that only restates an id; `Stub` on a function with a body (the first of the bundle over 32 bytes, not the first two)
            a=$(grep -o '^## [A-Za-z0-9_]* (0x[0-9a-f]*' "$ctx" | sed -n 1p | grep -o '0x[0-9a-f]*'); b=$(grep -o '^## [A-Za-z0-9_]* (0x[0-9a-f]*' "$ctx" | sed -n 2p | grep -o '0x[0-9a-f]*')
            c=$(grep -E '^## [A-Za-z0-9_]+ \(0x[0-9a-f]+, [0-9]+ bytes' "$ctx" | sed -n '3,$p' | awk '{gsub(/[(,]/, "", $3); if ($4 + 0 > 32) {print $3; exit}}')
            t=$(grep -E '^## [A-Za-z0-9_]+ \(0x[0-9a-f]+, [0-9]+ bytes' "$ctx" | tail -1 | awk '{gsub(/[(,]/, "", $3); print $3}')   # the fixture's trivial one
            printf '%s\ttest_ruleValid\tlikely\tstring:rule evidence\tvalid one\n%s\tscene_Id04Exit2\tlikely\tstring:id\trestates an id\n%s\ttest_bodyStub\tlikely\tstring:stub\thas a body\n%s\ttest_trivialStub\tlikely\tstring:stub\tan empty or constant body\n' "$a" "$b" "$c" "$t" > "$out";;
  members)  ctx=$(printf '%s' "$*" | sed -n 's/.*Read \([^ ]*\) and follow.*/\1/p'); out=$(printf '%s' "$*" | sed -n 's/.*proposals to \([^ ]*\) and nothing.*/\1/p')
            m1=$(grep -o '^## [a-z][A-Za-z0-9]* (0x' "$ctx" | sed -n 1p | awk '{print $2}'); m2=$(grep -o '^## [a-z][A-Za-z0-9]* (0x' "$ctx" | sed -n 2p | awk '{print $2}')
            printf '%s\ttestMemberStub\tguess\tstub description\nzz\tBad_Name\tguess\tx\n%s\tstate\tguess\tclash with an existing member\n' "$m1" "$m2" > "$out";;
  namingedit) ctx=$(printf '%s' "$*" | sed -n 's/.*Read \([^ ]*\) and follow.*/\1/p'); u=$(grep -m1 -o 'src/[A-Za-z0-9_]*\.c' "$ctx")   # one unit: a header edit rebuilds everything
            printf '\n/* edited by the naming agent */\n' >> "${u:-src/symbols.h}";;
  structok|structbreak|structoutside) ctx=$(printf '%s' "$*" | sed -n 's/.*Read \([^ ]*\) and follow.*/\1/p')
            case $act in structok) python3 -I scripts/tb_tierstub.py struct-convert "$ctx";; structbreak) python3 -I scripts/tb_tierstub.py struct-break "$ctx";;
              structoutside) python3 -I scripts/tb_tierstub.py struct-convert "$ctx"; printf '\n/* test: edited by the struct agent */\n' >> include/padslot.h;; esac;;
  permok|permoutside|permcodesame) ctx=$(printf '%s' "$*" | sed -n 's/.*Read \([^ ]*\) and follow.*/\1/p')
            python3 -I scripts/tb_tierstub.py "$(case $act in permok) echo permclean-ok;; permoutside) echo permclean-outside;; *) echo permclean-codesame;; esac)" "$ctx";;
  authfail) echo "Invalid API key · Please run /login"; exit 1;;
  fail96)   a=$(printf '%s' "$*" | grep -o '/match-function 0x[0-9a-f]*' | cut -d' ' -f2); u=$(printf 'fun_%08x' $((a)))   # a scored failure, committed like an agent's wip
            python3 -I scripts/fn.py start "$a" >/dev/null 2>&1; python3 -I scripts/fn.py fail "$u" "best 96.0%: test" >/dev/null 2>&1
            git add nonmatching docs/QUEUE.md config calib src >/dev/null 2>&1; git commit -qm "wip: $u test" >/dev/null 2>&1;;
esac
exit 0
EOF
chmod +x "$BASE/bin/claude"

# run NAME N "actions..." EXPECTED_EXIT : one batch in the worktree
run() {   # run NAME N "actions" EXPECTED_EXIT [SETUP_FUNCTION]
  local name=$1 n=$2 acts=$3 want=$4 setup=${5:-} out rc stamp
  git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray build/park_pending.tsv build/parked_inflight.txt build/inflight.txt; [ -z "$setup" ] || $setup; : > "$BASE/actions"; for a in $acts; do echo "$a" >> "$BASE/actions"; done
  echo "scenario $name (N=$n, actions: $acts)"
  out=$(STUB_ACTIONS="$BASE/actions" STUB_AUTH=${RUN_AUTH:-ok} PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=${RUN_OPUS_MAX:-0} PERM_PARKED_H=${RUN_PARKED_H:-0} ITEM_TIMEOUT=120 KOFXI_NIGHTLY= T scripts/batch.sh "$n" 2>&1); rc=$?
  echo "$out" | sed 's/^/    | /' | grep -E 'stray|stopped|batch 2|status:|infrastructure|working tree|dirty|pre-flight|requeued|SIGN-IN|WARNING' | cut -c1-200 | head -12
  [ "$rc" = "$want" ] && ok "exit $rc" || bad "exit $rc, expected $want"
  stamp=$(ls -t build/stray 2>/dev/null | head -1)
  LAST_OUT=$out; LAST_STAMP=$stamp
}
row_snap() {   # row_snap ADDR : the row's queue line, its recorded % line and its saved attempt (sha1, `none`, plus git's status of the file)
  local u; u=$(python3 -I scripts/fn.py unitof "$1")
  grep "| $1 |" docs/QUEUE.md; awk -F'\t' -v a="$1" '$1 == a' config/queue_pct.tsv
  if [ -f "nonmatching/$u.c" ]; then sha1sum < "nonmatching/$u.c" | cut -c1-40; else echo none; fi; git status --porcelain -- "nonmatching/$u.c"
}
expect_same_row() {   # expect_same_row ADDR SNAPSHOT WHEN
  local now; [ -n "$1" ] && [ -n "$2" ] || { bad "no row or snapshot to compare ($3): setup failed"; return; }; now=$(row_snap "$1")
  [ "$now" = "$2" ] && ok "$1 exactly as before the item $3 (status, note, %, saved attempt)" || { bad "$1 changed $3:"; diff <(echo "$2") <(echo "$now") | sed 's/^/      /' | cut -c1-180 | head -8; }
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

# stub permuter worker (overnight, permute groups): logs its start (deadline set?, args) and its stop
cat > "$BASE/bin/fakeworker" <<'EOF'
#!/usr/bin/env bash
echo "started PERMUTE_ONLY_END=${PERMUTE_ONLY_END:+set} args=$*" >> "$(dirname "$0")/../fw.log"
trap 'echo stopped >> "$(dirname "$0")/../fw.log"; exit 0' TERM
sleep 600 & wait $!
EOF
chmod +x "$BASE/bin/fakeworker"

if tb_group stray; then
run zero 1 "zero" 0;            expect_moved zero-length.txt; [ -z "$(git status --porcelain)" ] && ok "tree clean" || { bad "tree dirty"; dirty; }
run tmpnote 1 "tmpnote" 0;      expect_moved LOG.md.tmpnote;  [ -z "$(git status --porcelain)" ] && ok "tree clean" || { bad "tree dirty"; dirty; }
run scratch 1 "scratch" 0;      expect_count 0;               [ -f build/scratch/note.txt ] && ok "build/scratch note left alone" || bad "scratch note missing"
run srcstray 1 "srcstray" 4;    [ -f src/stray_notes.txt ] && ok "src/stray_notes.txt left in place (not moved)" || bad "src stray was moved or removed"
echo "$LAST_OUT" | grep -q 'dirty tree after' && ok "reported: dirty tree" || bad "no 'dirty tree after' line"
run three 3 "zero tmpnote zero" 4;  expect_count 3
echo "$LAST_OUT" | grep -q 'stray files after 3 items in a row' && ok "reported: STRAY_MAX" || bad "no STRAY_MAX line"
echo "$LAST_OUT" | grep -q '^\[3/3\]' && ok "stopped on item 3" || bad "did not reach item 3"

fi  # stray
if tb_group restart; then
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
[ -z "$(git status --porcelain)" ] && ok "tree clean after the batch" || { bad "tree dirty after the batch"; dirty; }
# the same with a leftover pre-flight did not produce: nothing is committed, the batch refuses (exit 3)
run restartsrc 1 "none" 3 setup_restartsrc
echo "$LAST_OUT" | grep -q 'working tree not clean, refusing to start' && ok "refused: working tree not clean" || bad "no refusal line"
git log --format=%s "$WTHEAD"..HEAD | grep -q 'pre-flight before batch' && bad "bookkeeping was committed despite src/oops.c" || ok "nothing committed"
[ -f src/oops.c ] && ok "src/oops.c left in place" || bad "src/oops.c removed"

fi  # restart
# per-item budget: ITEM_TIMEOUT (120 s in these tests) and 120 turns per started KB of the row, at most 3 times
check_scale() {   # check_scale ADDR OUTPUT
  local sz kb; sz=$(python3 -I scripts/fn.py size "$1"); kb=$(( (sz + 1023) / 1024 )); [ $kb -lt 1 ] && kb=1; [ $kb -gt 3 ] && kb=3
  echo "$2" | grep -q "$1 -> .*($sz bytes: timeout $((120 * kb))s, $((120 * kb)) turns)" && ok "$1 ($sz bytes): timeout $((120 * kb)) s, $((120 * kb)) turns" || bad "$1 ($sz bytes): no 'timeout $((120 * kb))s, $((120 * kb)) turns' line"
}
if tb_group restart; then
# skip is human-only: fn.py skip refuses without --human (exit 2, row unchanged); batch.sh parks (never skips) a row whose Opus retry ended without a result
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp
SROW=$(python3 -I scripts/fn.py peek)
# the port-row guard would reject the stub's attempt of a row with a port_verified/port_pending row before the retry path
# runs (0x150BA0, 2026-12-26): the scenario's setup (after run's reset) commits the row without its port rows
setup_retrypark() {
  local su f; su=$(printf 'fun_%08x' "$SROW")
  for f in config/port_verified.tsv config/port_pending.tsv; do [ -f "$f" ] && { grep -v -P "^$su\t" "$f" > "$f.tb"; mv "$f.tb" "$f"; }; done
  [ -n "$(git status --porcelain config/)" ] && git commit -qam "test: no port row for $SROW"; return 0
}
nskip0=$(grep -c '| skip |' docs/QUEUE.md)
python3 -I scripts/fn.py skip "$SROW" "test" >/dev/null 2>&1; rc=$?
[ "$rc" = 2 ] && [ "$(python3 -I scripts/fn.py status "$SROW")" = todo ] && ok "fn.py skip without --human refused (exit 2, row still todo)" || bad "fn.py skip without --human: exit $rc, status $(python3 -I scripts/fn.py status "$SROW")"
python3 -I scripts/fn.py skip "$SROW" "test" --human >/dev/null 2>&1 && [ "$(python3 -I scripts/fn.py status "$SROW")" = skip ] && ok "fn.py skip --human marks the row skip" || bad "fn.py skip --human did not mark $SROW skip"
RUN_OPUS_MAX=1 run retrypark 1 "fail96 none" 0 setup_retrypark
check_scale "$SROW" "$LAST_OUT"
echo "$LAST_OUT" | grep -q "escalating $SROW" && ok "96% failure escalated to the Opus retry" || bad "no 'escalating $SROW' line"
[ "$(python3 -I scripts/fn.py status "$SROW")" = parked ] && ok "retry without a result: row parked" || bad "row $SROW status $(python3 -I scripts/fn.py status "$SROW"), expected parked"
grep "| $SROW |" docs/QUEUE.md | grep -q 'ended without a result' && ok "park note says why" || bad "park note: $(grep "| $SROW |" docs/QUEUE.md | cut -d'|' -f10 | cut -c1-120)"
[ "$(grep -c '| skip |' docs/QUEUE.md)" = "$nskip0" ] && ok "no row skipped by the batch" || bad "skip rows: $(grep -c '| skip |' docs/QUEUE.md), was $nskip0"
git log --format=%s "$WTHEAD"..HEAD | grep -q "^queue: park $SROW after interrupted retry" && ok "park committed" || bad "no 'queue: park $SROW after interrupted retry' commit"
[ -z "$(git status --porcelain)" ] && ok "tree clean" || { bad "tree dirty"; dirty; }

# a todo row cut off by a usage limit after the agent had started and edited it: the row is back exactly (status todo, same note, no % line, no
# nonmatching/ file) right after the cut, the partial source kept in build/interrupted/, and the next pre-flight does not requeue it as `retry:`
snap_todo() { TROW=$(python3 -I scripts/fn.py peek); TSNAP=$(row_snap "$TROW"); }
run todocut 1 "editlimit" 7 snap_todo
echo "$LAST_OUT" | grep -q "restored todo row $(printf '0x%X' "$TROW") exactly" && ok "todo row restored right after the cut" || bad "no 'restored todo row ... exactly' line"
expect_same_row "$TROW" "$TSNAP" "right after the cut"
TU=$(python3 -I scripts/fn.py unitof "$TROW")
if git cat-file -e "HEAD:nonmatching/$TU.c" 2>/dev/null; then ok "row had a saved attempt: kept as it was (checked above)"   # fn.py fail keeps the better saved attempt
else ls build/interrupted/ 2>/dev/null | grep -q "^$TU-" && ok "partial source kept in build/interrupted/" || bad "no build/interrupted/$TU-*.c"; fi
out=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 KOFXI_NIGHTLY= T scripts/batch.sh 0 2>&1); rc=$?
[ "$rc" = 0 ] && ok "next pre-flight: exit 0" || bad "next pre-flight: exit $rc"
echo "$out" | grep -q "pre-flight: requeued" && bad "next pre-flight requeued the row (retry tier)" || ok "next pre-flight requeued nothing"
expect_same_row "$TROW" "$TSNAP" "after the next pre-flight"
[ -z "$(git status --porcelain)" ] && ok "tree clean" || { bad "tree dirty:"; dirty; }

# the same cut by SIGTERM (systemctl stop / make nightly-stop): batch.sh exits 143 at once; the next pre-flight recovers and restores the row exactly
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray build/park_pending.tsv build/parked_inflight.txt build/inflight.txt "$BASE/actions.pid"
snap_todo; echo startsleep > "$BASE/actions"; echo "scenario todosig (row $TROW, SIGTERM mid-item)"
( STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 ITEM_TIMEOUT=120 KOFXI_NIGHTLY= exec scripts/batch.sh 1 > "$BASE/sig.out" 2>&1 ) & SBP=$!
for k in $(seq 120); do [ -s "$BASE/actions.pid" ] && break; sleep 0.5; done
if [ -s "$BASE/actions.pid" ]; then
  kill -TERM "$SBP"; kill -TERM "$(cat "$BASE/actions.pid")" 2>/dev/null; wait "$SBP"; rc=$?   # systemd signals the whole unit: the batch and the agent
  [ "$rc" = 143 ] && ok "batch.sh exit 143 on SIGTERM" || bad "batch.sh exit $rc on SIGTERM, expected 143"
  grep -q "stopped by signal TERM during $TROW" logs/batch-*.txt 2>/dev/null && ok "signal line names the item" || bad "no 'stopped by signal TERM during $TROW' line"
  [ -f build/inflight.txt ] && ok "row saved for the next pre-flight" || bad "no build/inflight.txt after the signal"
  out=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 KOFXI_NIGHTLY= T scripts/batch.sh 0 2>&1); rc=$?
  [ "$rc" = 0 ] && ok "next pre-flight: exit 0" || { bad "next pre-flight: exit $rc"; echo "$out" | tail -4 | sed 's/^/      /'; }
  echo "$out" | grep -q "pre-flight: restored todo row $(printf '0x%X' "$TROW") exactly" && ok "pre-flight restored the row" || bad "no 'pre-flight: restored todo row' line"
  echo "$out" | grep -q "pre-flight: requeued" && bad "pre-flight requeued the row (retry tier)" || ok "pre-flight requeued nothing"
  expect_same_row "$TROW" "$TSNAP" "after the signal and the next pre-flight"
  [ -z "$(git status --porcelain)" ] && ok "tree clean" || { bad "tree dirty:"; dirty; }
else bad "todosig: the stub never started"; kill -TERM "$SBP" 2>/dev/null; wait "$SBP"; fi
rm -f "$BASE/actions.pid"

fi  # restart
if tb_group alias; then
# struct alias guard (scripts/structguard.py): an uncommitted alias row (interrupted attempt) is dropped and the batch runs; a committed one stops pre-flight
# the address: inside a struct/array global, picked by property (scripts/tb_pick.py alias)
ALP=$(python3 -I scripts/tb_pick.py alias); ALA=$(echo "$ALP" | cut -f1); ALF=$(echo "$ALP" | cut -f3); [ -n "$ALA" ] || bad "alias fixture: $(python3 -I scripts/tb_pick.py alias 2>&1 >/dev/null)"
setup_aliasleft() { printf '%s\tg_test_alias\t-\n' "$ALA" >> calib/symbols.tsv; echo 'extern unsigned char g_test_alias;' >> src/symbols.h; }
setup_aliascommit() { printf '%s\tg_test_alias\t-\n' "$ALA" >> calib/symbols.tsv && git commit -qam "test: alias inside a struct global"; }
run aliasleft 1 "none" 0 setup_aliasleft
echo "$LAST_OUT" | grep -q 'DROPPED uncommitted alias g_test_alias' && ok "uncommitted alias dropped (logged)" || bad "no 'DROPPED uncommitted alias' line"
grep -q g_test_alias calib/symbols.tsv src/symbols.h && bad "alias still in calib/symbols.tsv or src/symbols.h" || ok "alias row and extern removed"
[ -z "$(git status --porcelain)" ] && ok "tree clean after the batch" || { bad "tree dirty after the batch"; dirty; }
run aliascommit 1 "none" 3 setup_aliascommit
echo "$LAST_OUT" | grep -q 'SYMBOL INSIDE A STRUCT committed' && ok "committed alias: loud refusal" || bad "no 'SYMBOL INSIDE A STRUCT committed' line"
echo "$LAST_OUT" | grep -qF "use \`$ALF\`" && ok "refusal names the member form ($ALF)" || bad "refusal does not name $ALF"
[ "$(git log -1 --format=%s)" = "test: alias inside a struct global" ] && ok "nothing committed by pre-flight" || bad "pre-flight committed: $(git log -1 --format=%s)"
u=$(head -1 config/cfiles.tsv | cut -f1); out=$(python3 -I scripts/fn.py check "$u" 2>&1); rc=$?
[ "$rc" != 0 ] && echo "$out" | grep -q 'fn.py check refused' && ok "fn.py check refuses while the alias exists" || bad "fn.py check did not refuse (exit $rc)"

fi  # alias
if tb_group permok; then
# permuter routing rule (perm_ok in batch.sh): >= PERM_MIN % and register-only, or <= PERM_NONREG_MAX non-register words at the same length
echo "scenario permok (routing rule)"
( PERM_MIN=95; PERM_NONREG_MAX=4; eval "$(sed -n '/^perm_ok()/,/; }$/p' scripts/batch.sh)"
  r=""; for c in "96|register 3/80|y" "96|structural 4 non-register, 2 register of 80 words|y" "96|structural 5 non-register, 0 register of 80 words|n" \
                 "94|register 1/80|n" "99|structural length 80/81 words|n" "99|exact|n" "|register 1/9|n" "100|error|n"; do
    IFS='|' read -r p k w <<< "$c"; perm_ok "$p" "$k" && g=y || g=n; [ "$g" = "$w" ] || r="$r [$p% $k: got $g]"; done
  [ -z "$r" ] ) && ok "perm_ok: 8 cases" || bad "perm_ok gave wrong answers (run the cases by hand)"

fi  # permok
# parked tier (batch.sh --tier parked): the closest parked row gets one Opus attempt with its group notes in the prompt; the attempt is recorded
# for the phase; a cut-off attempt leaves the row exactly as it was (restored at once, not requeued to todo); a low % alone does not defer, no gain on a
# second attempt does (PSETUP: optional function run after the reset, before the batch)
q_status() { python3 -I scripts/fn.py status "$1"; }
run_parked() {   # run_parked NAME N "actions" EXPECTED_EXIT [env...] : batch.sh --tier parked in the worktree (state reset first)
  local name=$1 n=$2 acts=$3 want=$4; shift 4
  git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray build/park_pending.tsv build/parked_inflight.txt build/inflight.txt "$BASE/args"
  : > "$BASE/actions"; for a in $acts; do echo "$a" >> "$BASE/actions"; done
  PROW=$(python3 -I scripts/fn.py peek --tier parked); [ -n "${PSETUP:-}" ] && $PSETUP; PSNAP=$(row_snap "$PROW"); echo "scenario $name (parked tier, N=$n, row $PROW, actions: $acts)"
  LAST_OUT=$(T env "$@" STUB_ACTIONS="$BASE/actions" STUB_ARGS="$BASE/args" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 ITEM_TIMEOUT=120 KOFXI_NIGHTLY= scripts/batch.sh --tier parked "$n" 2>&1); local rc=$?
  echo "$LAST_OUT" | grep -E '^\[|parked tier|deferred|restored|stopped' | sed 's/^/    | /' | head -6
  [ "$rc" = "$want" ] && ok "exit $rc" || bad "exit $rc, expected $want"
}
if tb_group parked; then
run_parked parked 1 "none" 0
grep -q "This is a parked row" "$BASE/args" 2>/dev/null && grep -q "Queue note:" "$BASE/args" && ok "prompt carries the parked brief" || bad "no parked brief in the prompt"
grep -q "^$PROW	$PPHASE	" config/parked_attempts.tsv 2>/dev/null && ok "attempt recorded for phase $PPHASE" || bad "no parked_attempts.tsv line for $PROW"
ppct=$(git show "$WTHEAD:config/queue_pct.tsv" | awk -v a="$PROW" '$1 == a {print $2}'); plim=3; awk -v p="${ppct:-0}" 'BEGIN{exit !(p+0 >= 95)}' && plim=6
grep -q "(attempt limit $plim)" "$BASE/args" && ok "parked row at ${ppct:-none}%: attempt limit $plim" || bad "parked row at ${ppct:-none}%: no '(attempt limit $plim)' in the prompt: $(grep -o 'attempt limit [0-9]*' "$BASE/args")"
st=$(q_status "$PROW"); case "$st" in parked|deferred) ok "row is $st after the attempt";; *) bad "row status $st";; esac
[ "$(python3 -I scripts/fn.py peek --tier parked)" != "$PROW" ] && ok "next peek skips the attempted row" || bad "peek still returns $PROW"
git log --format=%s "$WTHEAD"..HEAD | grep -q "^queue: parked tier $PROW" && ok "outcome committed" || bad "no 'queue: parked tier' commit"
[ -z "$(git status --porcelain)" ] && ok "tree clean" || { bad "tree dirty"; dirty; }
ndef0=$(git show "$WTHEAD:docs/QUEUE.md" | grep -c '| deferred |')
fresh_row() {   # no earlier Opus attempt or no-gain record for $PROW (so only the % decides), committed
  awk -F'\t' -v a="$PROW" '!($2 == a && $4 == "opus")' docs/MODELS.tsv > tmp.m && mv tmp.m docs/MODELS.tsv
  awk -F'\t' -v a="$PROW" '$1 != a' config/parked_attempts.tsv > tmp.p && mv tmp.p config/parked_attempts.tsv
  git add docs/MODELS.tsv config/parked_attempts.tsv; git commit -qm "test: fresh parked row" --allow-empty; }
low_row() { fresh_row; awk -F'\t' -v OFS='\t' -v a="$PROW" '$1 == a {$2 = "50.0"} 1' config/queue_pct.tsv > tmp.q && mv tmp.q config/queue_pct.tsv
  git add config/queue_pct.tsv; git commit -qm "test: parked row at 50%"; }
second_row() { fresh_row; printf '%s\t0\t2026-01-01\t50.0\t50.0\tno-gain\n' "$PROW" >> config/parked_attempts.tsv
  git add config/parked_attempts.tsv; git commit -qm "test: earlier no-gain attempt"; }
PSETUP=low_row run_parked parkedlow 1 "none" 0
[ "$(q_status "$PROW")" = parked ] && ok "50% with no gain on a first attempt: stays parked (no <80% deferral)" || bad "status $(q_status "$PROW"), expected parked"
PSETUP=second_row run_parked parkeddefer 1 "none" 0
[ "$(q_status "$PROW")" = deferred ] && ok "no gain on a second attempt: deferred" || bad "status $(q_status "$PROW"), expected deferred"
python3 -I scripts/progress.py --ro | grep -q ", $((ndef0 + 1)) deferred" && ok "make status counts it ($((ndef0 + 1)) deferred)" || bad "progress line: $(python3 -I scripts/progress.py --ro | sed -n 3p)"
python3 -I scripts/fn.py revive "$PROW" >/dev/null && [ "$(q_status "$PROW")" = parked ] && ok "revive -> parked" || bad "revive failed"
run_parked parkedcut 1 "startlimit" 7
echo "$LAST_OUT" | grep -q "restored parked row $(printf '0x%X' "$PROW") exactly" && ok "row restored right after the cut (no pre-flight needed)" || bad "no 'restored parked row ... exactly' line"
expect_same_row "$PROW" "$PSNAP" "right after the cut"
[ ! -f build/inflight.txt ] && ok "in-flight marker cleared by the restore" || bad "build/inflight.txt left after the restore"
out=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 KOFXI_NIGHTLY= T scripts/batch.sh 0 2>&1)
echo "$out" | grep -q "pre-flight: requeued" && bad "next pre-flight requeued a row" || ok "next pre-flight requeued nothing"
[ "$(q_status "$PROW")" = parked ] && ok "row still parked (not requeued to todo)" || bad "row status $(q_status "$PROW") after pre-flight"
expect_same_row "$PROW" "$PSNAP" "after the next pre-flight"
# started and edited, then cut off (the 0x14B8A0 case, 2026-12-12): row, % and saved attempt unchanged before any pre-flight; the edit is not counted
run_parked parkededit 1 "editlimit" 7
expect_same_row "$PROW" "$PSNAP" "right after the cut"
grep -q "^$PROW	$PPHASE	" config/parked_attempts.tsv 2>/dev/null && bad "cut-off attempt was recorded" || ok "cut-off attempt not counted"
grep "| $PROW |" docs/QUEUE.md | grep -q 'interrupted run' && bad "row note says 'interrupted run'" || ok "no 'interrupted run' note"
grep -q "^$PROW	$PPHASE	" config/parked_attempts.tsv 2>/dev/null && bad "cut-off attempt was recorded" || ok "cut-off attempt not counted"
[ -z "$(git status --porcelain)" ] && ok "tree clean after pre-flight" || { bad "tree dirty after pre-flight"; dirty; }
# fn.py park --keep-note on a row that is already parked keeps the old note (it was dropped before 2026-12-18)
if [ "$(q_status "$PROW")" = parked ]; then
  pold=$(grep "| $PROW |" docs/QUEUE.md | awk -F'|' '{gsub(/^ +| +$/, "", $10); print $10}')
  python3 -I scripts/fn.py park "$PROW" "test: keep-note on a parked row" --keep-note >/dev/null
  pnew=$(grep "| $PROW |" docs/QUEUE.md | awk -F'|' '{gsub(/^ +| +$/, "", $10); print $10}')
  [ -n "$pold" ] && [ "$pnew" = "test: keep-note on a parked row / $pold" ] && ok "park --keep-note on a parked row keeps its note" || bad "park --keep-note on a parked row: note now '${pnew:0:120}'"
  git checkout -q -- docs/QUEUE.md
else bad "park --keep-note test: $PROW is $(q_status "$PROW"), not parked"; fi

# parked pick order: a register-only row at >= 99% gets no Opus attempt even when parked_order.txt lists it first; a row whose newest note
# names a concrete untried change is taken before closer rows
git reset -q --hard "$WTHEAD"
RREG=""   # the first register-only row at >= 99% that is still parked (PARKED.tsv lags matches: 0x196410 matched by PR #2)
for r in $(awk -F'\t' '$5 == "register" && $4 + 0 >= 99 {print $1}' docs/PARKED.tsv); do
  [ "$(q_status "$r")" = parked ] && { RREG=$r; break; }
done
if [ -n "$RREG" ]; then
  { echo "$RREG"; cat config/parked_order.txt; } > tmp.o && mv tmp.o config/parked_order.txt
  [ "$(python3 -I scripts/fn.py peek --tier parked)" != "$RREG" ] && ok "register-only row $RREG at >= 99%: no Opus attempt (peek skips it although listed first)" || bad "peek returned the register-only row $RREG at >= 99%"
  git checkout -q -- config/parked_order.txt
else bad "no parked register-only row at >= 99% in docs/PARKED.tsv to test the exclusion with"; fi
grep -v '^0x' config/parked_order.txt > tmp.o; mv tmp.o config/parked_order.txt   # no listed rows: the scored pick decides
python3 - <<'PY'
import re
src = open('scripts/fn.py').read(); ns = {'re': re}
exec(src[src.index('NEXT_CLAIM ='):src.index('def read_pct():')], ns)
L = open('docs/QUEUE.md').read().split('\n')
for i, l in enumerate(L):   # no other row with a next step: the planted one must beat every closer row
    c = l.split('|')
    if len(c) == 11 and c[8].strip() == 'parked' and ns['next_step'](c[9].strip()): c[9] = ' test: note cleared '; L[i] = '|'.join(c)
open('docs/QUEUE.md', 'w').write('\n'.join(L))
PY
P0=$(python3 -I scripts/fn.py peek --tier parked)
PLOW=$(python3 - "$P0" <<'PY'
import sys, re
sys.path.insert(0, 'scripts'); src = open('scripts/fn.py').read(); ns = {'re': re}
exec(src[src.index('NEXT_CLAIM ='):src.index('def read_pct():')], ns)
P = {l.split('\t')[0]: float(l.split('\t')[1]) for l in open('config/queue_pct.tsv') if l.startswith('0x')}
K = {l.split('\t')[0]: l.split('\t')[4] for l in open('docs/PARKED.tsv') if l.startswith('0x')}
rows = [[x.strip() for x in l.split('|')] for l in open('docs/QUEUE.md')]
c = [r for r in rows if len(r) > 9 and r[8] == 'parked' and r[2] != sys.argv[1] and not ns['next_step'](r[9]) and K.get(r[2]) == 'structural' and 0 < P.get(r[2], 0) < P.get(sys.argv[1], 100)]   # any row below the current pick (fn.py has no % cap for next-step rows; every parked row is >= 93.8% since 2026-12-23)
print(min(c, key=lambda r: P.get(r[2], 0))[2] if c else '')
PY
)
if [ -n "$PLOW" ]; then
  python3 - "$PLOW" <<'PY'
import sys
L = open('docs/QUEUE.md').read().split('\n')
for i, l in enumerate(L):
    c = l.split('|')
    if len(c) > 10 and c[2].strip() == sys.argv[1]: c[9] = ' test: Next: declare k as unsigned short before i '; L[i] = '|'.join(c)
open('docs/QUEUE.md', 'w').write('\n'.join(L))
PY
  [ "$(python3 -I scripts/fn.py peek --tier parked)" = "$PLOW" ] && ok "a row whose note names an untried change ($PLOW) goes before closer rows (was $P0)" || bad "peek gave $(python3 -I scripts/fn.py peek --tier parked), expected the next-step row $PLOW"
else bad "no structural parked row below $P0's % to plant a next step on"; fi
git checkout -q -- docs/QUEUE.md config/parked_order.txt
# fn.py brief warns about a claim in the note
python3 - "$PROW" <<'PY'
import sys
L = open('docs/QUEUE.md').read().split('\n')
for i, l in enumerate(L):
    c = l.split('|')
    if len(c) > 10 and c[2].strip() == sys.argv[1]: c[9] = ' test: code matches except reloc names; ' + c[9].strip() + ' '; L[i] = '|'.join(c)
open('docs/QUEUE.md', 'w').write('\n'.join(L))
PY
python3 -I scripts/fn.py brief "$PROW" 2>/dev/null | grep -q '^UNVERIFIED CLAIM' && ok "brief flags a 'code matches' claim as unverified" || bad "no UNVERIFIED CLAIM line in fn.py brief"
# claimcheck builds the claimed attempt: not a match -> the note says what it built to, committed; a second run is skipped (same attempt)
git add docs/QUEUE.md; git commit -qm "test: claim in a note"
rm -f build/claimcheck.tsv   # its cache (one check per attempt version) outlives the reset: an earlier pass may have checked this attempt
cout=$(T python3 -I scripts/claimcheck.py "$PROW" 2>&1); crc=$?
echo "$cout" | sed 's/^/    | /' | head -3
if [ "$crc" = 10 ]; then ok "claimcheck: $PROW matched (committed)"
else
  [ "$crc" = 0 ] && grep "| $PROW |" docs/QUEUE.md | grep -q '\[claimcheck ' && ok "claimcheck: not a match, note annotated" || bad "claimcheck exit $crc, note: $(grep "| $PROW |" docs/QUEUE.md | cut -c1-160)"
  git log -1 --format=%s | grep -q "^queue: claimcheck $PROW" && ok "claimcheck commit" || bad "no claimcheck commit: $(git log -1 --format=%s)"
  ch=$(git rev-parse HEAD); T python3 -I scripts/claimcheck.py "$PROW" >/dev/null 2>&1
  [ "$(git rev-parse HEAD)" = "$ch" ] && [ -z "$(git status --porcelain)" ] && ok "second claimcheck run on the same attempt: nothing done" || bad "second claimcheck run changed the tree or committed"
fi
[ -z "$(git status --porcelain)" ] && ok "tree clean after claimcheck" || { bad "tree dirty after claimcheck"; dirty; }
# batch.sh hooks: claimcheck after a parked attempt (exit 10 = a verified match, counted) and in pre-flight; the colouring tier in pre-flight (exit 3 stops)
mkdir -p "$BASE/ct"; printf '#!/bin/sh\necho "stub $*" >> %s/ct/calls\nexit ${STUB_RC:-0}\n' "$BASE" > "$BASE/ct/stub.sh"; chmod +x "$BASE/ct/stub.sh"; rm -f "$BASE/ct/calls"
STUB_RC=10 run_parked parkedclaim 1 "none" 0 CLAIMCHECK="$BASE/ct/stub.sh" STUB_RC=10
grep -q "^stub --all" "$BASE/ct/calls" && ok "pre-flight runs claimcheck --all" || bad "no claimcheck --all in pre-flight"
grep -q "^stub $PROW" "$BASE/ct/calls" && ok "claimcheck runs on the parked row after its attempt" || bad "no claimcheck call for $PROW: $(cat "$BASE/ct/calls" 2>/dev/null | tr '\n' ';')"
echo "$LAST_OUT" | grep -q "claim checked: MATCH" && ok "a claimcheck match is reported" || bad "no 'claim checked: MATCH' line"
git reset -q --hard "$WTHEAD"; rm -f "$BASE/ct/calls"
out=$(T env COLOR_TIER_MIN=5 COLORTIER="$BASE/ct/stub.sh" CLAIMCHECK=true PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 KOFXI_NIGHTLY= scripts/batch.sh 0 2>&1); rc=$?
grep -q "^stub --max-min 5" "$BASE/ct/calls" && [ "$rc" = 0 ] && ok "pre-flight runs the colouring tier (COLOR_TIER_MIN=5)" || bad "colouring tier not run in pre-flight (exit $rc, calls: $(cat "$BASE/ct/calls" 2>/dev/null))"
out=$(T env COLOR_TIER_MIN=5 COLORTIER="$BASE/ct/stub.sh" STUB_RC=3 CLAIMCHECK=true PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 KOFXI_NIGHTLY= scripts/batch.sh 0 2>&1); rc=$?
[ "$rc" = 3 ] && ok "colouring tier exit 3 (not restored) stops the batch (exit 3)" || bad "colouring tier exit 3: batch exit $rc"
# colortier.py itself on one row, recorded once per version of the attempt. The row is picked by property (scripts/tb_pick.py colortier;
# no fixed address): the first open register-only candidate (colortier.py --list) whose function has a named parameter; colorsolve is a stand-in
# (COLORSOLVE) that reports one pair "that parameter before another name", so the parameter path (reported, no variant compiled) runs
# whatever the real rows' pairs are
git reset -q --hard "$WTHEAD"; rm -f build/colortier.tsv
cat > "$BASE/ct/colorsolve.py" <<'CSEOF'
import json, re, sys
a = sys.argv[1:]; addr = int(a[0], 16); src = open(a[a.index('--src') + 1]).read(); out = a[a.index('--json') + 1]
m = re.search(r'^\w[^\n]*\bFUN_%08x\(([^()]*)\)\s*\n\{' % addr, src, re.M)
ps = [re.search(r'(\w+)\s*$', q.strip()).group(1) for q in m.group(1).split(',')] if m and m.group(1).strip() not in ('', 'void') else []
sg = [{'func': 'FUN_%08x' % addr, 'kind': 'decl-before', 'x': ps[0], 'y': 'stub_y'}] if ps else []
json.dump({'errors': [], 'suggestions': sg}, open(out, 'w'))
CSEOF
CTP=$(python3 -I scripts/tb_pick.py colortier 2>&1); CT=$(echo "$CTP" | grep -oE '^0x[0-9a-f]+')
if [ -n "$CT" ]; then
  CU=$(python3 -I scripts/fn.py unitof "$CT"); CX=$(printf '0x%X' "$CT")
  cout=$(T env COLORSOLVE="$BASE/ct/colorsolve.py" python3 -I scripts/colortier.py "$CT" --rounds 1 2>&1); crc=$?
  echo "$cout" | sed 's/^/    | /' | head -2
  [ "$crc" = 0 ] && echo "$cout" | grep -q "^$CX: no match" && grep -q 'a parameter' "build/colortier/$CU.txt" && ok "colortier ($CX): parameter pair reported, no match, exit 0" || bad "colortier on $CT: exit $crc, $(echo "$cout" | tail -1)"
  grep -q "^$CT	" build/colortier.tsv && ! python3 -I scripts/colortier.py --list | grep -q "^$CT	" && ok "colortier: the tried attempt is not listed again" || bad "colortier: $CT not recorded or still listed"
  [ -z "$(git status --porcelain)" ] && ok "tree clean after colortier" || { bad "tree dirty after colortier"; dirty; }
else bad "colortier fixture: $CTP"; fi

fi  # parked
if tb_group merge; then
# merge tier in pre-flight (scripts/mergetier.py) with a stub filemerge and injected candidates: an evidence-backed candidate that matches
# is committed as "merge: ...", a failing one is recorded and not committed, ineligible ones (not all matched, conflict) are not tried,
# nothing is tried twice, the review list is written, tree clean
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray build/park_pending.tsv build/parked_inflight.txt build/inflight.txt
mkdir -p "$BASE/merge"; cat > "$BASE/merge/stub.sh" <<'MEOF'
#!/bin/bash
if [ "$1" = 0xAAA ]; then printf '# stub merge %s\n' "$1" >> config/cfiles.tsv; echo "MATCH: stub $1-$2"; exit 0; fi
echo "DIFFERENT: stub $1-$2"; exit 1
MEOF
chmod +x "$BASE/merge/stub.sh"
printf 'start\tend\tfunctions\tall_matched_c\tunits\tconflict\tevidence\n0xAAA\t0xBBB\t2\tTrue\tu1 u2\t\tshared/strong rodata\n0xCCC\t0xDDD\t2\tTrue\tu3 u4\t\tinverted/strong data\n0xEEE\t0xFFF\t2\tFalse\tu5 u6\t\tshared/strong\n0x111\t0x222\t2\tTrue\tu7 u8\tdivcheck\tshared/strong\n' > "$BASE/merge/cand.tsv"
echo "scenario merge (pre-flight merge tier, stub filemerge)"
mhead=$(git rev-parse HEAD)
out=$(MERGE_TIER=1 MERGE_TOOL="$BASE/merge/stub.sh" MERGE_CANDIDATES="$BASE/merge/cand.tsv" STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 KOFXI_NIGHTLY= T scripts/batch.sh 0 2>&1); rc=$?
echo "$out" | grep "merge:" | sed 's/^/    | /' | head -6
[ "$rc" = 0 ] && ok "pre-flight with the merge tier: exit 0" || bad "pre-flight with the merge tier: exit $rc"
git log --format=%s "$mhead"..HEAD | grep -q "^merge: 0xAAA-0xBBB" && ok "matching candidate committed" || bad "no 'merge: 0xAAA-0xBBB' commit"
git log --format=%s "$mhead"..HEAD | grep -q "^merge: 0xCCC" && bad "failing candidate committed" || ok "failing candidate not committed"
grep -q "^0xCCC	0xDDD	u3 u4	.*	different	" config/merge_attempts.tsv && ok "failing candidate recorded" || bad "0xCCC not in config/merge_attempts.tsv"
grep -qE "^0x(EEE|111)	" config/merge_attempts.tsv && bad "ineligible candidate tried" || ok "ineligible candidates (not all matched, conflict) not tried"
[ -s docs/MERGE-REVIEW.md ] && git cat-file -e HEAD:docs/MERGE-REVIEW.md 2>/dev/null && ok "review list written and committed" || bad "docs/MERGE-REVIEW.md missing from HEAD"
[ -z "$(git status --porcelain)" ] && ok "tree clean after the merge tier" || { bad "tree dirty after the merge tier:"; dirty; }
out=$(MERGE_TIER=1 MERGE_TOOL="$BASE/merge/stub.sh" MERGE_CANDIDATES="$BASE/merge/cand.tsv" STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 KOFXI_NIGHTLY= T scripts/batch.sh 0 2>&1)
echo "$out" | grep -q "0 eligible to try (2 already tried)" && ok "second pre-flight tries nothing again" || bad "second pre-flight: $(echo "$out" | grep 'merge:' | head -2)"
# --only START END (hand-run waves): only that candidate is tried, a recorded failure again; an ineligible one is refused (exit 2).
# A filemerge BOUNDARY: result (string pool shared with code outside the range) is recorded as `boundary` and listed under
# "Boundary questions" in docs/MERGE-REVIEW.md, not merged.
cat > "$BASE/merge/stub2.sh" <<'MEOF'
#!/bin/bash
case "$1" in
  0x1A1) printf '# stub merge %s\n' "$1" >> config/cfiles.tsv; echo "MATCH: stub $1-$2"; exit 0;;
  0x1C1) echo "BOUNDARY: string pool 0x9000-0x9100: 0x9010-0x9020 outside (used by 0x1D10)"; echo "REFUSED: string pool interleaved with data used outside the range"; exit 2;;
esac
echo "DIFFERENT: stub $1-$2"; exit 1
MEOF
chmod +x "$BASE/merge/stub2.sh"
printf 'start\tend\tfunctions\tall_matched_c\tunits\tconflict\tevidence\n0x1A1\t0x1B1\t2\tTrue\tv1 v2\t\tshared/strong rodata\n0x1C1\t0x1D1\t2\tTrue\tv3 v4\t\tshared/strong rodata\n0x1E1\t0x1F1\t2\tFalse\tv5 v6\t\tshared/strong rodata\n' > "$BASE/merge/cand2.tsv"
mhead=$(git rev-parse HEAD)
out=$(MERGE_TOOL="$BASE/merge/stub2.sh" MERGE_CANDIDATES="$BASE/merge/cand2.tsv" T python3 -I scripts/mergetier.py --only 0x1C1 0x1D1 2>&1); rc=$?
echo "$out" | sed 's/^/    | /' | cut -c1-160 | head -3
[ "$rc" = 0 ] && ok "mergetier --only: exit 0" || bad "mergetier --only: exit $rc"
grep -q "^0x1C1	0x1D1	v3 v4	.*	boundary	BOUNDARY: string pool" config/merge_attempts.tsv && ok "BOUNDARY result recorded as boundary" || bad "no boundary row for 0x1C1 in config/merge_attempts.tsv"
grep -q "^0x1A1	" config/merge_attempts.tsv && bad "--only tried another candidate" || ok "--only tried that candidate only"
sed -n '/^## Boundary questions/,$p' docs/MERGE-REVIEW.md | grep -q '^| 0x1C1-0x1D1 | 2 | string pool 0x9000' && ok "boundary question listed in docs/MERGE-REVIEW.md" || bad "0x1C1 not under 'Boundary questions' in docs/MERGE-REVIEW.md"
git log --format=%s "$mhead"..HEAD | grep -q '^merge: ' && bad "boundary candidate committed as a merge" || ok "boundary candidate not merged"
out=$(MERGE_TOOL="$BASE/merge/stub2.sh" MERGE_CANDIDATES="$BASE/merge/cand2.tsv" T python3 -I scripts/mergetier.py --only 0x1E1 0x1F1 2>&1); rc=$?
[ "$rc" = 2 ] && echo "$out" | grep -q 'not all matched' && ok "--only on an ineligible candidate refused (exit 2)" || bad "--only ineligible: exit $rc, $out"
out=$(MERGE_TOOL="$BASE/merge/stub2.sh" MERGE_CANDIDATES="$BASE/merge/cand2.tsv" T python3 -I scripts/mergetier.py --only 0x1A1 0x1B1 2>&1); rc=$?
git log --format=%s "$mhead"..HEAD | grep -q '^merge: 0x1A1-0x1B1' && ok "--only on a matching candidate commits it" || bad "--only 0x1A1: no merge commit (exit $rc)"
[ -z "$(git status --porcelain)" ] && ok "tree clean after --only runs" || { bad "tree dirty after --only:"; dirty; }

# merge tier with the REAL scripts/filemerge.py: two adjacent small matched units (picked here: no strings, statics, types or pragmas) with
# comments of every kind (a multi-line /* desc: */ above the function, the units' name lines, a header comment shared by both, a two-line
# header comment, a trailing comment on a duplicate extern) -> committed `merge: ...`, every comment in the merged file, make verify MATCH,
# tree clean. Then a merge that would lose a comment (one struct, a different comment inside it in each unit) -> filemerge REFUSED, exit 2,
# the units untouched.
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray build/park_pending.tsv build/parked_inflight.txt build/inflight.txt
MCP=$(python3 -I - <<'PY3'
import re, os
Q = {}
for l in open('docs/QUEUE.md'):
    c = [x.strip() for x in l.split('|')]
    if len(c) > 9 and c[1].isdigit(): Q[int(c[2], 16)] = c[8]
U = sorted((int(r[1], 16), int(r[2], 16), r[0], len(r)) for r in (l.split('\t') for l in open('config/cfiles.tsv').read().split('\n')) if len(r) >= 3 and r[1].startswith('0x'))
def small(s, e, u):
    p = 'src/%s.c' % u
    if not os.path.exists(p): return False
    t = open(p).read()
    if re.search(r'\bstatic\b|s_[0-9a-f]{6}|INCLUDE_ASM|asm_inc|#pragma|\bstruct\b|typedef|/\*[^\n]*\n[^\n]*\*/', t) or len(t) > 900: return False
    fs = [x for x in Q if s <= x < e]
    return bool(fs) and all(Q[x] == 'matched' for x in fs)
for a, b in zip(U, U[1:]):
    if a[1] == b[0] and a[3] == 3 and b[3] == 3 and small(*a[:3]) and small(*b[:3]):
        print('0x%x 0x%x %s %s' % (a[0], b[1], a[2], b[2])); break
PY3
)
read -r MCS MCE MCA MCB <<< "$MCP"
echo "scenario mergecomments (merge tier, real filemerge: $MCA + $MCB, $MCS-$MCE)"
if [ -z "$MCB" ]; then bad "mergecomments: no pair of small adjacent matched units found"; else
python3 -I - "src/$MCA.c" "src/$MCB.c" <<'PY3'
import re, sys
a, b = sys.argv[1], sys.argv[2]
s = open(a).read()
s = s.replace('#include "symbols.h"\n', '#include "symbols.h"\n/* tbmc header note, shared by both units */\n/* tbmc header note of the first unit only,\n * over two lines */\n', 1)
m = re.search(r'^(?!extern|typedef|#)[A-Za-z_][\w \*]*\b\w+\s*\([^;{]*\)\s*\{', s, re.M)
s = s[:m.start()] + '/* desc: tbmc multi-line description of the first function,\n * second line. */\n' + s[m.start():]
open(a, 'w').write(s)
ex = re.search(r'^extern [^\n]*;$', s, re.M)          # a duplicate of the first unit's first extern, with a trailing comment
t = open(b).read()
t = t.replace('#include "symbols.h"\n', '#include "symbols.h"\n/* tbmc header note, shared by both units */\n' + (ex.group(0) + ' /* tbmc trailing comment on a duplicate extern */\n' if ex else '/* tbmc trailing comment on a duplicate extern */\n'), 1)
open(b, 'w').write(t)
PY3
git add "src/$MCA.c" "src/$MCB.c"; git commit -qm "test: comment fixture for the merge tier"
MCC=$(cat "src/$MCA.c" "src/$MCB.c" | python3 -I -c "import re, sys; [print(re.sub(r'\s+', ' ', c)) for c in dict.fromkeys(re.findall(r'/\*(?:[^*]|\*(?!/))*\*/', sys.stdin.read()))]")
printf 'start\tend\tfunctions\tall_matched_c\tunits\tconflict\tevidence\n%s\t%s\t2\tTrue\t%s %s\t\tshared/strong rodata\n' "$MCS" "$MCE" "$MCA" "$MCB" > "$BASE/merge/cand_mc.tsv"
mhead=$(git rev-parse HEAD)
out=$(MERGE_TIER=1 MERGE_CANDIDATES="$BASE/merge/cand_mc.tsv" STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 KOFXI_NIGHTLY= T scripts/batch.sh 0 2>&1); rc=$?
echo "$out" | grep "merge:" | sed 's/^/    | /' | cut -c1-200 | head -4
[ "$rc" = 0 ] && ok "pre-flight with the real filemerge: exit 0" || bad "pre-flight with the real filemerge: exit $rc"
git log --format=%s "$mhead"..HEAD | grep -qi "^merge: $MCS-" && ok "merge committed" || bad "no 'merge: $MCS-...' commit"
[ ! -e "src/$MCB.c" ] && [ -f "src/$MCA.c" ] && ok "two units -> src/$MCA.c" || bad "units not merged (src/$MCB.c still there)"
MCM=$(python3 -I -c "import re, sys; print(re.sub(r'\s+', ' ', open(sys.argv[1]).read()))" "src/$MCA.c")
MCL=$(echo "$MCC" | while IFS= read -r c; do case "$MCM" in *"$c"*) ;; *) echo "$c";; esac; done)
[ -z "$MCL" ] && ok "every comment of the units kept ($(echo "$MCC" | grep -c .))" || bad "comments lost by the merge: $MCL"
python3 -I - "src/$MCA.c" "$MCB" <<'PY3' && ok "desc and name lines directly above their functions" || bad "comment blocks not above their functions"
import re, sys
t = open(sys.argv[1]).read()
sys.exit(0 if re.search(r'second line\. \*/\n[A-Za-z_][^\n]*\(', t) and re.search(r'/\* \w+ 0x[0-9A-F]+, \d+ bytes \*/\n(?:/\*[^\n]*\*/\n)*[A-Za-z_][^\n]*\b\w+\s*\(', t[t.index('second line'):]) else 1)
PY3
make -s verify 2>/dev/null | grep -q 'MATCH: image is byte-identical' && ok "make verify MATCH after the merge" || bad "make verify not MATCH after the merge"
[ -z "$(git status --porcelain)" ] && ok "tree clean" || { bad "tree dirty:"; dirty; }
# a merge that would drop a comment is refused
git reset -q --hard "$mhead"; make -s split >/dev/null 2>&1
sed -i '1a typedef struct { int a; /* tbmc first */ } TbmcS;' "src/$MCA.c"; sed -i '1a typedef struct { int a; /* tbmc second */ } TbmcS;' "src/$MCB.c"
git add "src/$MCA.c" "src/$MCB.c"; git commit -qm "test: conflicting comments"
out=$(T python3 -I scripts/filemerge.py "$MCS" "$MCE" 2>&1); rc=$?
echo "$out" | sed 's/^/    | /' | cut -c1-200 | head -2
[ "$rc" = 2 ] && echo "$out" | grep -q "^REFUSED: the merged file would drop 1 comment" && ok "filemerge refuses a merge that loses a comment (exit 2)" || bad "filemerge on lost comment: exit $rc, $(echo "$out" | head -1)"
[ -z "$(git status --porcelain)" ] && ok "units untouched after the refusal" || { bad "tree dirty after the refusal:"; dirty; }
make -s split >/dev/null 2>&1
# rename-outs across units (docs/CONSOLIDATION.md "Blockers"): both units of the pair rename names out of symbols.h
# (`#define X X_shared_h` before the include, `#undef X` after), one name in both, one in each -> the merged file has every pair once,
# the defines before its one #include "symbols.h" and the undefs right after, make verify MATCH. Then two units renaming one name to
# different targets -> REFUSED, units untouched.
git reset -q --hard "$mhead"; make -s split >/dev/null 2>&1
RNS=$(python3 -I - "src/$MCA.c" "src/$MCB.c" <<'PY3'
import re, sys
used = open(sys.argv[1]).read() + open(sys.argv[2]).read()
ns = [n for n in re.findall(r'^extern [^;(]*\b(\w+)\s*\(', open('src/symbols.h').read(), re.M) if not re.search(r'\b%s\b' % n, used)]
print(' '.join(ns[:3]))
PY3
)
read -r RN1 RN2 RN3 <<< "$RNS"
if [ -z "$RN3" ]; then bad "mergerename: fewer than 3 unused function names in src/symbols.h"; else
python3 -I - "src/$MCA.c" "$RN1 $RN2" <<'PY3'
import sys
p, ns = sys.argv[1], sys.argv[2].split(); t = open(p).read()
t = t.replace('#include "symbols.h"\n', ''.join('#define %s %s_shared_h\n' % (n, n) for n in ns) + '#include "symbols.h"\n' + ''.join('#undef %s\n' % n for n in ns), 1)
open(p, 'w').write(t)
PY3
python3 -I - "src/$MCB.c" "$RN1 $RN3" <<'PY3'
import sys
p, ns = sys.argv[1], sys.argv[2].split(); t = open(p).read()
sfx = {ns[0]: 'shared_h', ns[1]: 'symbols_h'}   # the second spelling in use in src/ (X_symbols_h)
t = t.replace('#include "symbols.h"\n', ''.join('#define %s %s_%s\n' % (n, n, sfx[n]) for n in ns) + '#include "symbols.h"\n' + ''.join('#undef %s\n' % n for n in ns), 1)
open(p, 'w').write(t)
PY3
make -s verify 2>/dev/null | grep -q 'MATCH: image is byte-identical' || bad "mergerename: fixture does not verify before the merge"
git add "src/$MCA.c" "src/$MCB.c"; git commit -qm "test: rename-out fixture"; rhead=$(git rev-parse HEAD)
echo "scenario mergerename (real filemerge, rename-outs $RN1 (both) $RN2 $RN3 (X_symbols_h))"
out=$(T python3 -I scripts/filemerge.py "$MCS" "$MCE" 2>&1); rc=$?
echo "$out" | sed 's/^/    | /' | cut -c1-200 | head -2
[ "$rc" = 0 ] && echo "$out" | grep -q '^MATCH:' && ok "filemerge with rename-outs in both units: MATCH" || bad "filemerge with rename-outs: exit $rc"
python3 -I - "src/$MCA.c" "$RN1 $RN2 $RN3" <<'PY3' && ok "each rename-out once, defines before the one #include \"symbols.h\", undefs right after the last #include" || bad "rename-outs misplaced in src/$MCA.c"
import re, sys
L = open(sys.argv[1]).read().split('\n'); ns = sys.argv[2].split()
inc = [i for i, l in enumerate(L) if l.strip() == '#include "symbols.h"']
d = {n: [i for i, l in enumerate(L) if re.match(r'#define %s %s_\w*h\b' % (n, n), l)] for n in ns}
u = {n: [i for i, l in enumerate(L) if re.match(r'#undef %s\s*$' % n, l)] for n in ns}
ok = len(inc) == 1 and all(len(d[n]) == 1 and len(u[n]) == 1 for n in ns)
last = max(i for i, l in enumerate(L) if l.startswith('#include'))   # undefs right after the last #include
ok = ok and all(d[n][0] < inc[0] for n in ns) and sorted(u[n][0] for n in ns) == list(range(last + 1, last + 1 + len(ns)))
sys.exit(0 if ok else 1)
PY3
make -s verify 2>/dev/null | grep -q 'MATCH: image is byte-identical' && ok "make verify MATCH after the rename-out merge" || bad "make verify not MATCH after the rename-out merge"
git reset -q --hard "$rhead"; make -s split >/dev/null 2>&1
sed -i "s/^#define $RN1 ${RN1}_shared_h/#define $RN1 ${RN1}_other_shared_h/" "src/$MCB.c"
git add "src/$MCB.c"; git commit -qm "test: conflicting rename-out"
out=$(T python3 -I scripts/filemerge.py "$MCS" "$MCE" 2>&1); rc=$?
[ "$rc" = 2 ] && echo "$out" | grep -q "^REFUSED: $RN1 renamed to" && ok "two rename targets for one name refused (exit 2)" || bad "conflicting rename-out: exit $rc, $(echo "$out" | head -1)"
[ -z "$(git status --porcelain)" ] && ok "units untouched after the refusal" || { bad "tree dirty after the rename refusal:"; dirty; }
make -s split >/dev/null 2>&1
fi
fi

# real filemerge on a pair with one definition made K&R-style (int/pointer parameters only: same code), a #pragma push/pop around
# the second unit's function placed between its name line and the definition, a PORT_UNIT_ guard of the second unit in
# port/include/port_protos.h and a known census row of it (synthetic, committed first) -> MATCH; the K&R function gets no forward
# prototype; the pragma lines stay below the first unit's function (not in the merged file's head); the guard and the row name the
# merged unit.
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; make -s split >/dev/null 2>&1
KRP=$(python3 -I - <<'PY3'
import re, os
Q = {}
for l in open('docs/QUEUE.md'):
    c = [x.strip() for x in l.split('|')]
    if len(c) > 9 and c[1].isdigit(): Q[int(c[2], 16)] = c[8]
U = sorted((int(r[1], 16), int(r[2], 16), r[0], len(r)) for r in (l.split('\t') for l in open('config/cfiles.tsv').read().split('\n')) if len(r) >= 3 and r[1].startswith('0x'))
DEF = re.compile(r'^(?!extern|typedef|#|static)([A-Za-z_][\w \*]*?\b)(\w+)\s*\(([^;{()]*)\)\s*\{', re.M)
def small(s, e, u):
    p = 'src/%s.c' % u
    if not os.path.exists(p): return None
    t = open(p).read()
    if re.search(r'\bstatic\b|s_[0-9a-f]{6}|INCLUDE_ASM|asm_inc|#pragma|\bstruct\b|typedef|PORT_', t) or len(t) > 1500: return None
    fs = [x for x in Q if s <= x < e]
    if not fs or not all(Q[x] == 'matched' for x in fs): return None
    ds = list(DEF.finditer(t))
    return ds if len(ds) == 1 else None
def kr(m):   # every parameter int, unsigned int or a pointer (promotion-stable: a K&R definition compiles the same)
    ps = [p.strip() for p in m.group(3).split(',')]
    return bool(ps) and ps != ['void'] and all(re.fullmatch(r'(?:(?:unsigned\s+)?int|(?:const\s+)?[A-Za-z_]\w*(?:\s+\w+)?\s*\*+)\s*\w+|(?:unsigned\s+)?int\s+\w+', p) and not re.search(r'\b(float|double|char|short)\b(?!\s*\*)', p) for p in ps)
for a, b in zip(U, U[1:]):
    if a[1] == b[0] and a[3] == 3 and b[3] == 3:
        da, db = small(*a[:3]), small(*b[:3])
        if da and db and (kr(da[0]) or kr(db[0])):
            print('0x%x 0x%x %s %s %s' % (a[0], b[1], a[2], b[2], 'a' if kr(da[0]) else 'b')); break
PY3
)
read -r KRS KRE KRA KRB KRW <<< "$KRP"
echo "scenario mergekr (real filemerge: $KRA + $KRB, $KRS-$KRE, K&R definition in unit $KRW)"
if [ -z "$KRW" ]; then bad "mergekr: no pair of small adjacent matched units with an int/pointer-parameter function found"; else
python3 -I - "src/$KRA.c" "src/$KRB.c" "$KRW" <<'PY3'
import re, sys
a, b, w = sys.argv[1], sys.argv[2], sys.argv[3]
DEF = re.compile(r'^(?!extern|typedef|#|static)([A-Za-z_][\w \*]*?\b)(\w+)\s*\(([^;{()]*)\)\s*\{', re.M)
# the pragma first (DEF matches only a prototype-style definition), then the K&R rewrite
t = open(b).read(); m = DEF.search(t)
blk = re.search(r'(?:^[ \t]*/\*(?:[^*]|\*(?!/))*\*/[ \t]*\n)*\Z', t[:m.start()], re.M)   # the comment block above the function
k = blk.start() + (t[blk.start():m.start()].find('*/\n') + 3 if blk.start() < m.start() else 0)   # after its first comment
t = t[:k] + '#pragma push\n#pragma tbkr_noop on\n' + t[k:].rstrip('\n') + '\n#pragma pop\n'
open(b, 'w').write(t)
p = a if w == 'a' else b
t = open(p).read(); m = DEF.search(t)
ps = [x.strip() for x in m.group(3).split(',')]
names = [re.search(r'(\w+)\s*$', x).group(1) for x in ps]
t = t[:m.start()] + '%s%s(%s)   /* tbkr K&R-style */\n%s\n{' % (m.group(1), m.group(2), ', '.join(names), '\n'.join('    %s;' % x for x in ps)) + t[m.end():]
open(p, 'w').write(t)
PY3

KRN=$(grep -o '^[A-Za-z_][^(]*\b\w\+(.*tbkr K&R' "src/$KRA.c" "src/$KRB.c" | head -1 | sed 's/.*[ *]\(\w\+\)(.*/\1/')
printf '#ifndef TBKR_GUARD\n#if defined(PORT_UNIT_%s) || defined(PORT_UNIT_%s)\n#endif\n#endif\n' "$KRA" "$KRB" >> port/include/port_protos.h
printf 'src/%s.c\ttbkr_fn\tshort-call\ttbkr_callee\ttbkr synthetic row\n' "$KRB" >> config/passthrough_known.tsv
make -s verify 2>/dev/null | grep -q 'MATCH: image is byte-identical' || bad "mergekr: fixture does not verify before the merge"
git add "src/$KRA.c" "src/$KRB.c" port/include/port_protos.h config/passthrough_known.tsv; git commit -qm "test: K&R / pragma / guard fixture"
out=$(T python3 -I scripts/filemerge.py "$KRS" "$KRE" 2>&1); rc=$?
echo "$out" | sed 's/^/    | /' | cut -c1-200 | head -2
[ "$rc" = 0 ] && echo "$out" | grep -q '^MATCH:' && ok "filemerge with a K&R definition and a unit's pragma: MATCH" || bad "mergekr: filemerge exit $rc"
M="src/$KRA.c"
[ -n "$KRN" ] && ! grep -qE "^[^/]*\b$KRN\s*\([^)]*\)\s*;" "$M" && ok "no forward prototype for the K&R function $KRN" || bad "mergekr: forward prototype of $KRN in $M (or no K&R function found: '$KRN')"
python3 -I - "$M" <<'PY3' && ok "the pragma lines stay with the second unit's function (below the first)" || bad "mergekr: pragma hoisted into the head"
import re, sys
t = open(sys.argv[1]).read()
end1 = t.find('\n}\n')   # the first function's closing brace (the fixture units have no struct: nothing else in column 0)
p = t.find('#pragma push')
sys.exit(0 if 0 < end1 < p and t.count('#pragma push') == 1 else 1)
PY3
grep -q "^#if defined(PORT_UNIT_$KRA)\$" port/include/port_protos.h && ! grep -q "PORT_UNIT_$KRB\b" port/include/port_protos.h && ok "port_protos.h guard renamed to the merged unit, deduplicated" || bad "mergekr: guard not renamed: $(grep -n 'PORT_UNIT_'"$KRA"'\|PORT_UNIT_'"$KRB" port/include/port_protos.h | head -2)"
grep -qP "^src/$KRA\.c\ttbkr_fn\t" config/passthrough_known.tsv && ok "known census row follows the merge" || bad "mergekr: census row not renamed"
make -s verify 2>/dev/null | grep -q 'MATCH: image is byte-identical' && ok "make verify MATCH after the K&R merge" || bad "make verify not MATCH after the K&R merge"
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; make -s split >/dev/null 2>&1
fi

# real filemerge on two adjacent matched units whose data ranges are only zero padding apart (< 16 bytes, picked here: the smallest
# pairs whose units have no per-unit settings in gap_pad.tsv / size_*.txt / dstrip_units.txt; up to 8 tried) -> MATCH, the merged
# unit's cfiles row has ONE data range from the first unit's start to the second's end (one object has one .rodata section).
# A pair whose trial merge does not compile or is refused (the units' types conflict: unrelated to the join) is skipped; one that
# compiles and differs fails. The join rule itself is also checked on synthetic bytes (scripts/rangejoin.py), so the scenario
# still tests it when no real pair qualifies (user 2027-01-02).
out=$(python3 -I - <<'PY3'
import sys; sys.path.insert(0, 'scripts'); import rangejoin as J
B = bytearray(0x100); B[0x48] = 1; f = lambda lo, hi: B[lo:hi]
cases = [([(0x10, 0x1c), (0x20, 0x30)], [(0x10, 0x30)], 'zero padding of 4 bytes: joined'),
         ([(0x40, 0x48), (0x4c, 0x50)], [(0x40, 0x48), (0x4c, 0x50)], 'a non-zero byte between: apart'),
         ([(0x60, 0x64), (0x74, 0x80)], [(0x60, 0x64), (0x74, 0x80)], '16 bytes apart: apart'),
         ([(0x20, 0x28), (0x10, 0x20)], [(0x10, 0x28)], 'adjacent, given out of order: joined')]
for r, want, lab in cases:
    got, ov = J.join(r, f); print('%s %s' % ('ok' if got == want and ov is None else 'bad', lab))
got, ov = J.join([(0x10, 0x24), (0x20, 0x28)], f); print('%s overlap reported' % ('ok' if got is None and ov == ((0x10, 0x24), (0x20, 0x28)) else 'bad'))
PY3
)
while read -r r lab; do [ "$r" = ok ] && ok "rangejoin (synthetic): $lab" || bad "rangejoin (synthetic): $lab"; done <<< "$out"
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; make -s split >/dev/null 2>&1
ZPS=$(python3 -I - <<'PY3'
import os
e = open('orig/SLPS_256.60', 'rb').read()
Q = {}
for l in open('docs/QUEUE.md'):
    c = [x.strip() for x in l.split('|')]
    if len(c) > 9 and c[1].isdigit(): Q[int(c[2], 16)] = c[8]
skip = set()
for f in ('config/gap_pad.tsv', 'config/size_small.txt', 'config/size_large.txt', 'config/dstrip_units.txt'):
    if os.path.exists(f): skip |= {l.split()[0] for l in open(f) if l.strip() and not l.startswith('#')}
U = sorted((int(r[1], 16), int(r[2], 16), r[0], [(int(r[i], 16), int(r[i + 1], 16)) for i in range(3, len(r) - 1, 2)])
           for r in (l.rstrip('\n').split('\t') for l in open('config/cfiles.tsv')) if len(r) >= 3 and r[1].startswith('0x'))
C = []
for a, b in zip(U, U[1:]):
    if a[1] != b[0] or len(a[3]) != 1 or len(b[3]) != 1 or a[2] in skip or b[2] in skip: continue
    ea, sb = a[3][0][1], b[3][0][0]
    if not (ea < sb < ea + 16) or any(e[ea - 0xFFF00:sb - 0xFFF00]): continue
    fs = [x for x in Q if a[0] <= x < b[1]]
    if not fs or not all(Q[x] == 'matched' for x in fs): continue
    C.append((os.path.getsize('src/%s.c' % a[2]) + os.path.getsize('src/%s.c' % b[2]), a, b))
for _, a, b in sorted(C)[:8]:
    print('0x%x 0x%x %s 0x%x 0x%x' % (a[0], b[1], a[2], a[3][0][0], b[3][0][1]))
PY3
)
echo "scenario mergezeropad ($(echo "$ZPS" | grep -c .) candidate pair(s))"
if [ -z "$ZPS" ]; then echo "  note: mergezeropad: no adjacent matched pair with data ranges only zero padding apart (and no per-unit settings); the join rule is covered by the synthetic cases"; else
zpok=; zpskip=0
while read -r ZS ZE ZU ZRS ZRE; do
  out=$(T python3 -I scripts/filemerge.py "$ZS" "$ZE" </dev/null 2>&1); rc=$?
  echo "$out" | grep -E '^(MATCH|DIFFERENT|REFUSED)' | sed 's/^/    | /' | cut -c1-160
  if [ "$rc" = 2 ] || { [ "$rc" = 1 ] && echo "$out" | grep -q 'Error compiling'; }; then   # type conflicts between the units: not this test's subject
    zpskip=$((zpskip + 1)); echo "    | skipped $ZS-$ZE: the trial merge does not compile or is refused"
    git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; make -s split >/dev/null 2>&1; continue
  fi
  if [ "$rc" != 0 ]; then bad "mergezeropad: $ZS-$ZE compiles but the image differs"; break; fi
  if [ "$rc" = 0 ]; then zpok=1
    row=$(grep -P "^$ZU\t" config/cfiles.tsv)
    [ "$(echo "$row" | cut -f4-)" = "$(printf '%s\t%s' "$ZRS" "$ZRE")" ] && ok "zero-padded data ranges joined into one ($ZRS-$ZRE) for $ZU" || bad "mergezeropad: cfiles row not one joined range: $row"
    make -s verify 2>/dev/null | grep -q 'MATCH: image is byte-identical' && ok "make verify MATCH after the zero-padding merge" || bad "make verify not MATCH after the zero-padding merge"
    break
  fi
  git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; make -s split >/dev/null 2>&1
done <<< "$ZPS"
[ -n "$zpok" ] || echo "  note: mergezeropad: no real pair qualified ($zpskip skipped: their merges do not compile); the join rule is covered by the synthetic cases"
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; make -s split >/dev/null 2>&1
fi

fi  # merge
if tb_group parked; then
# parked tier, cut off after `git rm` of the saved attempt (what `fn.py done` stages): pre-flight must leave the attempt tracked, not D + ??
run_parked parkedrm 1 "startrmlimit" 7
RMU=$(python3 -I scripts/fn.py unitof "$PROW")
out=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 KOFXI_NIGHTLY= T scripts/batch.sh 0 2>&1); rc=$?
echo "$out" | grep -E 'restored|committing|not clean|^ *[DM?]' | sed 's/^/    | /' | head -6
[ "$rc" = 0 ] && ok "next pre-flight: exit 0 (no 'working tree not clean')" || bad "next pre-flight: exit $rc"
echo "$LAST_OUT" | grep -q "restored parked row" && ok "row restored right after the cut" || bad "no 'restored parked row' line"
[ "$(q_status "$PROW")" = parked ] && ok "row still parked" || bad "row status $(q_status "$PROW")"
expect_same_row "$PROW" "$PSNAP" "after the cut and the next pre-flight"
git ls-files --error-unmatch "nonmatching/$RMU.c" >/dev/null 2>&1 && git cat-file -e "HEAD:nonmatching/$RMU.c" 2>/dev/null && ok "nonmatching/$RMU.c tracked and in HEAD" || bad "nonmatching/$RMU.c not tracked in HEAD"
[ -z "$(git status --porcelain)" ] && ok "tree clean" || { bad "tree dirty:"; dirty; }

# config/parked_order.txt: a listed row is picked before every unlisted one, whatever its best %
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp
OLAST=$(python3 -I - <<'PY3'
P = {l.split('\t')[0]: float(l.split('\t')[1]) for l in open('config/queue_pct.tsv') if l.strip()}
R = [c[2] for c in ([x.strip() for x in l.split('|')] for l in open('docs/QUEUE.md')) if len(c) > 9 and c[1].isdigit() and c[8] == 'parked']
print(min(R, key=lambda a: P.get(a, -1)))
PY3
)
echo 999 > config/parked_phase.txt   # a phase with no attempts yet: rows the real phase already tried (e.g. tonight's `only` rows) would be skipped
printf '# test\n%s\ttest\n' "$OLAST" > config/parked_order.txt
[ "$(python3 -I scripts/fn.py peek --tier parked)" = "$OLAST" ] && ok "parked_order.txt: listed row $OLAST picked first" || bad "parked_order.txt: peek is $(python3 -I scripts/fn.py peek --tier parked), not the listed $OLAST"
echo only >> config/parked_order.txt; python3 -I scripts/fn.py parked-attempt "$OLAST" 1 1 no-gain >/dev/null
[ "$(python3 -I scripts/fn.py peek --tier parked)" = none ] && ok "parked_order.txt only: no unlisted row picked once the listed one is attempted" || bad "parked_order.txt only: peek is $(python3 -I scripts/fn.py peek --tier parked), not none"
git checkout -q -- config 2>/dev/null

# parked tier, cut off after `fn.py done` passed: a real matched unit is turned into a parked row (fn.py fail + park, 99.99%), the stub runs start + done,
# edits docs/MATCHING-TIPS.md, then hits the usage limit. batch.sh must commit the match (not save it as an attempt) and set the doc edit aside.
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray build/park_pending.tsv build/parked_inflight.txt build/inflight.txt
read -r DU DA < <(python3 -I - <<'PY2'
rows = {c[2]: c for c in ([x.strip() for x in l.split('|')] for l in open('docs/QUEUE.md')) if len(c) > 9 and c[1].isdigit()}
best = None
for l in open('config/cfiles.tsv'):
    r = l.rstrip('\n').split('\t')
    if len(r) != 3 or r[0].startswith('#') or not r[0].startswith('fun_'): continue
    a = '0x%x' % int(r[1], 16); c = rows.get(a)
    if c and c[8] == 'matched' and c[4].isdigit() and 64 <= int(c[4]) <= 160 and (best is None or int(c[4]) < best[2]): best = (r[0], a, int(c[4]))
print(best[0], best[1])
PY2
)
python3 -I scripts/fn.py fail "$DU" "best 99.99%: test (matched unit turned back into a parked row)" >/dev/null 2>&1 && python3 -I scripts/fn.py park "$DA" "test: parked 99.99%. Next: declare i before j" >/dev/null   # a next step: first in the scored pick
git rm -q --ignore-unmatch config/parked_order.txt   # the pick order would put other rows ahead of the 99.99% row
git add -u config docs src calib; git add nonmatching; git commit -qm "test: $DU parked at 99.99%"; [ -z "$(git status --porcelain)" ] || { bad "doneint setup left a dirty tree"; git status --short | head -3; }
: > "$BASE/actions"; echo doneint > "$BASE/actions"; echo "scenario doneint ($DU $DA, parked tier)"
[ "$(python3 -I scripts/fn.py peek --tier parked)" = "$DA" ] || bad "doneint setup: peek is $(python3 -I scripts/fn.py peek --tier parked), not $DA"
out=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 ITEM_TIMEOUT=120 KOFXI_NIGHTLY= T scripts/batch.sh --tier parked 1 2>&1); rc=$?
echo "$out" | grep -E 'committed the verified|no longer verifies|stopped|recovered' | cut -c1-160 | sed 's/^/    | /' | head -5
[ "$rc" = 7 ] && ok "exit 7 (usage limit)" || bad "exit $rc, expected 7"
grep -q 'queue updated; commit: match' "$BASE/actions.done" && ok "stub's fn.py done passed" || bad "stub's fn.py done did not pass: $(tail -2 "$BASE/actions.done")"
echo "$out" | grep -q "after $DA: committed the verified match $DU" && ok "batch.sh committed the cut-off match" || bad "no 'committed the verified match' line"
[ "$(q_status "$DA")" = matched ] && ok "row matched" || bad "row status $(q_status "$DA")"
git log -1 --format=%B | grep -q "Committed by batch.sh" && git cat-file -e "HEAD:src/$DU.c" && ok "match commit has src/$DU.c" || bad "no match commit with src/$DU.c"
git cat-file -e "HEAD:nonmatching/$DU.c" 2>/dev/null && bad "stale nonmatching/$DU.c still in HEAD" || ok "stale attempt removed in the match commit"
grep -q "^$DA	$PPHASE	.*	100	matched" config/parked_attempts.tsv && ok "parked-tier attempt recorded as matched" || bad "no matched parked_attempts line for $DA"
[ ! -f build/inflight.txt ] && [ ! -f build/parked_inflight.txt ] && ok "in-flight marker cleared" || bad "build/inflight.txt left"
out=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 KOFXI_NIGHTLY= T scripts/batch.sh 0 2>&1); rc=$?
[ "$rc" = 0 ] && ok "next pre-flight: exit 0" || bad "next pre-flight: exit $rc"
echo "$out" | grep -q 'uncommitted edit of docs/MATCHING-TIPS.md (pre-flight) saved as build/stray/.*/pre-flight-docs__MATCHING-TIPS.md.patch and reverted' && ok "doc edit: loud line" || bad "no doc-stray line"
ls build/stray/*/pre-flight-docs__MATCHING-TIPS.md.patch >/dev/null 2>&1 && grep -q '^+- test tip written by an agent' build/stray/*/pre-flight-docs__MATCHING-TIPS.md.patch && ok "doc edit saved as a patch" || bad "no patch with the doc edit"
git diff --quiet HEAD -- docs/MATCHING-TIPS.md && ok "MATCHING-TIPS.md reverted to HEAD" || bad "MATCHING-TIPS.md still edited"
[ -z "$(git status --porcelain)" ] && ok "tree clean" || { bad "tree dirty:"; dirty; }
make -s verify 2>&1 | tail -1 | grep -q MATCH && ok "image byte-identical" || bad "make verify failed"

# re-eligibility rules (2026-12-23). Rule 1: a row whose last parked attempt is older than the match of a sibling (similar.py >= 0.45) gets one more:
# a phase-done parked row is picked again, a deferred one is revived by pre-flight (committed). Rule 3: `fn.py parked-phase auto` starts an `auto`
# phase only when the current one is old enough, and it reopens only rows whose last parked attempt was a gain. Synthetic sibling (fixture rule):
# RZ a structural parked row, RX another parked row deferred here, both listed (SIMILAR_EXTRA, scripts/similar.py) as 0.9 similar to a function
# outside the image whose `match:` commit is made here today; their parked attempts back-dated to 2000-01-01. The real 0.45 threshold applies.
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray build/park_pending.tsv
read -r RX RZ < <(python3 -I - <<'PY3'
import os
st = {}; kind = {}
for l in open('docs/QUEUE.md'):
    c = [x.strip() for x in l.split('|')]
    if len(c) > 9 and c[1].isdigit(): st[int(c[2], 16)] = c[8]
for l in open('docs/PARKED.tsv'):
    if l.startswith('0x'): kind[int(l.split('\t')[0], 16)] = l.split('\t')[4]
q = {l.split()[0].upper() for l in open('build/permuter_queue.tsv') if l.strip()} if os.path.exists('build/permuter_queue.tsv') else set()
P = sorted(a for a, s_ in st.items() if s_ == 'parked')
z = next((a for a in P if kind.get(a) not in (None, 'register') and 'FUN_%08X' % a not in q), None)
x = next((a for a in P if a != z), None)
print('0x%x 0x%x' % (x, z) if x and z else 'none none')
PY3
)
if [ "$RX" != none ]; then
  SIB=0x7ffff100; echo "    | rule-1 rows: deferred $RX, parked $RZ; synthetic sibling $SIB"
  python3 -I scripts/fn.py defer "$RX" "test: rule 1 fixture" >/dev/null
  printf '%s\t1\t0.900\t%s\ttest_sibling\tsrc/fun_7ffff100.c\n' "$RX" "$SIB" "$RZ" "$SIB" > "$BASE/simextra.tsv"
  export SIMILAR_EXTRA=$BASE/simextra.tsv; python3 -I scripts/similar.py --open >/dev/null 2>&1
  grep -q "^$RX	1	0.900	$SIB	" build/similar_open.tsv || bad "SIMILAR_EXTRA: synthetic rows not in build/similar_open.tsv"
  PH=$(python3 -I scripts/fn.py parked-phase)
  # every parked attempt of RX and RZ back-dated to 2000-01-01 (older than any match), plus one attempt of RZ in the current phase (phase done)
  sed -i -E "s/^($RX|$RZ)\t([^\t]*)\t[0-9-]+\t/\1\t\2\t2000-01-01\t/" config/parked_attempts.tsv
  # the fixture queue empties parked_attempts.tsv: give RX a back-dated attempt of its own (rule 1 needs a last attempt to compare)
  grep -q "^$RX	" config/parked_attempts.tsv || printf '%s\t%s\t2000-01-01\t90\t90\tno-gain\n' "$RX" "$((PH - 1))" >> config/parked_attempts.tsv
  printf '%s\t%s\t2000-01-01\t90\t90\tpermuter\n' "$RZ" "$PH" >> config/parked_attempts.tsv
  printf '# test: rule 1 row only\n%s\nonly\n' "$RZ" > config/parked_order.txt
  git add docs/QUEUE.md config/parked_attempts.tsv config/parked_order.txt; git commit -qm "test: $RX deferred, back-dated parked attempts of $RX and $RZ, order file only $RZ"
  git commit -q --allow-empty -m "match: test_sibling ($SIB)"   # the synthetic sibling, matched today (after the back-dated attempts)
  RO=$(python3 -I scripts/fn.py reopen)
  echo "$RO" | grep -qiP "^${RX}\tdeferred\t" && ok "reopen lists deferred $RX (sibling matched after its last attempt)" || bad "reopen: $(echo "$RO" | head -3 | tr '\n' '|')"
  [ "$(python3 -I scripts/fn.py peek --tier parked)" = "$(printf '0x%x' "$RZ")" ] && ok "rule 1: phase-done parked $RZ picked again" || bad "rule 1: peek --tier parked gives $(python3 -I scripts/fn.py peek --tier parked), not $RZ"
  [ "$(SIBLING_MIN=1.01 python3 -I scripts/fn.py peek --tier parked)" = none ] && ok "without the sibling: $RZ done in this phase" || bad "SIBLING_MIN=1.01: $RZ still picked"
  # rule 3: too young -> exit 1, file unchanged; an old phase -> `N+1 auto DATE`, which skips RZ (last result permuter) until it was a gain
  printf '%s manual %s\n' "$PH" "$(date +%F)" > config/parked_phase.txt; cp config/parked_phase.txt "$BASE/pp1"
  python3 -I scripts/fn.py parked-phase auto >/dev/null 2>&1; rc=$?
  [ $rc = 1 ] && cmp -s config/parked_phase.txt "$BASE/pp1" && ok "rule 3: a phase started today: no automatic phase (exit 1)" || bad "rule 3 young phase: exit $rc, $(cat config/parked_phase.txt)"
  printf '%s manual 2000-01-01\n' "$PH" > config/parked_phase.txt
  python3 -I scripts/fn.py parked-phase auto >/dev/null 2>&1 && grep -qx "$((PH + 1)) auto $(date +%F)" config/parked_phase.txt && ok "rule 3: old phase -> phase $((PH + 1)) auto" || bad "rule 3: $(cat config/parked_phase.txt)"
  [ "$(SIBLING_MIN=1.01 python3 -I scripts/fn.py peek --tier parked)" = none ] && ok "auto phase skips $RZ (last attempt: permuter)" || bad "auto phase picked $RZ (last result permuter)"
  sed -i -E "\$s/\tpermuter\$/\tgain/" config/parked_attempts.tsv
  [ "$(SIBLING_MIN=1.01 python3 -I scripts/fn.py peek --tier parked)" = "$(printf '0x%x' "$RZ")" ] && ok "auto phase reopens $RZ (last attempt: gain)" || bad "auto phase: $RZ with a gain not picked"
  git checkout -q -- config/parked_phase.txt config/parked_attempts.tsv
  # pre-flight revives RX and commits it
  printf 'none\n' > "$BASE/actions"
  out=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 COLOR_TIER_MIN=0 MERGE_TIER=0 REOPEN=1 KOFXI_NIGHTLY= T scripts/batch.sh 0 2>&1); rc=$?
  echo "$out" | grep -qi "pre-flight: reopen: revived $RX" && ok "pre-flight revives $RX" || bad "no 'pre-flight: reopen: revived $RX' line (exit $rc)"
  [ "$(python3 -I scripts/fn.py status "$RX")" = parked ] && ok "$RX is parked again" || bad "$RX: $(python3 -I scripts/fn.py status "$RX")"
  git log -1 --format=%s | grep -q "^queue: revive" && ok "revival committed" || bad "last commit: $(git log -1 --format=%s | cut -c1-80)"
  [ -z "$(git status --porcelain)" ] && ok "tree clean after the revival" || { bad "tree dirty:"; dirty; }
else bad "re-eligibility: fewer than two parked rows (one structural, not in the permuter queue) to build the fixture from"; fi; unset SIMILAR_EXTRA

fi  # parked
if tb_group overnight; then
# overnight.sh: each round runs the retry tier first, then the rest of N on the todo rows (one retry row kept, the others parked for the test)
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray build/park_pending.tsv
read -r RROW TROW < <(python3 -I - <<'PY'
L = open('docs/QUEUE.md').read().split('\n'); keep = None; todo = None
for i, l in enumerate(L):
    c = [x.strip() for x in l.split('|')]
    if len(c) > 9 and c[1].isdigit():
        if c[8] == 'retry':
            if keep is None: keep = c[2]
            else: c[8] = 'parked'; L[i] = ' | '.join(c).strip()
        elif c[8] == 'todo' and todo is None: todo = c[2]
if keep is None:   # no retry row in the queue: make the first parked row one
    for i, l in enumerate(L):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 9 and c[1].isdigit() and c[8] == 'parked': c[8] = 'retry'; L[i] = ' | '.join(c).strip(); keep = c[2]; break
open('docs/QUEUE.md', 'w').write('\n'.join(L)); print(keep, todo)
PY
)
if [ -z "$TROW" ]; then bad "retry-first setup: need a retry row and a todo row in the queue"; else
git commit -qam "test: one retry row" ; printf 'none\nnone\n' > "$BASE/actions"; echo "scenario overnight retry-first (retry $RROW, then todo $TROW, N=2)"; rm -f "$BASE/args"
rlim=3; rpct=$(python3 -I scripts/fn.py pct "$RROW"); awk -v p="${rpct:-0}" 'BEGIN{exit !(p+0 >= 95)}' && rlim=6
out=$(STUB_ACTIONS="$BASE/actions" STUB_ARGS="$BASE/args" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 ITEM_TIMEOUT=120 T scripts/overnight.sh 2 2>&1); rc=$?
echo "$out" | grep -E '^\[[0-9]+/[0-9]+\]|round:|exited|stopping' | sed 's/^/    | /' | head -8
[ "$rc" = 0 ] && ok "exit 0" || bad "exit $rc, expected 0"
items=$(echo "$out" | grep -o '^\[[0-9]*/[0-9]*\] 0x[0-9a-f]*' | tr '\n' ' ')
[ "$items" = "[1/2] $RROW [1/1] $TROW " ] && ok "retry row first, then todo with the rest of N" || bad "items run: '$items', expected '[1/2] $RROW [1/1] $TROW'"
check_scale "$RROW" "$out"
echo "$out" | grep -q 'batch.sh --tier retry exited 0' && ok "retry pass ran as its own batch" || bad "no '--tier retry exited 0' line"
[ "$(sed -n 1p "$BASE/args" | grep -o 'attempt limit [0-9]*')" = "attempt limit $rlim" ] && ok "retry row at ${rpct:-none}%: attempt limit $rlim" || bad "retry row at ${rpct:-none}%: $(sed -n 1p "$BASE/args" | grep -o 'attempt limit [0-9]*'), expected $rlim"
[ "$(sed -n 2p "$BASE/args" | grep -o 'attempt limit [0-9]*')" = "attempt limit 6" ] && ok "todo row (Sonnet): attempt limit 6" || bad "todo row: $(sed -n 2p "$BASE/args" | grep -o 'attempt limit [0-9]*')"
fi
# the same retry row at 96%: attempt limit 6 (retry tier, Opus)
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -f "$BASE/args"
python3 -I - "$RROW" <<'PY2'
import sys
L = open('docs/QUEUE.md').read().split('\n'); a = sys.argv[1]
for i, l in enumerate(L):
    c = [x.strip() for x in l.split('|')]
    if len(c) > 9 and c[1].isdigit() and c[8] in ('todo', 'retry') and c[2] != a: c[8] = 'skip'; L[i] = ' | '.join(c).strip()
    elif len(c) > 9 and c[1].isdigit() and c[2] == a: c[8] = 'retry'; L[i] = ' | '.join(c).strip()
open('docs/QUEUE.md', 'w').write('\n'.join(L))
P = [l for l in open('config/queue_pct.tsv') if not (l.split() and l.split()[0] == a)] + ['%s\t96.0\n' % a]; open('config/queue_pct.tsv', 'w').writelines(P)
PY2
git commit -qam "test: retry row at 96%"; printf 'none\n' > "$BASE/actions"; echo "scenario retry row at 96% ($RROW)"
out=$(STUB_ACTIONS="$BASE/actions" STUB_ARGS="$BASE/args" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 ITEM_TIMEOUT=120 KOFXI_NIGHTLY= T scripts/batch.sh --tier retry 1 2>&1)
echo "$out" | grep -q "retry tier: opus first (1), attempt limit 6 (best 96%)" && ok "retry tier line: attempt limit 6 (best 96%)" || bad "retry tier line: $(echo "$out" | grep 'retry tier:')"
grep -q "(attempt limit 6)" "$BASE/args" && ok "retry row at 96%: prompt has attempt limit 6" || bad "retry row at 96%: $(grep -o 'attempt limit [0-9]*' "$BASE/args")"

fi  # overnight
if tb_group auth; then
# sign-in: signed out -> pre-flight refuses (exit 10, no claude -p call); ends within 3 days -> loud warning, runs; an auth error in an item log -> exit 10
RUN_AUTH=out run authout 1 "none" 10
echo "$LAST_OUT" | grep -q 'CLAUDE SIGN-IN: claude is NOT signed in.*Refusing to start (exit 10)' && ok "signed out: loud refusal" || bad "no 'CLAUDE SIGN-IN ... Refusing' line"
[ "$(grep -c . "$BASE/actions")" = 1 ] && ok "no item run" || bad "an item ran while signed out"
RUN_AUTH=soon run authsoon 1 "none" 0
echo "$LAST_OUT" | grep -q '!!!!!! WARNING: the claude sign-in ends in [01]\.[0-9] days' && ok "expiry within 3 days: loud warning" || bad "no expiry WARNING line"
run authok 1 "none" 0
echo "$LAST_OUT" | grep -q 'pre-flight: claude signed in (test)' && ok "signed in: pre-flight line, no warning" || bad "no 'pre-flight: claude signed in' line"
run authfail 2 "authfail none" 10
echo "$LAST_OUT" | grep -q 'CLAUDE SIGN-IN/AUTH FAILURE on 0x[0-9a-f]* (claude exited 1' && ok "auth error in the item log: exit 10, loud line" || bad "no 'AUTH FAILURE' line"
[ "$(grep -c . "$BASE/actions")" = 1 ] && ok "stopped after the failed item" || bad "batch went on after the auth failure"
[ -z "$(git status --porcelain)" ] && ok "tree clean (item recovered)" || { bad "tree dirty after the auth failure"; dirty; }
run limitwarn 1 "limit" 7
echo "$LAST_OUT" | grep -q 'AUTH FAILURE' && bad "usage limit (with the routine sign-in warning) taken for an auth failure" || ok "usage limit with the routine sign-in warning: exit 7, not 10"
fi  # auth
if tb_group overnight; then
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; printf 'authfail\nnone\n' > "$BASE/actions"; echo "scenario overnight auth failure"; t0=$(date +%s)
out=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 ITEM_TIMEOUT=120 T scripts/overnight.sh 2 2>&1); rc=$?
echo "$out" | grep -E 'STOPPING|exited|sleeping' | cut -c1-160 | sed 's/^/    | /' | head -4
[ "$rc" = 10 ] && ok "overnight exit 10" || bad "overnight exit $rc, expected 10"
echo "$out" | grep -q '!!!!!! STOPPING: claude sign-in/auth failure' && ok "overnight: loud stop line" || bad "no overnight STOPPING line"
echo "$out" | grep -q 'sleeping until' && bad "overnight slept on an auth failure" || ok "no sleep, no restart ($(( $(date +%s) - t0 )) s)"

# overnight.sh: todo and retry empty -> falls through to the parked tier with the rest of N
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray build/park_pending.tsv build/parked_inflight.txt build/inflight.txt
python3 -I - <<'PY'
L = open('docs/QUEUE.md').read().split('\n')
for i, l in enumerate(L):
    c = [x.strip() for x in l.split('|')]
    if len(c) > 9 and c[1].isdigit() and c[8] in ('todo', 'retry'): c[8] = 'skip'; L[i] = ' | '.join(c).strip()
open('docs/QUEUE.md', 'w').write('\n'.join(L))
PY
git commit -qam "test: no todo/retry rows"; printf 'none\n' > "$BASE/actions"; PROW=$(python3 -I scripts/fn.py peek --tier parked); echo "scenario overnight parked fall-through (row $PROW, N=1)"
out=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 ITEM_TIMEOUT=120 T scripts/overnight.sh 1 2>&1); rc=$?
echo "$out" | grep -E '^\[[0-9]+/|round:|exited|stopping' | sed 's/^/    | /' | head -5
[ "$rc" = 0 ] && ok "exit 0" || bad "exit $rc, expected 0"
echo "$out" | grep -q 'round: todo and retry empty, parked tier' && ok "fell through to the parked tier" || bad "no parked-tier round line"
echo "$out" | grep -q "^\[1/1\] $PROW" && ok "parked row $PROW run" || bad "parked row not run"

# overnight.sh: a usage limit that resets after the runtime cap -> permuter only until the cap (stub worker), no further Claude calls
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray build/park_pending.tsv "$BASE/fw.log"
chmod +x "$BASE/bin/fakeworker"; printf 'limit\nzero\nzero\n' > "$BASE/actions"; echo "scenario overnight past-cap limit (stub worker, 20 s permuter-only)"; t0=$(date +%s)
out=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 ITEM_TIMEOUT=120 PERMUTE_ONLY_MAX=20 PERMUTE_WORKER="$BASE/bin/fakeworker" T scripts/overnight.sh 3 2>&1); rc=$?
el=$(( $(date +%s) - t0 )); echo "$out" | grep -E 'usage limit|permute-only|stopping' | sed 's/^/    | /' | head -6
[ "$rc" = 0 ] && ok "exit 0 (a normal cap stop, not the 7 of the limit)" || bad "exit $rc, expected 0"
echo "$out" | grep -q 'past the runtime cap: permuter only' && ok "past-cap limit: permuter only, unit not stopped at once" || bad "no 'permuter only' line"
grep -q '^started PERMUTE_ONLY_END=set' "$BASE/fw.log" 2>/dev/null && ok "worker started with the deadline" || bad "stub worker not started"
grep -q '^stopped' "$BASE/fw.log" 2>/dev/null && ok "worker stopped at the cap" || bad "stub worker not stopped"
[ "$(grep -c . "$BASE/actions")" = 2 ] && ok "one Claude call only (none after the limit)" || bad "Claude called $((3 - $(grep -c . "$BASE/actions"))) times"
pgrep -f "$BASE/bin/fakeworker" >/dev/null && bad "stub worker still running" || ok "no worker left running"
fi  # overnight
if tb_group permute; then
# permute_all.sh: a queue line whose function matched since it was queued (src/<unit>.c, no nonmatching/<unit>.c; 0x14AB80 and three
# more from the PR replays, 2026-12-22) is skipped with a summary line, not a gcc -E "setup failed"; PARKED_H=0: exits when the queue is empty
MU=$(ls src/fun_*.c | while read -r f; do b=$(basename "$f" .c); [ -f "nonmatching/$b.c" ] || { echo "$b"; break; }; done)
cp build/permuter_queue.tsv "$BASE/pq.save" 2>/dev/null; printf 'FUN_%s\t%s\n' "${MU#fun_}" "$MU" > build/permuter_queue.tsv
sl0=$(wc -l < build/permuter/summary.txt 2>/dev/null || echo 0)
PARKED_H=0 T scripts/permute_all.sh 0.01 1 >/dev/null 2>&1; rc=$?
new_=$(tail -n +$((sl0 + 1)) build/permuter/summary.txt 2>/dev/null)
[ "$rc" = 0 ] && echo "$new_" | grep -q "FUN_${MU#fun_} skipped: already matched" && ! echo "$new_" | grep -q 'setup failed' && [ ! -s build/permuter_queue.tsv ] \
  && ok "permute_all.sh skips a queue line for a matched function ($MU)" || bad "permute_all.sh on a matched queue line: exit $rc, summary: $(echo "$new_" | tail -1 | cut -c1-160)"
if [ -f "$BASE/pq.save" ]; then mv "$BASE/pq.save" build/permuter_queue.tsv; else : > build/permuter_queue.tsv; fi
# make status (progress.py --ro) during a permuter-only phase: not just 'no batch running' (2026-12-22); a worker named
# scripts/permute_all.sh (a copy of the stub worker) so progress.py recognises it, its deadline from the worker's environment
mkdir -p "$BASE/pw/scripts"; cp "$BASE/bin/fakeworker" "$BASE/pw/scripts/permute_all.sh"; chmod +x "$BASE/pw/scripts/permute_all.sh"; rm -f "$BASE/fw.log"
COLOR_TIER_MIN=0 PERMUTE_WORKER="$BASE/pw/scripts/permute_all.sh" scripts/permute_only.sh 6 >/dev/null 2>&1 & PO=$!; sleep 3
st=$(python3 -I scripts/progress.py --ro 2>&1 | tail -2 | head -1); wait "$PO"
st2=$(python3 -I scripts/progress.py --ro 2>&1 | tail -1)
echo "$st" | grep -q 'permuter-only phase is active: .*permute_only.sh pid [0-9]* until [0-9-]* [0-9:]*; 1 worker' && [ "$st2" = "no batch running" ] \
  && ok "status reports the permuter-only phase (deadline, workers), then 'no batch running'" || bad "status during permute-only: '$st' / after: '$st2'"
# permute_only.sh on its own (what the kofxi-permute unit runs) and the permute-start argument check
rm -f "$BASE/fw.log"; PERMUTE_WORKER="$BASE/bin/fakeworker" T scripts/permute_only.sh 5 >/dev/null 2>&1; rc=$?
[ "$rc" = 0 ] && grep -q '^stopped' "$BASE/fw.log" 2>/dev/null && ok "permute_only.sh runs the worker and stops it after 5 s" || bad "permute_only.sh: exit $rc, worker log: $(cat "$BASE/fw.log" 2>/dev/null)"
T scripts/nightly.sh permute-start 0 >/dev/null 2>&1; [ $? = 2 ] && ok "permute-start rejects HOURS=0 (no unit started)" || bad "permute-start accepted HOURS=0"
grep -q '^started .* args=2 3$' "$BASE/fw.log" 2>/dev/null && [ "$(grep -c '^started' "$BASE/fw.log")" = 1 ] && ok "default PERM_JOBS=3: one worker at -j3" || bad "default: worker starts $(grep '^started' "$BASE/fw.log" | tr '\n' ';')"
mkdir -p "$BASE/ct"; printf '#!/bin/sh\necho "stub $*" >> %s/ct/calls\nexit ${STUB_RC:-0}\n' "$BASE" > "$BASE/ct/stub.sh"; chmod +x "$BASE/ct/stub.sh"; rm -f "$BASE/ct/calls" "$BASE/fw.log"
pout=$(COLOR_TIER_MIN=1 COLORTIER="$BASE/ct/stub.sh" PERMUTE_WORKER="$BASE/bin/fakeworker" T scripts/permute_only.sh 3 2>&1); rc=$?
[ "$rc" = 0 ] && grep -q '^stub --max-min 1' "$BASE/ct/calls" 2>/dev/null && grep -q '^stopped' "$BASE/fw.log" 2>/dev/null && ok "permute_only.sh runs the colouring tier, then the worker" || bad "permute_only.sh colouring tier: exit $rc, calls: $(cat "$BASE/ct/calls" 2>/dev/null)"
rm -f "$BASE/fw.log"; STUB_RC=3 COLOR_TIER_MIN=1 COLORTIER="$BASE/ct/stub.sh" PERMUTE_WORKER="$BASE/bin/fakeworker" T scripts/permute_only.sh 3 >/dev/null 2>&1; rc=$?
[ "$rc" = 3 ] && [ ! -s "$BASE/fw.log" ] && ok "colouring tier exit 3: permute_only.sh stops before the worker" || bad "colouring tier exit 3: permute_only.sh exit $rc"
rm -f "$BASE/fw.log"; PERM_JOBS=12 PERMUTE_WORKER="$BASE/bin/fakeworker" T scripts/permute_only.sh 5 >/dev/null 2>&1; rc=$?
[ "$rc" = 0 ] && [ "$(grep -c '^started .* args=2 4$' "$BASE/fw.log" 2>/dev/null)" = 3 ] && ok "PERM_JOBS=12: three workers at -j4" || bad "PERM_JOBS=12: exit $rc, starts: $(grep '^started' "$BASE/fw.log" 2>/dev/null | tr '\n' ';')"
[ "$(grep -c '^stopped' "$BASE/fw.log" 2>/dev/null)" = 3 ] && ! pgrep -f "$BASE/bin/fakeworker" >/dev/null && ok "all three stopped at the deadline" || bad "workers stopped: $(grep -c '^stopped' "$BASE/fw.log" 2>/dev/null) of 3"
T scripts/nightly.sh permute-start 1 0 >/dev/null 2>&1; [ $? = 2 ] && ok "permute-start rejects JOBS=0 (no unit started)" || bad "permute-start accepted JOBS=0"
# two workers never take the same parked row: a row claimed by a live worker (build/permuter/inflight/NAME = its PID) is skipped
PP1=$(PERM_MIN=95 python3 -I scripts/parked_perm.py | cut -d' ' -f1)
if [ -n "$PP1" ]; then
  mkdir -p build/permuter/inflight; sleep 300 & SPID=$!; echo $SPID > "build/permuter/inflight/$PP1"
  PP2=$(PERM_MIN=95 python3 -I scripts/parked_perm.py | cut -d' ' -f1); kill $SPID 2>/dev/null; wait $SPID 2>/dev/null
  PP3=$(PERM_MIN=95 python3 -I scripts/parked_perm.py | cut -d' ' -f1); rm -f "build/permuter/inflight/$PP1"
  [ "$PP2" != "$PP1" ] && ok "parked_perm skips $PP1 while another worker has claimed it (picks ${PP2:-none})" || bad "parked_perm picked the claimed $PP1"
  [ "$PP3" = "$PP1" ] && ok "a stale claim (dead PID) does not block $PP1" || bad "stale claim: picked ${PP3:-none}, not $PP1"
else bad "parked_perm: no candidate to test the claim with"; fi
fi  # permute
if tb_group guards; then
# test-batch's own guards, on the worktree's copy with the TB_LOCKTEST hook (outer run only): PID lock (live, dead, reused PID), permuter pause,
# session kill. Fake processes named like the real ones, cwd = the worktree.
echo "scenario guards (test-batch lock, permuter pause, session kill)"; LKW=build/test-batch.lock; mkdir -p build/test-batch; rm -f build/permuter/pauses.tsv
bash -c 'sleep 300; :' scripts/test-batch.sh & LP=$!; sleep 0.3; echo $LP > $LKW
out=$(env -u TB_INNER TB_LOCKTEST=1 scripts/test-batch.sh 2>&1); rc=$?
[ $rc = 9 ] && echo "$out" | grep -q "another test-batch.sh is running (pid $LP)" && ok "live lock: refused (exit 9)" || bad "live lock: exit $rc: $out"
kill $LP 2>/dev/null; wait $LP 2>/dev/null
out=$(env -u TB_INNER TB_LOCKTEST=1 scripts/test-batch.sh 2>&1); rc=$?
[ $rc = 0 ] && echo "$out" | grep -q "stale build/test-batch.lock (pid $LP: gone" && [ ! -e $LKW ] && ok "dead PID: stale lock removed with a line, run went ahead, lock released" || bad "dead PID lock: exit $rc: $(echo "$out" | head -3)"
sleep 300 & LP=$!; echo $LP > $LKW
out=$(env -u TB_INNER TB_LOCKTEST=1 scripts/test-batch.sh 2>&1); rc=$?; kill $LP 2>/dev/null; wait $LP 2>/dev/null
[ $rc = 0 ] && echo "$out" | grep -q "stale build/test-batch.lock (pid $LP" && ok "PID alive but not a test-batch.sh (reused): stale" || bad "reused PID lock: exit $rc: $(echo "$out" | head -3)"
mkdir -p "$BASE/fakeperm/scripts"; printf 'sleep 300\n' > "$BASE/fakeperm/scripts/permute_all.sh"   # cmdline bash .../scripts/permute_all.sh, cwd the worktree
bash "$BASE/fakeperm/scripts/permute_all.sh" & FW=$!; sleep 0.3
bash -c 'sleep 300; : scripts/permute_all.sh' & NW=$!   # only mentions the script: never paused
out=$(env -u TB_INNER TB_LOCKTEST=1 scripts/test-batch.sh 2>&1); rc=$?
echo "$out" | grep -q "state $FW T" && ok "permuter worker paused (SIGSTOP) during the run" || bad "worker not stopped during the run: $(echo "$out" | grep -E 'state|WARN' | tr '\n' ';')"
echo "$out" | grep -q "state $NW " && bad "a shell that only mentions permute_all.sh was paused" || ok "a shell that only mentions permute_all.sh is left alone"
[ "$(awk '{print $3}' /proc/$FW/stat 2>/dev/null)" != T ] && echo "$out" | grep -q 'permuter workers resumed' && ok "worker resumed at exit" || bad "worker state after the run: $(awk '{print $3}' /proc/$FW/stat 2>/dev/null)"
[ "$(grep -c . build/permuter/pauses.tsv 2>/dev/null)" = 1 ] && ok "pause logged in build/permuter/pauses.tsv" || bad "pauses.tsv: $(cat build/permuter/pauses.tsv 2>/dev/null)"
op=$(echo "$out" | grep -o 'orphan [0-9]*' | cut -d' ' -f2)
[ -n "$op" ] && ! kill -0 "$op" 2>/dev/null && ! pgrep -f tb-orphan >/dev/null && ok "a process the run left in its own group was killed at exit" || bad "leftover ${op:-?} still running"
out=$(env -u TB_INNER TB_PERMUTER=refuse TB_LOCKTEST=1 scripts/test-batch.sh 2>&1); rc=$?
[ $rc = 9 ] && echo "$out" | grep -q 'refusing' && [ ! -e $LKW ] && ok "TB_PERMUTER=refuse: exit 9, no lock left" || bad "TB_PERMUTER=refuse: exit $rc: $out"
pkill -P $FW 2>/dev/null; pkill -P $NW 2>/dev/null; pkill -P $LP 2>/dev/null; kill $FW $NW 2>/dev/null; wait $FW $NW 2>/dev/null; pkill -f tb-orphan 2>/dev/null
# quick mode's change -> groups map (scripts/tb_groups.py), on throwaway commits in the worktree
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp
tbg() { python3 -I scripts/tb_groups.py --base HEAD~1 2>/dev/null; }
echo '- test line' >> docs/LOG.md; git commit -qam "test: docs only"
[ "$(tbg)" = none ] && ok "tb_groups: docs-only change -> none" || bad "tb_groups docs-only: $(tbg)"
out=$(env -u TB_INNER TB_QUICK_LIGHT=1 scripts/test-batch.sh --base=HEAD~1 2>&1); rc=$?
[ $rc = 0 ] && echo "$out" | grep -q 'no scenario needed' && ok "quick run with nothing to test: exit 0 at once" || bad "quick none: exit $rc: $(echo "$out" | tail -2)"
sed -i '/^if tb_group naming; then$/a # test: a line inside the naming block' scripts/test-batch.sh; git commit -qam "test: naming block"
[ "$(tbg)" = naming ] && ok "tb_groups: test-batch.sh hunk inside the naming block -> naming" || bad "tb_groups naming hunk: $(tbg)"
echo '# test' >> scripts/hwfloat/compare.py; git commit -qam "test: hwfloat"
[ "$(tbg)" = none ] && grep -qx hwfloat build/test-batch/selfchecks && ok "tb_groups: scripts/hwfloat/ -> no scenario, hwfloat self-check" || bad "tb_groups hwfloat: $(tbg), selfchecks: $(cat build/test-batch/selfchecks 2>/dev/null)"
echo '# test' >> scripts/overnight.sh; git commit -qam "test: overnight"
[ "$(tbg)" = overnight ] && ok "tb_groups: scripts/overnight.sh -> overnight" || bad "tb_groups overnight: $(tbg)"
sed -i '2a # test: shared header line' scripts/test-batch.sh; git commit -qam "test: shared"
[ "$(tbg)" = all ] && ok "tb_groups: shared test-batch.sh code -> all" || bad "tb_groups shared: $(tbg)"
echo '# test' > scripts/tb_newtool.sh; git add scripts/tb_newtool.sh; git commit -qm "test: new tool"
[ "$(tbg)" = all ] && ok "tb_groups: a script not in the map -> all" || bad "tb_groups unknown: $(tbg)"
out=$(env -u TB_INNER scripts/test-batch.sh --only=bogus 2>&1); [ $? = 2 ] && ok "--only with an unknown group: exit 2" || bad "--only=bogus accepted"
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp
# batch.sh: a stale build/batch.lock (dead PID) is removed with a line and the batch runs
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray build/park_pending.tsv
sleep 1 & DP=$!; wait $DP; echo "$DP 20000101-000000" > build/batch.lock
out=$(PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 KOFXI_NIGHTLY= T scripts/batch.sh 0 2>&1); rc=$?
[ $rc != 9 ] && echo "$out" | grep -q "stale build/batch.lock ($DP " && ok "batch.sh: stale batch.lock removed with a line, batch ran" || bad "batch.sh stale lock: exit $rc: $(echo "$out" | grep -iE 'lock|refus' | head -2)"
# .gitignore guard (scripts/ignoreguard.sh): OK on the repo's file; with build/ no longer ignored, pre-flight refuses (exit 3) and the
# pre-commit hook aborts a commit
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray
scripts/ignoreguard.sh >/dev/null 2>&1 && ok "ignoreguard: OK on the repo's .gitignore" || bad "ignoreguard fails on the unchanged .gitignore"
sed -i '/^build\/$/d' .gitignore; git commit -q --no-verify -am "test: build/ no longer ignored"
out=$(PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 KOFXI_NIGHTLY= T scripts/batch.sh 1 2>&1); rc=$?
[ $rc = 3 ] && echo "$out" | grep -q "NO LONGER IGNORES build/" && echo "$out" | grep -q "NOT ignored.*build/x" && ok "pre-flight: broken .gitignore refused loudly (exit 3)" || bad "broken .gitignore: batch.sh exit $rc: $(echo "$out" | tail -2)"
echo '- test' >> docs/LOG.md; git add docs/LOG.md
git commit -qm "test: commit with a broken .gitignore" >/dev/null 2>&1 && bad "pre-commit hook let a commit through with build/ not ignored" || ok "pre-commit hook: commit aborted (.gitignore guard)"
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp
# turn guard (scripts/turnguard.py, 2026-12-22): batch.sh gives the agent KOFXI_ITEM (the stub records it); the PreToolUse hook is in
# .claude/settings.json; the guard denies a non-closing tool call once more than TURNGUARD_MAX calls passed without a better fn.py check,
# always allows the closing commands, allows TURNGUARD_CHECKS more checks, resets on a gain, and does nothing outside a batch item
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -f "$BASE/actions.item"
run turnguard-env 1 "none" 0
[ -s "$BASE/actions.item" ] && grep -qE '^0x[0-9a-f]+$' "$BASE/actions.item" && ok "batch.sh passes KOFXI_ITEM to the agent ($(cat "$BASE/actions.item"))" || bad "agent saw KOFXI_ITEM='$(cat "$BASE/actions.item" 2>/dev/null)'"
python3 -I -c 'import json,sys; h=json.load(open(".claude/settings.json"))["hooks"]["PreToolUse"]; sys.exit(0 if any("turnguard.py pre" in x["command"] for e in h for x in e["hooks"]) else 1)' && ok "PreToolUse hook registered in .claude/settings.json" || bad "no turnguard PreToolUse hook in .claude/settings.json"
rm -rf build/turnguard; tg() { printf '{"tool_name":"%s","tool_input":{"command":"%s"}}' "$1" "$2" | KOFXI_ITEM=0x1 TURNGUARD_MAX=5 TURNGUARD_CHECKS=1 python3 -I scripts/turnguard.py pre; }
o=""; for i in 1 2 3; do o+=$(tg Bash "grep -n x y"); done; mkdir -p build/turnguard; printf 'u\t80.00\t0\n' >> build/turnguard/progress.tsv
for i in 1 2 3 4 5 6; do o+=$(tg Bash "grep -n x y"); done
[ -z "$o" ] && ok "turn guard: 5 calls after a gain allowed" || bad "turn guard denied early: $o"
tg Bash "python3 -I scripts/fn.py explain 0x1" | grep -q '"permissionDecision": "deny"' && ok "turn guard: denies explain past the limit" || bad "turn guard let explain through past the limit"
[ -z "$(tg Bash "python3 -I scripts/fn.py fail fun_1 best" ; tg Edit ""; tg Bash "git commit -m x")" ] && ok "turn guard: fn.py fail, Edit and git commit still allowed" || bad "turn guard blocked a closing command"
[ -z "$(tg Bash "python3 -I scripts/fn.py check fun_1")" ] && tg Bash "python3 -I scripts/fn.py check fun_1" | grep -q deny && ok "turn guard: one more check allowed, the next denied" || bad "turn guard: check allowance wrong"
printf 'u\t85.00\t0\n' >> build/turnguard/progress.tsv; [ -z "$(tg Bash "grep -n x y")" ] && ok "turn guard: a better check lifts the stop" || bad "turn guard still denies after a gain"
[ -z "$(printf '{"tool_name":"Bash","tool_input":{"command":"grep"}}' | KOFXI_ITEM= TURNGUARD_MAX=0 python3 -I scripts/turnguard.py pre)" ] && ok "turn guard: inactive without KOFXI_ITEM" || bad "turn guard active outside a batch item"
rm -rf build/turnguard build/turnguard_stops.tsv
# commit guard (scripts/commitguard.py, 2026-12-25): during a batch item a git commit that includes build inputs (src/, include/, calib/,
# the build config) needs a passing make verify (which calls `commitguard.py mark`) on exactly the current inputs; docs-only commits and
# calls outside a batch item are never touched
cg() { python3 -c 'import json,sys; print(json.dumps({"tool_name":"Bash","tool_input":{"command":sys.argv[1]}}))' "$1" | KOFXI_ITEM=0x1 python3 -I scripts/commitguard.py pre; }
python3 -I -c 'import json,sys; h=json.load(open(".claude/settings.json"))["hooks"]["PreToolUse"]; sys.exit(0 if any("commitguard.py pre" in x["command"] for e in h for x in e["hooks"]) else 1)' && grep -q 'commitguard.py mark' Makefile && ok "commit guard: hook registered, make verify marks" || bad "commit guard: hook or the make verify mark missing"
cgf=$(ls src/fun_*.c | head -1); rm -rf build/turnguard build/commitguard_denials.tsv
echo '/* cg */' >> "$cgf"
cg "git add $cgf && git commit -m 'match: x'" | grep -q '"permissionDecision": "deny"' && ok "commit guard: an unverified src/ commit refused" || bad "commit guard let an unverified src/ commit through"
[ -z "$(cg "git add docs/LOG.md && git commit -m docs")" ] && ok "commit guard: a docs-only commit allowed" || bad "commit guard refused a docs-only commit"
KOFXI_ITEM=0x1 python3 -I scripts/commitguard.py mark
[ -z "$(cg "git add $cgf && git commit -m 'match: x'")" ] && ok "commit guard: allowed after a verify mark" || bad "commit guard refused a verified commit"
echo '/* cg2 */' >> "$cgf"
cg "git commit -am 'match: x'" | grep -q deny && ok "commit guard: an edit after the verify refused (-am)" || bad "commit guard missed an edit after the verify"
[ -z "$(python3 -c 'import json; print(json.dumps({"tool_name":"Bash","tool_input":{"command":"git commit -am x"}}))' | KOFXI_ITEM= python3 -I scripts/commitguard.py pre)" ] && ok "commit guard: inactive without KOFXI_ITEM" || bad "commit guard active outside a batch item"
git checkout -q -- "$cgf"; rm -rf build/turnguard build/commitguard_denials.tsv
# fn.py info: no m2c draft for a row with a nonmatching/ attempt (the draft is the largest part of its output; the attempt is the start)
a=$(ls nonmatching/fun_*.c | head -1 | sed -E 's/.*fun_0*([0-9a-f]+)\.c/0x\1/'); i=$(python3 -I scripts/fn.py info "$a" 2>&1)
echo "$i" | grep -q 'm2c draft skipped: an attempt exists' && ! echo "$i" | grep -q -- '--- m2c draft (a starting' && ok "fn.py info $a: m2c draft skipped (attempt exists)" || bad "fn.py info $a still prints the m2c draft"
[ -z "$(git status --porcelain)" ] && ok "tree clean after the turn guard checks" || { bad "tree dirty"; dirty; }
fi  # guards
if tb_group permute; then
# parked turns: every first turn before any second turn; a second turn only for a row whose one record is a `turn 1` that improved (base > best > 0)
mapfile -t PC < <(PERM_MIN=95 python3 -I scripts/parked_perm.py --list | cut -f1 | head -4)
if [ ${#PC[@]} = 4 ]; then
  PT=build/permuter/parked_tried.tsv; mkdir -p build/permuter; rm -f "$BASE/pt.bak"; [ -f $PT ] && cp $PT "$BASE/pt.bak"
  D=$(date +%F)   # records dated today: no PERM-region commit is newer than them (regions turns, parked_perm.py)
  { printf '%s\t%s\tbest 40 (0.5h)\tbase 100\tturn 1\n' "${PC[0]}" "$D"     # improved: due a second turn
    printf '%s\t%s\tbest 100 (0.5h)\tbase 100\tturn 1\n' "${PC[1]}" "$D"    # no gain: done
    printf '%s\t%s\tbest 40 (3h)\n' "${PC[2]}" "$D"                         # before turns (3 h run): done
    printf '%s\t%s\tbest 40 (0.5h)\tbase 100\tturn 1\n%s\t%s\tbest 30 (2h)\tbase 40\tturn 2\n' "${PC[3]}" "$D" "${PC[3]}" "$D"; } >> $PT
  L=$(PERM_MIN=95 PARKED_H2=2 python3 -I scripts/parked_perm.py --list)
  [ "$(echo "$L" | grep 'turn 2' | cut -f1)" = "${PC[0]}" ] && ok "second turn due for ${PC[0]} only (improved 100 -> 40)" || bad "second-turn rows: $(echo "$L" | grep 'turn 2' | cut -f1 | tr '\n' ' ')"
  [ "$(echo "$L" | tail -1 | cut -f1)" = "${PC[0]}" ] && ok "second turns after every first turn" || bad "last candidate $(echo "$L" | tail -1 | cut -f1), not ${PC[0]}"
  for i in 1 2 3; do echo "$L" | grep -q "^${PC[$i]}	" && bad "${PC[$i]} listed again" || ok "${PC[$i]} not run again (record $i)"; done
  PERM_MIN=95 PARKED_H2=0 python3 -I scripts/parked_perm.py --list | grep -q 'turn 2' && bad "PARKED_H2=0 still lists second turns" || ok "PARKED_H2=0: no second turns"
  if [ -f "$BASE/pt.bak" ]; then mv "$BASE/pt.bak" $PT; else rm -f $PT; fi
else bad "parked turns: fewer than 4 parked_perm candidates"; fi
# a finished queue run (build/permuter/runs.tsv, tier queue) is a row's first turn (0x18E400/0x330970, 2026-12-23): improved -> second turn,
# no gain or no score -> done; a row still in build/permuter_queue.tsv is no parked candidate; a pick prints NAME UNIT SEED|- TURN
mapfile -t PC < <(PERM_MIN=95 python3 -I scripts/parked_perm.py --list | grep -v 'turn 2' | cut -f1 | head -3)
if [ ${#PC[@]} = 3 ]; then
  RT=build/permuter/runs.tsv; rm -f "$BASE/rt.bak" "$BASE/pq.bak"; [ -f $RT ] && cp $RT "$BASE/rt.bak"; cp build/permuter_queue.tsv "$BASE/pq.bak" 2>/dev/null
  [ -s $RT ] || printf 'start\tend\tsecs\tname\ttier\tturn\thours\tjobs\tbase\tbest\n' > $RT
  # runs dated now (as the parked-turn records above): a PERM-region commit newer than a row's latest run gives it one more turn
  # (parked_perm.py regions), so a fixed past date made a row with PERM regions come back (0x330970 on 2026-12-27)
  QS=$(date -d '-2 hours' '+%F %T'); QE=$(date '+%F %T')
  q() { printf '%s\t%s\t7200\tFUN_%08x\tqueue\t-\t2\t3\t%s\t%s\n' "$QS" "$QE" "$1" "$2" "$3"; }
  { q "${PC[0]}" 245 10; q "${PC[1]}" 100 none; } >> $RT
  printf 'FUN_%08x\tfun_%08x\n' "${PC[2]}" "${PC[2]}" >> build/permuter_queue.tsv
  L=$(PERM_MIN=95 PARKED_H2=2 python3 -I scripts/parked_perm.py --list)
  echo "$L" | grep "^${PC[0]}	" | grep -q 'turn 2 (turn 1: base 245, best 10 (2h, queue))' && ok "queue run 245 -> 10 is ${PC[0]}'s first turn: second turn due" || bad "queue run as first turn: $(echo "$L" | grep "^${PC[0]}	" | cut -c1-120)"
  echo "$L" | grep -q "^${PC[1]}	" && bad "${PC[1]} (queue run, no score) listed again" || ok "${PC[1]}: a queue run without a score counts as done"
  echo "$L" | grep -q "^${PC[2]}	" && bad "${PC[2]} listed while still in the queue" || ok "${PC[2]}: no parked candidate while it is in the queue"
  set -- $(PERM_MIN=95 PARKED_H2=2 python3 -I scripts/parked_perm.py)
  [ $# = 4 ] && { [ "$4" = 1 ] || [ "$4" = 2 ]; } && ok "a pick prints NAME UNIT SEED TURN ($1 ... turn $4)" || bad "pick output: $*"
  rm -rf build/permuter_seeds
  if [ -f "$BASE/rt.bak" ]; then mv "$BASE/rt.bak" $RT; else rm -f $RT; fi
  if [ -f "$BASE/pq.bak" ]; then mv "$BASE/pq.bak" build/permuter_queue.tsv; else : > build/permuter_queue.tsv; fi
else bad "queue-run turns: fewer than 3 parked_perm candidates"; fi
# PARK_EVERY=2: after two queue items the worker takes one parked item before the third (2026-12-23: the queue never emptied from 12-16 on and
# the parked tier had no turn for 12 days); queue lines for matched functions are instant, the parked item gets PARKED_H 0.001 h
mapfile -t MUS < <(ls src/fun_*.c | while read -r f; do b=$(basename "$f" .c); [ -f "nonmatching/$b.c" ] || echo "$b"; done | head -3)
cp build/permuter_queue.tsv "$BASE/pq.save" 2>/dev/null; for m in "${MUS[@]}"; do printf 'FUN_%s\t%s\n' "${m#fun_}" "$m"; done > build/permuter_queue.tsv
PT=build/permuter/parked_tried.tsv; rm -f "$BASE/pt.bak"; [ -f $PT ] && cp $PT "$BASE/pt.bak"
sl0=$(wc -l < build/permuter/summary.txt 2>/dev/null || echo 0)
PERMUTE_ONLY_END=$(( $(date +%s) + 25 )) PARK_EVERY=2 PARKED_H=0.001 PARKED_H2=0 PERM_MIN=95 T scripts/permute_all.sh 0.01 1 >/dev/null 2>&1; rc=$?
new_=$(tail -n +$((sl0 + 1)) build/permuter/summary.txt 2>/dev/null | cut -d' ' -f3-)
order=$(echo "$new_" | sed -E 's/^(FUN_[0-9a-f]+) skipped.*/Q/; s/^(FUN_[0-9a-f]+) (done|setup failed).*between queue items.*/P/; t; s/^FUN_[0-9a-f]+ .*/x/' | head -4 | tr -d '\n')
[ "${order:0:4}" = QQPQ ] && ok "PARK_EVERY=2: queue, queue, parked, queue ($order)" || bad "PARK_EVERY=2 order: $order (rc $rc; $(echo "$new_" | head -4 | cut -c1-80 | tr '\n' '|'))"
if [ -f "$BASE/pq.save" ]; then mv "$BASE/pq.save" build/permuter_queue.tsv; else : > build/permuter_queue.tsv; fi
if [ -f "$BASE/pt.bak" ]; then mv "$BASE/pt.bak" $PT; else rm -f $PT; fi
fi  # permute
if tb_group overnight; then
# overnight.sh: every tier empty (config/nightly_tiers.tsv; the parked one: an `only` order file listing no row)
# with time left on the cap -> permuter only until the cap (stub worker), no Claude call, exit 0
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray build/park_pending.tsv "$BASE/fw.log"
# every tier of config/nightly_tiers.tsv (the list overnight.sh's all_empty reads) emptied by its own `empty` command: no tier named here
TL=config/nightly_tiers.tsv; tiers=$(grep -v '^#' $TL | cut -f1 | sort | paste -sd' ')
bt=$(sed -n 's/.*usage: scripts\/batch.sh --tier \([a-z|]*\) N.*/\1/p' scripts/batch.sh | head -1 | tr '|' '\n' | sort | paste -sd' ')
[ -n "$bt" ] && [ "$bt" = "$tiers" ] && ok "tier list: $TL has every tier batch.sh --tier accepts ($tiers)" || bad "tier list: $TL has '$tiers', batch.sh --tier accepts '$bt'"
ebad=; while IFS=$'\t' read -r t pk cap em; do case $t in ''|'#'*) continue;; esac; eval "$em" </dev/null || ebad="$ebad $t"; done < $TL
[ -z "$ebad" ] || bad "tier list: empty command failed for:$ebad"
git add -u; nf=$(git ls-files -o --exclude-standard -- config docs); [ -n "$nf" ] && git add -- $nf; git commit -qm "test: every tier of $TL emptied (its empty command)"
printf 'zero\nzero\n' > "$BASE/actions"; echo "scenario overnight all tiers empty (stub worker, 20 s permuter-only)"; t0=$(date +%s)
EMP=; while IFS=$'\t' read -r t pk cap em; do case $t in ''|'#'*) continue;; esac; v=$(eval "$pk" </dev/null); [ "$v" = none ] || EMP="$EMP $t=$v"; done < $TL
[ -z "$EMP" ] && ok "all-empty setup: every tier's peek is none ($tiers)" || bad "all-empty setup: not empty:$EMP"
PPH0=$(cat config/parked_phase.txt)
out=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 ITEM_TIMEOUT=120 PERMUTE_ONLY_MAX=20 PERMUTE_WORKER="$BASE/bin/fakeworker" PARKED_PHASE_DAYS=0 T scripts/overnight.sh 3 2>&1); rc=$?
# rule 3 with PARKED_PHASE_DAYS=0: an automatic phase is tried once, opens no row (the `only` order file lists none) and is put back
echo "$out" | grep -q 'automatic parked phase: no row would be reopened' && [ "$(cat config/parked_phase.txt)" = "$PPH0" ] && [ -z "$(git status --porcelain -- config/parked_phase.txt)" ] \
  && ok "automatic phase tried, no row to reopen: phase file put back" || bad "automatic phase: $(echo "$out" | grep -i 'automatic parked phase' | head -1 | cut -c1-120); phase file '$(cat config/parked_phase.txt)'"
el=$(( $(date +%s) - t0 )); echo "$out" | grep -E 'every tier|permuter only|stopping' | sed 's/^/    | /' | cut -c1-200 | head -4
[ "$rc" = 0 ] && ok "exit 0" || bad "exit $rc, expected 0"
echo "$out" | grep -q 'every tier empty .* with time left on the cap: permuter only' && ok "all tiers empty: permuter only instead of stopping" || bad "no 'every tier empty ... permuter only' line"
echo "$out" | grep -q 'stopping: exit 0' && bad "stopped at exit 0 without the permuter-only time" || ok "no plain exit-0 stop"
grep -q '^started PERMUTE_ONLY_END=set' "$BASE/fw.log" 2>/dev/null && ok "worker started with the deadline" || bad "stub worker not started"
grep -q '^stopped' "$BASE/fw.log" 2>/dev/null && ok "worker stopped at the cap (${el} s)" || bad "stub worker not stopped"
[ "$(grep -c . "$BASE/actions")" = 2 ] && ok "no Claude call" || bad "Claude called $((2 - $(grep -c . "$BASE/actions"))) times"
pgrep -f "$BASE/bin/fakeworker" >/dev/null && bad "stub worker still running" || ok "no worker left running"

fi  # overnight
if tb_group naming; then
# naming tier (batch.sh --tier naming): the stub writes one valid and one bad proposal for the first todo bundle -> batch.sh applies it (fn.py
# rename, make split + verify, one commit "naming: bundle ..."), the bundle is done, tree clean; an agent that edits a tracked file stops the batch (exit 4)
# the fixture bundle `ntest` (scripts/tb_pick.py namingbundle: four functions with a body and a trivial one, picked by property), first
# in config/naming_bundles.tsv as todo and committed in the worktree only: the scenarios no longer take the next live bundle, whose
# contents the nightly's progress changes (user, 2026-12-31; a bundle starting with a trivial function let a Stub test pass by chance)
naming_fixture() {
  NBA=$(python3 -I scripts/tb_pick.py namingbundle | cut -f1) || { bad "naming fixture: $(python3 -I scripts/tb_pick.py namingbundle 2>&1 >/dev/null)"; NB=none; return 1; }
  python3 -I - "$NBA" <<'PY3'
import sys; sys.path.insert(0, 'scripts'); sys.argv[0] = 'x'
import naming as NM
B = [b for b in NM.bundles_read() if b['id'] != 'ntest']
NM.bundles_write([dict(id='ntest', subsystem='test', status='todo', renames='0', addrs=sys.argv[1])] + B)
PY3
  git add config/naming_bundles.tsv; git commit -qm "test: naming fixture bundle ntest" >/dev/null
  NB=$(python3 -I scripts/naming.py peek); [ "$NB" = ntest ] || bad "naming fixture: peek gives $NB, not ntest"
}
run_naming() {   # run_naming NAME N "actions" EXPECTED_EXIT
  local name=$1 n=$2 acts=$3 want=$4 rc
  git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray; : > "$BASE/actions"; for a in $acts; do echo "$a" >> "$BASE/actions"; done
  make -s split >/dev/null 2>&1   # a previous naming scenario re-split build/ with its rename; the reset does not touch build/
  naming_fixture; echo "scenario $name (naming tier, N=$n, bundle $NB, actions: $acts)"
  if [ "$name" = naming ]; then   # the bundle's functions on the native-fight list: a rename must rewrite it (2027-01-01: stale names failed native-fight)
    python3 -I - "$NBA" <<'PY3' >> config/native_fightpath.txt
import re, sys
S = {int(m.group(2), 16): m.group(1) for m in (re.match(r'(\w+) = 0x([0-9A-Fa-f]+);', l) for l in open('config/symbol_addrs.txt')) if m}
for a in sys.argv[1].split(','):   # tb_pick.py gives bare hex (1300e0,13a500,...): no 0x prefix
    if a.strip(): print(S.get(int(a, 16), 'FUN_%08x' % int(a, 16)))
PY3
    git add config/native_fightpath.txt; git commit -qm "test: naming fixture functions on the native-fight list" >/dev/null \
      || bad "naming fixture: nothing added to config/native_fightpath.txt (bundle addresses: $NBA)"
  fi
  LAST_OUT=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 ITEM_TIMEOUT=120 KOFXI_NIGHTLY= T scripts/batch.sh --tier naming "$n" 2>&1); rc=$?
  echo "$LAST_OUT" | sed 's/^/    | /' | grep -E 'naming|stopped|dirty' | cut -c1-200 | head -8
  [ "$rc" = "$want" ] && ok "exit $rc" || bad "exit $rc, expected $want"
}
run_naming naming 1 "naming" 0
git log -1 --format=%s | grep -q "^naming: .* (bundle $NB, .*): 1 renamed, 4 rejected, 1 skipped" && ok "naming commit: 1 renamed, 4 rejected (no evidence, bad style, Alt, wrong caller), 1 skipped" || bad "naming commit: $(git log -1 --format=%s)"
grep -q 'test_noEvidence: no evidence column' build/naming/$NB.result.txt && ok "a proposal without evidence rejected" || bad "no-evidence proposal not rejected: $(grep noEvidence build/naming/$NB.result.txt)"
grep -q 'test_wrongCaller: caller:tb_noSuchFunction is not a caller' build/naming/$NB.result.txt && ok "a caller: evidence naming a non-caller rejected" || bad "wrong caller not rejected: $(grep wrongCaller build/naming/$NB.result.txt)"
grep -q '^skipped ' build/naming/$NB.result.txt && ok "skip line recorded" || bad "skip line not recorded"
grep -q 'renamed .* test_namedByAgent (likely; string:stub evidence)' build/naming/$NB.result.txt && ok "the evidence is kept in the result" || bad "evidence not in the result: $(grep namedByAgent build/naming/$NB.result.txt)"
grep -q 'test_namedAlt: Alt name' build/naming/$NB.result.txt && ok "Alt name rejected" || bad "Alt name not rejected: $(grep namedAlt build/naming/$NB.result.txt)"
grep -B1 -h '^[a-z].*\btest_namedByAgent *(' src/*.c | grep -q '^/\* desc: stub description \*/' && ok "desc comment above the renamed function" || bad "no desc comment above test_namedByAgent"
grep -q '^test_namedByAgent = ' config/symbol_addrs.txt && ok "rename applied (symbol_addrs)" || bad "test_namedByAgent not in config/symbol_addrs.txt"
grep -qx 'test_namedByAgent' config/native_fightpath.txt && ok "rename applied (config/native_fightpath.txt)" || bad "test_namedByAgent not in config/native_fightpath.txt"
FPSTALE=$(grep -v '^#' config/native_fightpath.txt | grep . | while read -r n; do grep -qE "^[A-Za-z].*\b$n *\(" src/*.c || echo "$n"; done)
[ -z "$FPSTALE" ] && ok "every native-fight list name is defined in src/" || bad "native-fight list names not defined in src/: $FPSTALE"
awk -F'\t' -v b="$NB" '$1 == b && $3 == "done" && $4 == "1"' config/naming_bundles.tsv | grep -q . && ok "bundle $NB done, 1 rename" || bad "bundle $NB status: $(awk -F'\t' -v b="$NB" '$1 == b' config/naming_bundles.tsv | cut -f1-4)"
[ "$(python3 -I scripts/naming.py peek)" != "$NB" ] && ok "next peek moves on" || bad "peek still $NB"
[ -z "$(git status --porcelain)" ] && ok "tree clean" || { bad "tree dirty"; dirty; }
run_naming namingedit 1 "namingedit" 4
echo "$LAST_OUT" | grep -q "the agent changed tracked files" && ok "tracked edit by the naming agent: stopped" || bad "no 'agent changed tracked files' line"
git log -1 --format=%s | grep -q '^naming:' && bad "a naming commit was made after a tracked edit" || ok "no naming commit after the tracked edit"
# review rules (user, 2026-12-30): an id-only name and a `Stub` name for a function with a body are rejected; config/naming_fixes.tsv
# rows (one rename, one back to FUN_) are applied with the next bundle, in its commit, and marked done. Fixtures picked at runtime:
# two named matched functions outside the bundle (fixture rule).
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; make -s split >/dev/null 2>&1
naming_fixture
FXP=$(python3 -I - "$NB" <<'PY3'
import re, sys
B = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open('config/naming_bundles.tsv') if not l.startswith('#')}
inb = {int(x, 16) for x in B.get(sys.argv[1], ['', '', '', '', ''])[-1].split(',') if x.startswith('0x')}
C = {l.split('\t')[1].lower() for l in open('calib/symbols.tsv') if '\t' in l}
out = []
for l in open('config/symbol_addrs.txt'):
    m = re.match(r'([a-z]+_[A-Za-z]\w*) = 0x([0-9A-Fa-f]+); // type:func', l)
    if m and int(m.group(2), 16) not in inb and int(m.group(2), 16) >= 0x130000 and m.group(1).lower() in C: out.append('0x%x %s' % (int(m.group(2), 16), m.group(1)))
    if len(out) == 2: break
print(' '.join(out))
PY3
)
read -r FXA FXN FXB FXM <<< "$FXP"
if [ -z "$FXM" ]; then bad "namingrules: fewer than 2 named functions for the fixes fixture"; else
printf '# test fixes\n%s\t%s\ttest_fixedByReview\tdesc from the review\ttodo\n%s\t%s\t-\tback to unnamed\ttodo\n' "$FXA" "$FXN" "$FXB" "$FXM" > config/naming_fixes.tsv
git add config/naming_fixes.tsv; git commit -qm "test: naming fixes fixture"
echo "scenario namingrules (naming tier, bundle $NB, fixes: $FXN -> test_fixedByReview, $FXM -> FUN_)"
: > "$BASE/actions"; echo namingrules >> "$BASE/actions"
LAST_OUT=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 ITEM_TIMEOUT=120 KOFXI_NIGHTLY= T scripts/batch.sh --tier naming 1 2>&1); rc=$?
echo "$LAST_OUT" | sed 's/^/    | /' | grep -E 'naming|stopped|dirty' | cut -c1-200 | head -4
[ "$rc" = 0 ] && ok "naming with review rules: exit 0" || bad "naming with review rules: exit $rc"
grep -q 'scene_Id04Exit2: name only restates an id' build/naming/$NB.result.txt && ok "id-only name rejected" || bad "id-only name not rejected: $(grep Id04 build/naming/$NB.result.txt)"
grep -q 'test_bodyStub: Stub name for a function that is not empty' build/naming/$NB.result.txt && ok "Stub name on a function with a body rejected" || bad "Stub name not rejected: $(grep bodyStub build/naming/$NB.result.txt)"
grep -q 'renamed .* test_trivialStub' build/naming/$NB.result.txt && ok "Stub name on a trivial function accepted" || bad "Stub name on the trivial function not accepted: $(grep trivialStub build/naming/$NB.result.txt)"
git log -1 --format=%s | grep -q "^naming: .*bundle $NB.*2 renamed, 2 rejected, 0 skipped, 2 fixed" && ok "commit: 2 renamed, 2 rejected, 2 fixed" || bad "naming commit: $(git log -1 --format=%s)"
git log -1 --format=%b | grep -q "$FXN -> test_fixedByReview (user review" && ok "the fix is listed in the bundle's commit" || bad "fix not in the commit body"
grep -q '^test_fixedByReview = ' config/symbol_addrs.txt && ok "fix applied: renamed" || bad "test_fixedByReview not in config/symbol_addrs.txt"
grep -q "^$FXM = " config/symbol_addrs.txt && bad "fix to FUN_ not applied: $FXM still named" || ok "fix applied: $FXM back to unnamed"
grep -qi "^$FXB	$FXM	" calib/symbols.tsv && bad "$FXM still in calib/symbols.tsv" || ok "its calib/symbols.tsv row dropped"
grep -B1 -h '^[a-z].*\btest_fixedByReview *(' src/*.c | grep -q '^/\* desc: desc from the review \*/' && ok "the fix's desc above the function" || bad "no fix desc above test_fixedByReview"
[ "$(awk -F'\t' '!/^#/ && $5 == "done"' config/naming_fixes.tsv | wc -l)" = 2 ] && ok "both fixes marked done" || bad "fixes file: $(grep -v '^#' config/naming_fixes.tsv | cut -f1,3,5)"
make -s verify 2>/dev/null | grep -q 'MATCH: image is byte-identical' && ok "make verify MATCH after the fixes" || bad "make verify not MATCH after the fixes"
[ -z "$(git status --porcelain)" ] && ok "tree clean" || { bad "tree dirty"; dirty; }
fi
fi  # naming
if tb_group members; then
# member naming tier (batch.sh --tier members, scripts/membername.py): same flow as naming, for struct Actor's offset-named members
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; make -s split >/dev/null 2>&1
MB=$(python3 -I scripts/membername.py peek)
if [ "$MB" = none ]; then   # every real bundle is done: a fixture bundle of the offset-named members still left, committed in the worktree only
  ML=$(python3 -I -c "import re; O = re.compile(r'^[sfhbicw][0-9a-f]{2,3}$'); print(','.join(m.group(1) for m in (re.match(r'\s+[A-Za-z_][\w ]*?\**\s*\b([a-z]\w*)(\[[^]]*\])*;\s*/\* 0x', l) for l in open('include/actor.h')) if m and O.match(m.group(1))))")
  [ "$(echo "$ML" | tr ',' '\n' | grep -c .)" -ge 2 ] || bad "members fixture: fewer than 2 offset-named members left in include/actor.h ($ML)"
  printf 'mtest\tActor\ttodo\t0\t%s\n' "$ML" >> config/member_bundles.tsv; git add config/member_bundles.tsv; git commit -qm "test: fixture member bundle" >/dev/null 2>&1
  MB=$(python3 -I scripts/membername.py peek)
fi
echo "scenario members (member naming tier, N=1, bundle $MB, actions: members)"
: > "$BASE/actions"; echo members >> "$BASE/actions"
LAST_OUT=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 ITEM_TIMEOUT=120 KOFXI_NIGHTLY= T scripts/batch.sh --tier members 1 2>&1); rc=$?
echo "$LAST_OUT" | sed 's/^/    | /' | grep -E 'bundle|stopped|dirty' | cut -c1-200 | head -6
[ "$rc" = 0 ] && ok "members tier: exit 0" || bad "members tier: exit $rc"
git log -1 --format=%s | grep -q "^members: bundle $MB (Actor): 1 renamed, 2 rejected" && ok "members commit: 1 renamed, 2 rejected" || bad "members commit: $(git log -1 --format=%s)"
grep -q 'testMemberStub;.*was [a-z0-9]* (guess): stub description' include/actor.h && ok "member renamed in actor.h with its reason" || bad "testMemberStub not in include/actor.h"
grep -q "state: name already in the struct" build/members/$MB.result.txt && ok "existing member name rejected" || bad "existing name not rejected: $(grep state build/members/$MB.result.txt)"
awk -F'\t' -v b="$MB" '$1 == b && $3 == "done" && $4 == "1"' config/member_bundles.tsv | grep -q . && ok "bundle $MB done, 1 rename" || bad "bundle $MB: $(awk -F'\t' -v b="$MB" '$1 == b' config/member_bundles.tsv | cut -f1-4)"
[ -z "$(git status --porcelain)" ] && ok "tree clean after the members tier" || { bad "tree dirty after members:"; dirty; }
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; make -s split >/dev/null 2>&1   # undo the naming scenarios' re-split for the scenarios below
make -s -j"$(nproc)" verify >/dev/null 2>&1   # the members scenario touched include/actor.h: rebuild every unit in parallel now, not serially in the next batch.sh

fi  # members

if tb_group readtier; then
# readability tiers (batch.sh --tier struct / permclean; scripts/structtier.py, scripts/permcleantier.py): the stub edits the item, the
# gate checks the edit set and builds (TIER_NATIVE=0 TIER_PORT=0 here: native-fight and the port build are covered by --full and the
# port's own checks), then commits `<tier>: UNIT ...` or restores the files and commits only the item's status
run_readtier() {   # run_readtier TIER ACTION EXPECTED_EXIT
  local tier=$1 act=$2 want=$3 rc
  git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; make -s split >/dev/null 2>&1
  : > "$BASE/actions"; echo "$act" >> "$BASE/actions"
  if [ "$tier" = struct ]; then
    [ -f config/struct_items.tsv ] || python3 -I scripts/structtier.py build >/dev/null
    RID=$(python3 -I scripts/tb_tierstub.py struct-pick) || { bad "struct fixture: no item with a char * base and a scalar access (scripts/tb_tierstub.py struct-pick)"; return; }
    git add config/struct_items.tsv; git commit -qm "test: struct fixture item first" >/dev/null 2>&1
    RU=$(awk -F'\t' -v i="$RID" '$1 == i {print $2}' config/struct_items.tsv)
  else
    RID=$(python3 -I scripts/permcleantier.py peek); [ "$RID" = none ] && { bad "permclean fixture: no todo function in docs/PERM-CLEANUP.md"; return; }
    RU=$(python3 -I scripts/fn.py unitof "$RID")
  fi
  echo "scenario $tier/$act (item $RID, src/$RU.c)"
  RTPRE=$(git rev-parse HEAD)
  LAST_OUT=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" TIER_NATIVE=${RT_NATIVE:-0} NATIVE_FIGHT=${RT_NF:-scripts/native_fight.sh} TIER_PORT=0 KOFXI_NIGHTLY= T scripts/batch.sh --tier "$tier" 1 2>&1); rc=$?
  echo "$LAST_OUT" | sed 's/^/    | /' | grep -E 'item|stopped|dirty' | cut -c1-200 | head -6
  [ "$rc" = "$want" ] && ok "$tier/$act: exit $rc" || bad "$tier/$act: exit $rc (want $want)"
  [ -z "$(git status --porcelain --untracked-files=no)" ] && ok "$tier/$act: tree clean" || { bad "$tier/$act: tree dirty:"; dirty; }
}
run_readtier struct structok 0
git log -1 --format=%s | grep -q "^struct: $RU 1 accesses -> fields$" && ok "struct commit: $RU 1 accesses -> fields" || bad "struct commit: $(git log -1 --format=%s)"
grep -q 'struct tb_at_' "src/$RU.c" && ok "the converted access is committed" || bad "src/$RU.c has no converted access"
awk -F'\t' -v i="$RID" '$1 == i && $4 == "done" && $5 == "1"' config/struct_items.tsv | grep -q . && ok "item $RID done, 1 converted" || bad "item $RID: $(awk -F'\t' -v i="$RID" '$1 == i' config/struct_items.tsv)"
run_readtier struct structbreak 0
git log -1 --format=%s | grep -q "^struct: $RU item $RID failed" && ok "struct: a conversion that breaks the match fails, committed as the item's status only" || bad "struct break commit: $(git log -1 --format=%s)"
git diff --quiet HEAD~1 -- "src/$RU.c" && ok "struct: the breaking edit restored" || bad "struct: src/$RU.c changed by a failed item"
grep -q 'make verify: FAILED' build/structtier/$RID.result.txt && ok "struct: make verify named in the result" || bad "struct break result: $(head -3 build/structtier/$RID.result.txt)"
run_readtier struct structoutside 0
grep -q 'edits outside the item: include/padslot.h' build/structtier/$RID.result.txt && ok "struct: an edit outside the item's files rejected" || bad "struct outside: $(head -2 build/structtier/$RID.result.txt)"
git diff --quiet HEAD~1 -- include/padslot.h "src/$RU.c" && ok "struct: every touched file restored" || bad "struct outside: files not restored"
run_readtier permclean permok 0
git log -1 --format=%s | grep -q "^permclean: $RU .* ($RID)$" && ok "permclean commit: $(git log -1 --format=%s)" || bad "permclean commit: $(git log -1 --format=%s)"
grep -q "^$RID	.*	done	" config/permclean_attempts.tsv && ok "permclean try recorded done" || bad "permclean attempts: $(tail -1 config/permclean_attempts.tsv)"
# the score before the edit is the unit's at the item's start (a row is picked for its artifacts, so it is never 0; until 2026-12-30
# both sides were measured on the edited file and every commit said "0 -> 0")
git log -1 --format=%b | grep -qE "artifact score [1-9][0-9]* -> [0-9]+" && ok "permclean commit: score before the edit > 0 ($(git log -1 --format=%b | grep -o 'artifact score [0-9]* -> [0-9]*'))" || bad "permclean score: $(git log -1 --format=%b | grep -o 'artifact score.*')"
[ "$(python3 -I scripts/permcleantier.py peek)" != "$RID" ] && ok "permclean: the next peek moves on" || bad "permclean peek still $RID"
# an unchanged score (user, 2027-01-01): permok above is a comments-only edit (the score stays, accepted, done); a code change that
# lowers no score is refused
git log -1 --format=%b | grep -qE "artifact score ([0-9]+) -> \1\." && ok "permclean: a comments-only edit with the score unchanged accepted" || bad "permclean comments-only: $(git log -1 --format=%b | grep -o 'artifact score.*')"
run_readtier permclean permcodesame 0
grep -q "code changed without lowering the artifact score" build/permclean/$RID.result.txt && ok "permclean: a code change that lowers no score refused" || bad "permclean codesame: $(head -2 build/permclean/$RID.result.txt)"
git diff --quiet HEAD~1 -- "src/$RU.c" && ok "permclean codesame: the unit restored" || bad "permclean codesame: src/$RU.c not restored"
run_readtier permclean permoutside 0
grep -q "changed outside" build/permclean/$RID.result.txt && ok "permclean: an edit outside the function rejected" || bad "permclean outside: $(head -2 build/permclean/$RID.result.txt)"
grep -q "test: outside the function" build/permclean/$RID.rejected.diff 2>/dev/null && ok "permclean: the refused edit kept in build/permclean/$RID.rejected.diff" || bad "permclean: no rejected diff with the outside edit"
# the function's header (synthetic source): comments anywhere in the run of comments and #pragma lines above the definition are the
# agent's (0x20E990, 0x161680 were refused for a comment above `#pragma push`, 2026-12-31); a pragma change or an edit before it is not
python3 -I - <<'PYEOF' && ok "permclean: header comments above #pragma lines allowed, pragma and earlier edits refused" || bad "permclean header rule"
import sys; sys.path.insert(0, 'scripts'); sys.argv = ['x']
import permcleantier as T
b = 'extern int g;\n/* f 0x1 */\n#pragma push\n#pragma opt_dead_assignments off\nvoid f(void)\n{\n  g = 1;\n}\n#pragma pop\n'
ok = [b.replace('/* f 0x1 */\n', '/* f 0x1 */\n/* permclean: x; kept: nothing */\n'),
      b.replace('#pragma opt_dead_assignments off\n', '#pragma opt_dead_assignments off\n/* permclean: x */\n').replace('g = 1;', 'g = 2;')]
no = [b.replace('#pragma opt_dead_assignments off', '#pragma opt_dead_assignments on'), b.replace('extern int g;', 'extern int g, h;'),
      b.replace('#pragma pop', '#pragma pop\n/* after */'), b.replace('#pragma push\n', '')]
o = T.outside(b, 'f')
sys.exit(0 if all(T.outside(x, 'f') == o for x in ok) and all(T.outside(x, 'f') != o for x in no) else 1)
PYEOF
git diff --quiet HEAD~1 -- "src/$RU.c" && ok "permclean: the unit restored" || bad "permclean outside: src/$RU.c not restored"
# native-fight's probe build failing (exit 4; user, 2027-01-02: a tooling error, not the item's): the batch stops (exit 6), the edit is
# restored (kept as .tooling.diff), nothing is recorded or committed and the item stays todo. A stub stands in for native_fight.sh.
printf '#!/bin/sh\necho "native_fight: probe build failed"\nexit 4\n' > "$BASE/nf_probefail.sh"; chmod +x "$BASE/nf_probefail.sh"
RT_NATIVE=1 RT_NF="$BASE/nf_probefail.sh" run_readtier permclean permok 6
echo "$LAST_OUT" | grep -q "probe build failed (a tooling error" && ok "permclean probe failure: stopped as a tooling error" || bad "permclean probe failure: no tooling stop line"
[ "$(git rev-parse HEAD)" = "$RTPRE" ] && ok "permclean probe failure: nothing committed" || bad "permclean probe failure: committed $(git log -1 --format=%s)"
[ "$(python3 -I scripts/permcleantier.py peek)" = "$RID" ] && ok "permclean probe failure: the item stays todo" || bad "permclean probe failure: peek moved on from $RID"
[ -s "build/permclean/$RID.tooling.diff" ] && git diff --quiet HEAD -- "src/$RU.c" && ok "permclean probe failure: edit restored, kept as .tooling.diff" || bad "permclean probe failure: edit not restored or no .tooling.diff"
RT_NATIVE=1 RT_NF="$BASE/nf_probefail.sh" run_readtier struct structok 6
[ "$(git rev-parse HEAD)" = "$RTPRE" ] && ok "struct probe failure: nothing committed" || bad "struct probe failure: committed $(git log -1 --format=%s)"
awk -F'\t' -v i="$RID" '$1 == i && $4 == "todo"' config/struct_items.tsv | grep -q . && ok "struct probe failure: the item stays todo" || bad "struct probe failure: item $RID: $(awk -F'\t' -v i="$RID" '$1 == i' config/struct_items.tsv)"
[ -s "build/structtier/$RID.tooling.diff" ] && git diff --quiet HEAD -- "src/$RU.c" && ok "struct probe failure: edit restored, kept as .tooling.diff" || bad "struct probe failure: edit not restored or no .tooling.diff"
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; make -s split >/dev/null 2>&1
fi  # readtier
if tb_group doccommit; then
# doccommit: the agent COMMITS a MATCHING-TIPS edit, a new docs/ file and one LOG.md line -> the first two saved under build/stray/ and amended
# out of HEAD (exit 0, tree clean, MATCHING-TIPS as before, no STRAYDOC.md), the appended LOG.md line kept
run doccommit 1 "doccommit" 0
echo "$LAST_OUT" | grep -q 'committed edit of docs/MATCHING-TIPS.md' && ok "loud line for the committed doc edit" || bad "no 'committed edit of docs/MATCHING-TIPS.md' line"
ls build/stray/*/*-committed-docs__MATCHING-TIPS.md.patch >/dev/null 2>&1 && grep -q 'test tip committed' build/stray/*/*-committed-docs__MATCHING-TIPS.md.patch && ok "patch saved under build/stray/" || bad "no MATCHING-TIPS patch in build/stray/"
git diff --quiet "$WTHEAD" HEAD -- docs/MATCHING-TIPS.md && ok "MATCHING-TIPS amended out of HEAD" || bad "MATCHING-TIPS still changed in HEAD"
git cat-file -e HEAD:docs/STRAYDOC.md 2>/dev/null && bad "new docs/STRAYDOC.md still in HEAD" || ok "new docs file amended out"
git show HEAD:docs/LOG.md | grep -q 'test LOG line of the match commit' && ok "appended LOG.md line kept" || bad "LOG.md line removed"
git diff --quiet "$WTHEAD" HEAD -- config/gap_pad.tsv && ok "agent's config/gap_pad.tsv edit amended out of HEAD" || bad "config/gap_pad.tsv still changed in HEAD"
[ -z "$(git status --porcelain)" ] && ok "tree clean" || { bad "tree dirty"; dirty; }

fi  # doccommit
if tb_group portfix; then
# portfix: the agent commits code with a new pass-through finding (a declaration in another integer/float order than the definition:
# census decl-order, like 0x1789E0 on 2026-12-20) -> the next record (top of item 2) lists it once in config/port_fixes.tsv, with item 1's
# address and the agent's commit, and commits the list; the agent's commit stands; nothing stops the batch
run portfix 2 "ptfind none" 0
P1=$(echo "$LAST_OUT" | grep -o '^\[1/2\] 0x[0-9a-f]*' | cut -d' ' -f2)
IFS=$'\t' read -r PTF _ _ PTU _ < <(python3 -I scripts/tb_pick.py declorder)   # the stub's ptfind declaration (same pick)
row=$(git show HEAD:config/port_fixes.tsv 2>/dev/null | grep -v '^#' | grep -P "\tsrc/$PTU.c\t$PTF\tdecl-order\t$PTF\t")
[ -n "$row" ] && ok "finding listed in config/port_fixes.tsv (committed)" || bad "no decl-order row in HEAD:config/port_fixes.tsv"
[ "$(echo "$row" | grep -c .)" = 1 ] && ok "listed once" || bad "listed $(echo "$row" | grep -c .) times"
[ -n "$P1" ] && [ "$(echo "$row" | cut -f2)" = "$P1" ] && ok "labelled with item 1 ($P1)" || bad "label '$(echo "$row" | cut -f2)', expected item 1 '$P1'"
c=$(echo "$row" | cut -f3); [ -n "$c" ] && git log -1 --format=%s "$c" 2>/dev/null | grep -q 'wip: test pass-through finding' && ok "commit column names the agent's commit" || bad "commit column '$c' is not the agent's commit"
git log --format=%s "$WTHEAD"..HEAD | grep -q '^port: fixes list after' && ok "list committed by the record step" || bad "no 'port: fixes list after' commit"
git log --format=%s "$WTHEAD"..HEAD | grep -q '^wip: test pass-through finding' && ok "the agent's commit stands" || bad "the agent's commit is gone"
[ -z "$(git status --porcelain)" ] && ok "tree clean" || { bad "tree dirty"; dirty; }
# portfix: the record step's port checks of committed src/ units (scripts/portunit.py, 2026-12-22): one commit with a unit the port's
# gcc refuses (a call without a declaration: port-compile, as 0x34CC70), a unit defining a recompiled stopgap (port-recomp-dup, as
# 0x1A7B70), one defining a host function (port-host-dup) and a matched unit that still has a verified attempt row
# (port-verified-replaced, as 0x17A260) -> four rows in config/port_fixes.tsv, committed; the commit stands; a second record adds none
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -f build/portfixes/baseline.json
python3 -I scripts/portfixes.py baseline
PV=$(cut -f1 config/port_verified.tsv | grep -v '^#' | grep -E '^fun_[0-9a-f]{8}$' | while read -r u; do [ -f "nonmatching/$u.c" ] && [ ! -f "src/$u.c" ] && { echo "$u"; break; }; done)
RA=$(grep -v '^#' config/port_recomp.tsv | grep . | head -1 | cut -f1); RF=; [ -n "$RA" ] && RF=$(printf 'FUN_%08x' "$RA")   # no recomp stand-in left: that case is skipped
printf '#include "symbols.h"\nvoid tb_portcompile(void) { tb_undeclared_fn(1); }\n' > src/fun_7ffff000.c
[ -n "$RF" ] && printf 'void %s(void) { }\n' "$RF" > src/fun_7ffff010.c
IFS=$'\t' read -r HF HFF _ < <(python3 -I scripts/tb_pick.py hostfn)   # a host-defined function, by property
printf 'void %s(void) { }\n' "$HF" > src/fun_7ffff020.c
cp "nonmatching/$PV.c" "src/$PV.c"
git add src/fun_7ffff000.c src/fun_7ffff020.c "src/$PV.c"; [ -n "$RF" ] && git add src/fun_7ffff010.c; git commit -qm "wip: test port checks"
out=$(T python3 -I scripts/portfixes.py record tbport 2>&1); rc=$?
rows=$(git show HEAD:config/port_fixes.tsv 2>/dev/null | grep -v '^#' | grep -P '\ttbport\t')
[ "$rc" = 0 ] && ok "record exits 0 with port-check findings" || bad "record exit $rc: $(echo "$out" | tail -2)"
echo "$rows" | grep -qP '\tsrc/fun_7ffff000.c\t-\tport-compile\ttb_undeclared_fn\t' && ok "port-compile row (call without a declaration)" || bad "no port-compile row: $(echo "$out" | tail -3)"
if [ -n "$RF" ]; then echo "$rows" | grep -qP "\tsrc/fun_7ffff010.c\t$RF\tport-recomp-dup\t" && ok "port-recomp-dup row ($RF)" || bad "no port-recomp-dup row for $RF"; NPC=4
else ok "port-recomp-dup: no row in config/port_recomp.tsv, case skipped"; NPC=3; fi
[ -n "$HF" ] && echo "$rows" | grep -qP "\tsrc/fun_7ffff020.c\t$HF\tport-host-dup\t$HFF\t" && ok "port-host-dup row ($HF, $HFF)" || bad "no port-host-dup row (${HF:-no host function picked})"
echo "$rows" | grep -qP "\tsrc/$PV.c\t-\tport-verified-replaced\t$PV\t" && ok "port-verified-replaced row ($PV)" || bad "no port-verified-replaced row for $PV"
[ "$(echo "$rows" | grep -cP '\tport-[a-z-]+\t')" = "$NPC" ] && ok "exactly $NPC port-check rows (the stub's census findings, e.g. reads for the parameterless recomp stand-in, are listed too)" || bad "$(echo "$rows" | grep -cP '\tport-[a-z-]+\t') port-check rows"
git log --format=%s -3 | grep -q '^wip: test port checks' && git log -1 --format=%s | grep -q '^port: fixes list after tbport ([0-9]* new findings)' && ok "list committed after the commit, which stands" || bad "commits: $(git log --format=%s -3 | tr '\n' ';')"
out2=$(T python3 -I scripts/portfixes.py record tbport2 2>&1)
echo "$out2" | grep -q 'tbport2: 0 new findings' && ok "second record: nothing new (no duplicate rows)" || bad "second record: $(echo "$out2" | tail -2)"
[ -z "$(git status --porcelain)" ] && ok "tree clean" || { bad "tree dirty"; dirty; }
# portfix: the record step's EE hardware census (scripts/hwcensus.py, 2026-12-28: adopted C polled D2_CHCR through a raw 0x1000A000
# and the port trapped at frame 3824). A src/ unit that polls through EE_HW_R32(D2_CHCR) (picked by property) is put back to the raw
# literal and committed: record rewrites it (hwcensus --fix), fn.py check MATCH, commits `port: EE_HW spelling in UNIT`. Then an
# address ee_hw.h does not name: not rewritten, an hw-raw row listed and committed.
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -f build/portfixes/baseline.json
HWU=$(grep -l 'EE_HW_R32(D2_CHCR) & 0x100' src/fun_*.c 2>/dev/null | while read -r f; do [ "$(grep -c 'EE_HW_' "$f")" = 1 ] && { basename "$f" .c; break; }; done)
if [ -z "$HWU" ]; then bad "hwfix: no src/ unit with a single EE_HW_R32(D2_CHCR) poll to test with"
else
  python3 -I scripts/portfixes.py baseline
  sed -i 's/EE_HW_R32(D2_CHCR) & 0x100/*(volatile int *)0x1000A000 \& 0x100/' "src/$HWU.c"; git commit -qam "wip: test raw hardware access"
  out=$(T python3 -I scripts/portfixes.py record tbhw 2>&1); rc=$?
  [ "$rc" = 0 ] && ok "hwfix: record exits 0" || bad "hwfix: record exit $rc: $(echo "$out" | tail -2)"
  git log -1 --format=%s | grep -q "^port: EE_HW spelling in $HWU after tbhw" && ok "hwfix: raw D2_CHCR poll in $HWU rewritten and committed" || bad "hwfix: last commit '$(git log -1 --format=%s | cut -c1-80)'"
  grep -q 'EE_HW_R32(D2_CHCR) & 0x100' "src/$HWU.c" && ! grep -q '0x1000A000' "src/$HWU.c" && ok "hwfix: the source spells EE_HW_R32(D2_CHCR) again" || bad "hwfix: source not rewritten"
  python3 -I scripts/hwcensus.py --check >/dev/null && ok "hwfix: hw census clean after the rewrite" || bad "hwfix: hw census still finds a raw access"
  sed -i 's/EE_HW_R32(D2_CHCR) & 0x100/*(volatile int *)0x1000A010 \& 0x100/' "src/$HWU.c"; git commit -qam "wip: test unnamed hardware address"
  out=$(T python3 -I scripts/portfixes.py record tbhw2 2>&1)
  git show HEAD:config/port_fixes.tsv 2>/dev/null | grep -qP "\ttbhw2\t[0-9a-f]+\tsrc/$HWU.c\t[^\t]+\thw-raw\t0x1000A010\t" && ok "hwfix: an address ee_hw.h does not name is listed (hw-raw), not rewritten" || bad "hwfix: no hw-raw row: $(echo "$out" | tail -2)"
  grep -q '0x1000A010' "src/$HWU.c" && ok "hwfix: unnamed access left as it is" || bad "hwfix: unnamed access changed"
  [ -z "$(git status --porcelain)" ] && ok "hwfix: tree clean" || { bad "hwfix: tree dirty"; git status --short | head -5; }
fi
# mipsdiff check --record writes the arguments it ran with to config/port_recipes.tsv; `recheck KEY --dry-run` re-runs exactly those (2026-12-23:
# a stale-row re-check without the first check's --argseed/--runs demoted 0x14E3F0 to pending and faulted every 0x313590 run)
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp
out=$(T python3 -I scripts/mipsdiff/mipsdiff.py check host --src port/sdk/pure/libgraph.c --runs 2000 --record 2>&1); rc=$?
RK=$(grep -oP '^host:FUN_[0-9a-f]{8}(?=\t[0-9-]+\thost --src port/sdk/pure/libgraph.c --runs 2000$)' config/port_recipes.tsv 2>/dev/null | head -1)
[ -n "$RK" ] && ok "check --record saved its recipe ($RK: host --src port/sdk/pure/libgraph.c --runs 2000)" || bad "no recipe row after check --record (exit $rc; $(echo "$out" | tail -1 | cut -c1-100))"
[ -n "$RK" ] && python3 -I scripts/mipsdiff/mipsdiff.py recheck "$RK" --dry-run | grep -q "check host --src port/sdk/pure/libgraph.c --runs 2000 --record" && ok "recheck $RK --dry-run uses the recipe" || bad "recheck $RK --dry-run: $(python3 -I scripts/mipsdiff/mipsdiff.py recheck "${RK:-none}" --dry-run 2>&1 | tail -1 | cut -c1-120)"
# a recipe whose base image is not in this checkout (the test worktree has no build/mipsdiff/): not run, the missing file named
MK=$(awk -F'\t' '$3 ~ /--base build\/mipsdiff\// {print $1; exit}' config/port_recipes.tsv); MB=$(awk -F'\t' -v k="$MK" '$1 == k' config/port_recipes.tsv | grep -o 'build/mipsdiff/[^ ]*' | head -1)
if [ -n "$MK" ] && [ ! -e "$MB" ]; then
  r=$(python3 -I scripts/mipsdiff/mipsdiff.py recheck "$MK" --dry-run 2>&1); rc=$?
  [ $rc != 0 ] && echo "$r" | grep -q "NOT RUN: the recipe needs .*$MB.*not present in this checkout" && ok "recheck $MK without its local base: not run, $MB named" || bad "recheck $MK with $MB missing: exit $rc, $(echo "$r" | tail -1 | cut -c1-120)"
else ok "no recipe with a missing local base to test (skipped)"; fi
python3 -I scripts/portstale.py --check 2>/dev/null | grep -P '^STALE' | grep -v 'recheck\|no recipe recorded' && bad "a STALE line without the recheck/no-recipe hint" || ok "STALE lines name recheck or say no recipe"
# ee.py's VU0 macro-mode model: every edge-case rule hit on purpose, the libvu0 instruction forms decoded (2026-12-23)
vo=$(python3 -I scripts/mipsdiff/vu0_test.py 2>&1) && ok "VU0 model unit test ($(echo "$vo" | grep -c '^PASS') checks)" || bad "VU0 model unit test: $(echo "$vo" | grep -v '^PASS' | head -3)"
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp
fi  # portfix
if tb_group overnight; then
# overnight.sh: a 5-hour limit that resets within the cap (stub: now + 2 min) -> sleeps until reset + MARGIN, restarts, finishes.
# MARGIN=-180 puts the wake time at or before now, so the restart is immediate but the reset line is still parsed (no fixed dates anywhere).
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; rm -rf build/stray build/park_pending.tsv
printf 'limitsoon\nnone\n' > "$BASE/actions"; echo "scenario overnight within-cap limit (reset now + 2 min, MARGIN=-180)"; t0=$(date +%s)
out=$(STUB_ACTIONS="$BASE/actions" PATH="$BASE/bin:$PATH" PERM_MIN=101 OPUS_MAX=0 PERM_PARKED_H=0 ITEM_TIMEOUT=120 MARGIN=-180 T scripts/overnight.sh 1 2>&1); rc=$?
el=$(( $(date +%s) - t0 )); echo "$out" | grep -E 'usage limit|stopping|exited' | sed 's/^/    | /' | cut -c1-200 | head -6
[ "$rc" = 0 ] && ok "exit 0 after the restart" || bad "exit $rc, expected 0"
echo "$out" | grep -q 'sleeping until .*(restart 1/' && ok "within-cap limit: sleep + restart 1" || bad "no 'sleeping until ... (restart 1/' line"
echo "$out" | grep -q 'past the runtime cap' && bad "within-cap reset treated as past the cap" || ok "not treated as past the cap"
[ "$(grep -c . "$BASE/actions")" = 0 ] && ok "second Claude call made after the restart" || bad "$(grep -c . "$BASE/actions") action(s) left"
# two batch rounds of overhead take ~2 min (116 s on 12-30, 124 s on 12-31); a real sleep (the default 5 min margin after a reset
# 2 min away) would take ~7 min, so 300 s still tells them apart
[ "$el" -lt 300 ] && ok "no real sleep (${el} s)" || bad "took ${el} s (a real sleep?)"

fi  # overnight
if tb_group permute; then
# parked-permuter tier: the candidate picker (read-only on the queue) returns a parked row with a nonmatching/ attempt
git reset -q --hard "$WTHEAD"; git clean -fdq -e build -e logs -e tmp; cand=$(python3 -I scripts/parked_perm.py); rc=$?
if [ $rc = 0 ] && [[ "$cand" =~ ^FUN_[0-9a-f]{8}\ fun_[0-9a-f]{8} ]]; then
  set -- $cand; st=$(python3 -I scripts/fn.py status "0x${1#FUN_}")
  [ "$st" = parked ] && [ -f "nonmatching/$2.c" ] && ok "parked_perm.py picks a parked row ($1)" || bad "parked_perm.py picked $1: status $st"
else bad "parked_perm.py: exit $rc, output '$cand'"; fi
[ -z "$(git status --porcelain)" ] && ok "tree clean after parked_perm.py" || bad "parked_perm.py dirtied the tree"

fi  # permute
# ---- nothing written into the real tools/, orig/ or analysis/ ----
cd "$ROOT" || exit 2
touched=$(find tools orig/ $([ -e analysis ] && echo analysis/) -follow -newer "$MARK" -type f 2>/dev/null | head -5)
[ -z "$touched" ] && ok "nothing modified under the real tools/, orig/ or analysis/" || { bad "modified since the test started:"; echo "$touched" | sed 's/^/    /'; }
[ -z "$(git status --porcelain)" ] && ok "main working tree still clean" || bad "main working tree changed"
# ---- every run (quick and full, ~3 s): register pass-through census of the real tree (build/ only; docs/PORT-STATCHECK.md) ----
pt=$(python3 -I scripts/passthrough_census.py --check 2>&1); rc=$?
[ $rc = 0 ] && ok "passthrough census: ${pt##*# passthrough census: }" || { bad "passthrough census: new findings, not in config/passthrough_known.tsv (exit $rc):"; echo "$pt" | grep -v '^#' | head -20 | sed 's/^/    /'; }
# ---- every run: EE hardware accesses of game C go through the platform layer (scripts/hwcensus.py: a raw literal or symbol at a register address faults in the port) ----
hw=$(python3 -I scripts/hwcensus.py --check 2>&1); rc=$?
[ $rc = 0 ] && ok "hw census: ${hw##*# hw census: }" || { bad "hw census: raw or computed EE hardware accesses in game C (exit $rc):"; echo "$hw" | grep -v '^#' | head -20 | sed 's/^/    /'; }
# ---- every run (~35 s): the port is deterministic (scripts/portdet.sh: two runs of 600 frames, identical arena/GS hashes every frame;
#      skipped without port/local.cfg) ----
wait $RTC_PID1 $RTC_PID2 2>/dev/null
rtc() { cat "$RTC/$1.out" 2>/dev/null; }   # a background check's output (its exit status: $RTC/NAME.rc, `noresult` if it never wrote one)
pd=$(rtc pd); rc=$(cat "$RTC/pd.rc" 2>/dev/null || echo noresult)
case $rc in 0) ok "port determinism: ${pd##*# port determinism: }";; 3) echo "  note: ${pd##*# }";; *) bad "port determinism: ${pd##*# port determinism: }";; esac
# ---- every run: fix-up range proofs (scripts/mipsdiff/fixup.py: its positive/negative self-test, and every fix-up row of config/port_unreachable.tsv re-derived) ----
fx=$({ python3 -I scripts/mipsdiff/fixup.py --test && python3 -I scripts/mipsdiff/fixup.py check; } 2>&1); rc=$?
[ $rc = 0 ] && ok "fixup: $(echo "$fx" | grep 'self-test:' | sed 's/.*: //') self-test cases, $(echo "$fx" | tail -1)" || { bad "fixup.py (exit $rc):"; echo "$fx" | grep -E 'FAIL|NOT A|CLAIMED|rror' | head -12 | sed 's/^/    /'; }
# ---- every run (~3 min): the port-row guard (scripts/test-portguard.sh: a behaviour change of an attempt with a port row is rejected,
# a harmless one stands, an unchanged one does nothing) ----
# from the test worktree at the fixture commit (its pguard row, scripts/tb_fixture.py): the real tree has no open row left once the
# queue is matched out (2026-12-28); test-portguard.sh makes its own worktree from that checkout's HEAD
pg=$(rtc pg); rc=$(cat "$RTC/pg.rc" 2>/dev/null || echo noresult)
case $rc in 0) ok "port guard: $(echo "$pg" | grep -c 'PASS:') checks";; 3) echo "  note: ${pg##*# }";; *) bad "port guard (exit $rc):"; echo "$pg" | grep FAIL | head -8 | sed 's/^/    /';; esac
# ---- full runs only (~9 min): matched fight-path C built natively against the original MIPS (scripts/native_fight.sh, config/native_fightpath.txt;
#      docs/PORT.md 'Native checks'): a differing function or a build/route failure fails the run; skipped without port/local.cfg ----
if [ "$TB_GROUPS" = all ]; then
  nf=$(rtc nf); rc=$(cat "$RTC/nf.rc" 2>/dev/null || echo noresult)
  case $rc in 0) ok "native fight: $(echo "$nf" | grep -c '^nativediff:') routes, $(echo "$nf" | grep '^nativediff:' | sed 's/^nativediff: //' | paste -sd';')";;
    3) echo "  note: ${nf##*# }";;
    1) bad "native fight: a matched function behaves differently natively:"; echo "$nf" | grep -E 'DIFF|first difference' | head -12 | sed 's/^/    /';;
    *) bad "native fight (exit $rc):"; echo "$nf" | tail -8 | sed 's/^/    /';; esac
fi
# ---- full runs, and quick runs whose change touched scripts/hwfloat/, ee.py or config/hwfloat_known.tsv (~5 s): the hardware float
#      harness's self-check (scripts/hwfloat/selfcheck.py: case-list hash as recorded, address scan clean, ee.py vs the stored PCSX2
#      result giving the recorded counts; exit 3 = a local prerequisite missing, a note) ----
if [ "$TB_GROUPS" = all ] || grep -qx hwfloat "$ROOT/build/test-batch/selfchecks" 2>/dev/null; then
  hf=$(python3 -I scripts/hwfloat/selfcheck.py 2>&1); rc=$?
  case $rc in 0) ok "hwfloat selfcheck: ${hf##*# hwfloat selfcheck: }";; 3) echo "  note: ${hf##*# }";; *) bad "hwfloat selfcheck (exit $rc):"; echo "$hf" | grep '^FAIL' | head -10 | sed 's/^/    /';; esac
fi
# ---- every run: generated files of the real tree against their inputs (scripts/regen_check.sh: splat.yaml, symbol_addrs.txt; a merge must regenerate them) ----
rg=$(scripts/regen_check.sh 2>&1); rc=$?
[ $rc = 0 ] && ok "regen check: ${rg##*# regen check: }" || { bad "regen check (exit $rc): generated files stale:"; echo "$rg" | head -12 | sed 's/^/    /'; }
if [ $KEEP = 0 ]; then git worktree remove --force "$WT" 2>/dev/null || rm -rf "$WT"; git worktree prune; else echo "kept $WT"; fi
[ -s "$BASE/timeouts" ] && bad "$(grep -c . "$BASE/timeouts") call(s) timed out: $(tr '\n' ';' < "$BASE/timeouts" | cut -c1-200)"
if [ $fail = 0 ] && [ "$TB_GROUPS" = all ]; then echo "$(git -C "$ROOT" rev-parse HEAD) $(date +%F)" > "$BASE/last_full.txt"; fi
LF=$(cat "$BASE/last_full.txt" 2>/dev/null)
if [ "$TB_GROUPS" = all ]; then [ $fail = 0 ] && echo "ALL PASS (full suite)" || echo "SOME FAILED"
else [ $fail = 0 ] && echo "ALL PASS (quick: $TB_GROUPS)" || echo "SOME FAILED (quick: $TB_GROUPS)"
  echo "full suite last passed: ${LF:-never}. Run scripts/test-batch.sh --full before merging tool changes to master, and weekly"
  [ -n "$LF" ] && [ $(( ($(date +%s) - $(date -d "${LF#* }" +%s)) / 86400 )) -ge 7 ] && echo "!!!!!! the last full pass is a week old or more: run scripts/test-batch.sh --full !!!!!!"
fi
exit $fail
