#!/usr/bin/env bash
# Permuter-only run: scripts/permute_only.sh SECONDS
# Keeps one permuter worker (scripts/permute_all.sh: its queue, then the parked tier) running until SECONDS have passed, then stops it.
# No Claude calls; score-0 outputs are ported by the next batch pre-flight (scripts/permport.py) as usual. Before the workers start, the colouring
# tier (scripts/colortier.py, CPU only: colorsolve suggestions applied to register-only rows, a verified match committed `match: ... via colortier`)
# runs for COLOR_TIER_MIN minutes at most (default 20, 0 skips; only on a clean tree with no batch running); its only git writes are those commits.
# Used by overnight.sh when a usage limit resets after the runtime cap (e.g. the weekly limit), and by the kofxi-permute unit
# (make permute-start HOURS=n, scripts/nightly.sh). The compiles go through scripts/gap.sh (fixed environment and path), as in a batch.
# Environment: PERM_H (2), PERM_JOBS (3), PERM_PARKED_H (0.5), PERM_PARKED_H2 (2) as in batch.sh; PERMUTE_LOG (append the output there too);
# PERM_PAR: functions permuted in parallel (default PERM_JOBS / 4 when PERM_JOBS >= 8, else 1), each worker gets PERM_JOBS / PERM_PAR jobs.
# Most score-0 results come early (2026-12-06, summary.txt: 47 of 66 within 5 min at -j3, 54 within 15 min), so more functions at once
# find more of them per hour than more jobs on one function;
# PERMUTE_WORKER (default scripts/permute_all.sh; test-batch.sh passes a stub).
set -u
cd "$(dirname "$0")/.." || exit 1
SECS=${1:?usage: scripts/permute_only.sh SECONDS}
[[ "$SECS" =~ ^[0-9]+$ ]] || { echo "SECONDS must be a whole number (got '$SECS')"; exit 2; }
WORKER=${PERMUTE_WORKER:-scripts/permute_all.sh}
PERM_H=${PERM_H:-2}; PERM_JOBS=${PERM_JOBS:-3}; PERM_PARKED_H=${PERM_PARKED_H:-0.5}; PERM_PARKED_H2=${PERM_PARKED_H2:-2}
PAR=${PERM_PAR:-$(( PERM_JOBS >= 8 ? PERM_JOBS / 4 : 1 ))}; [ "$PAR" -ge 1 ] || PAR=1; WJ=$(( PERM_JOBS / PAR )); [ "$WJ" -ge 1 ] || WJ=1
END=$(( $(date +%s) + SECS )); export PERMUTE_ONLY_END=$END   # permute_all.sh keeps its parked tier going until then
[ -n "${PERMUTE_LOG:-}" ] && { mkdir -p "$(dirname "$PERMUTE_LOG")"; exec > >(tee -a "$PERMUTE_LOG") 2>&1; }
say() { echo "$(date '+%F %T') permute-only: $*"; }
mine() { local p; for p in $(pgrep -f "$WORKER"); do [ "$(readlink "/proc/$p/cwd" 2>/dev/null)" = "$PWD" ] && echo "$p"; done; }   # this checkout's worker only
tree() { local c; for c in $(pgrep -P "$1"); do tree "$c"; done; echo "$1"; }
stop_worker() {   # TERM the worker tree, wait up to 10 s for it to exit, then KILL what is left
  local p ps="" i; for p in $(mine); do ps="$ps $(tree "$p")"; done; [ -n "$ps" ] || return 0
  kill -TERM $ps 2>/dev/null
  alive() { local q; for q in $ps; do kill -0 "$q" 2>/dev/null && return 0; done; return 1; }
  for i in $(seq 20); do alive || return 0; sleep 0.5; done
  kill -KILL $ps 2>/dev/null; return 0
}
trap 'say "signal: stopping the worker"; stop_worker; exit 143' TERM INT
if [ "${COLOR_TIER_MIN:-20}" != 0 ] && [ -z "$(mine)" ]; then
  bl=$(cut -d' ' -f1 build/batch.lock 2>/dev/null)
  if [ -n "$bl" ] && kill -0 "$bl" 2>/dev/null; then say "colouring tier skipped: a batch is running"
  elif [ -n "$(git status --porcelain --untracked-files=no)" ]; then say "colouring tier skipped: tree not clean"
  else
    say "colouring tier (at most ${COLOR_TIER_MIN:-20} min)"
    python3 -I scripts/portfixes.py baseline 2>&1 | sed 's/^/    /'   # port-fixes list around the tier's commits (scripts/portfixes.py, as batch.sh)
    ${COLORTIER:-python3 -I scripts/colortier.py} --max-min "${COLOR_TIER_MIN:-20}" 2>&1 | sed 's/^/    colortier: /'
    [ "${PIPESTATUS[0]}" -eq 3 ] && { say "colortier could not restore the tree or image: not starting the permuter"; exit 3; }
    [ -z "$(git status --porcelain --untracked-files=no)" ] && { python3 -I scripts/portfixes.py record colortier 2>&1 | sed 's/^/    /'; }
  fi
fi
if [ -n "$(mine)" ]; then
  say "worker already running; keeping it until $(date -d @"$END" '+%F %T')"
else
  if [ -z "${PERMUTE_WORKER:-}" ] && [ ! -x tools/dl/permuter/venv/bin/python ]; then say "permuter not installed (tools/dl/permuter, docs/TOOLS.md): nothing to do"; exit 0; fi
  for i in $(seq "$PAR"); do PARKED_H=$PERM_PARKED_H PARKED_H2=$PERM_PARKED_H2 nohup "$WORKER" "$PERM_H" "$WJ" >/dev/null 2>&1 & sleep 1; done
  say "$PAR worker(s) started, $WJ jobs each (parked tier ${PERM_PARKED_H} h first turn, ${PERM_PARKED_H2} h second) until $(date -d @"$END" '+%F %T')"
fi
while [ "$(date +%s)" -lt "$END" ]; do
  [ -n "$(mine)" ] || { say "workers finished: nothing left to permute"; exit 0; }
  r=$((END - $(date +%s))); [ "$r" -gt 15 ] && r=15; [ "$r" -gt 0 ] && { sleep "$r" & wait $!; }
done
say "runtime cap reached: stopping the worker (an item cut short is not marked tried; its outputs stay for permport)"
stop_worker
exit 0
