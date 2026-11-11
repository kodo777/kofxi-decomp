#!/usr/bin/env bash
# Permuter-only run: scripts/permute_only.sh SECONDS
# Keeps one permuter worker (scripts/permute_all.sh: its queue, then the parked tier) running until SECONDS have passed, then stops it.
# No Claude calls and no git writes; score-0 outputs are ported by the next batch pre-flight (scripts/permport.py) as usual.
# Used by overnight.sh when a usage limit resets after the runtime cap (e.g. the weekly limit), and by the kofxi-permute unit
# (make permute-start HOURS=n, scripts/nightly.sh). The compiles go through scripts/gap.sh (fixed environment and path), as in a batch.
# Environment: PERM_H (2), PERM_JOBS (3), PERM_PARKED_H (3) as in batch.sh; PERMUTE_LOG (append the output there too);
# PERMUTE_WORKER (default scripts/permute_all.sh; test-batch.sh passes a stub).
set -u
cd "$(dirname "$0")/.." || exit 1
SECS=${1:?usage: scripts/permute_only.sh SECONDS}
[[ "$SECS" =~ ^[0-9]+$ ]] || { echo "SECONDS must be a whole number (got '$SECS')"; exit 2; }
WORKER=${PERMUTE_WORKER:-scripts/permute_all.sh}
PERM_H=${PERM_H:-2}; PERM_JOBS=${PERM_JOBS:-3}; PERM_PARKED_H=${PERM_PARKED_H:-3}
END=$(( $(date +%s) + SECS )); export PERMUTE_ONLY_END=$END   # permute_all.sh keeps its parked tier going until then
[ -n "${PERMUTE_LOG:-}" ] && { mkdir -p "$(dirname "$PERMUTE_LOG")"; exec > >(tee -a "$PERMUTE_LOG") 2>&1; }
say() { echo "$(date '+%F %T') permute-only: $*"; }
mine() { local p; for p in $(pgrep -f "$WORKER"); do [ "$(readlink "/proc/$p/cwd" 2>/dev/null)" = "$PWD" ] && echo "$p"; done; }   # this checkout's worker only
tree() { local c; for c in $(pgrep -P "$1"); do tree "$c"; done; echo "$1"; }
stop_worker() { local p; for p in $(mine); do kill -TERM $(tree "$p") 2>/dev/null; done; }
trap 'say "signal: stopping the worker"; stop_worker; exit 143' TERM INT
if [ -n "$(mine)" ]; then
  say "worker already running; keeping it until $(date -d @"$END" '+%F %T')"
else
  if [ -z "${PERMUTE_WORKER:-}" ] && [ ! -x tools/dl/permuter/venv/bin/python ]; then say "permuter not installed (tools/dl/permuter, docs/TOOLS.md): nothing to do"; exit 0; fi
  PARKED_H=$PERM_PARKED_H nohup "$WORKER" "$PERM_H" "$PERM_JOBS" >/dev/null 2>&1 &
  say "worker started (parked tier ${PERM_PARKED_H} h/item, $PERM_JOBS jobs) until $(date -d @"$END" '+%F %T')"
fi
while [ "$(date +%s)" -lt "$END" ]; do
  [ -n "$(mine)" ] || { say "worker finished: nothing left to permute"; exit 0; }
  r=$((END - $(date +%s))); [ "$r" -gt 15 ] && r=15; [ "$r" -gt 0 ] && { sleep "$r" & wait $!; }
done
say "runtime cap reached: stopping the worker (an item cut short is not marked tried; its outputs stay for permport)"
stop_worker
exit 0
