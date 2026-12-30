#!/usr/bin/env bash
# Unattended nightly driver: scripts/overnight.sh [N] (default 150)
# Loops `scripts/batch.sh N`; each round first runs `batch.sh --tier retry N` when retry rows exist, then `batch.sh <rest of N>` (todo), then,
# once todo and retry are empty, `batch.sh --tier parked <rest>` (parked phase), and when that is done too `batch.sh --tier naming <rest>`,
# then `batch.sh --tier members <rest>` (struct member names), then `--tier struct` and `--tier permclean` (readability tiers, each
# up to tonight's cap: NAMING_NIGHT 3 bundles, STRUCT_NIGHT 0 files (held until its files are consolidated), PERMCLEAN_NIGHT 10 functions). On exit 7 (usage limit) it parses "resets [Mon D, ]H[:MM]am|pm (Australia/Melbourne)" from the newest item log,
# sleeps until 5 minutes after that time, and restarts. Exit 10 (claude sign-in/auth failure, scripts/authcheck.py) stops at once with a loud line: no sleep, no restart.
# If that time is past the runtime cap (e.g. the weekly limit), it does not stop: it keeps
# the permuter worker on the parked tier until the cap (scripts/permute_only.sh, no Claude calls; the next pre-flight ports score-0 results).
# Exit 0 with every tier empty (todo, retry, this phase's parked rows, naming and member bundles) and time left on the cap: the same
# permuter-only fallback until the cap instead of stopping. Exit 0 with work left (N used up) stops; so does any other code (3 dirty/verify,
# 4, 5, 6 infra, 8 timeout, 9 locked).
# Limits: MAX_RUNTIME seconds (default 36000 = 10 h) and MAX_RESTARTS (default 6). Log: logs/overnight-<stamp>.log.
# Run it detached with `scripts/nightly.sh start [N]` (make nightly-start): unit kofxi-batch, --collect, explicit PATH, systemd-inhibit.
#   watch: make nightly-follow | tail -f logs/overnight-*.log     stop: make nightly-stop     state: make nightly-status
# (without lingering, a user unit ends at logout: run `loginctl enable-linger $USER` once.)
set -u
cd "$(dirname "$0")/.." || exit 1
N=${1:-150}
MAX_RUNTIME=${MAX_RUNTIME:-36000}; MAX_RESTARTS=${MAX_RESTARTS:-6}; MARGIN=${MARGIN:-300}
STAMP=$(date +%Y%m%d-%H%M%S); OLOG=logs/overnight-$STAMP.log; mkdir -p logs
START=$(date +%s); restarts=0
# SIGTERM (systemctl stop) / SIGINT: log which item was in progress straight to the log file, pass the signal on, exit 143/130 (never restarts)
on_sig() {
  trap '' PIPE; local item; item=$(grep -h '^\[[0-9]*/[0-9]*\] 0x' "$(ls -t logs/batch-*.txt 2>/dev/null | head -1)" 2>/dev/null | tail -1)
  echo "$(date '+%F %T') stopped by signal $1 during ${item:-no item} (overnight $STAMP)" >> "$OLOG"
  kill -TERM "${bpid:-0}" 2>/dev/null; wait "${bpid:-0}" 2>/dev/null; exit "$2"
}
trap 'on_sig TERM 143' TERM; trap 'on_sig INT 130' INT
log() { echo "$(date '+%F %T') $*" | tee -a "$OLOG"; }

# print the epoch to wake at (reset time + MARGIN), or nothing if no reset line is found in the log
reset_epoch() {
  python3 -I - "$1" "$MARGIN" <<'PY'
import re, sys, datetime as dt
from zoneinfo import ZoneInfo
txt = open(sys.argv[1], errors="replace").read()
ms = list(re.finditer(r"resets\s+(?:([A-Z][a-z]{2})\s+(\d{1,2}),\s*)?(\d{1,2})(?::(\d{2}))?\s*([ap]m)\s*\(([^)]+)\)", txt, re.I))
if not ms: sys.exit(0)
mon, day, h, mi, ap, tz = ms[-1].groups()
tz = ZoneInfo(tz); now = dt.datetime.now(tz)
h = int(h) % 12 + (12 if ap.lower() == "pm" else 0); mi = int(mi or 0)
t = now.replace(hour=h, minute=mi, second=0, microsecond=0)
if mon:
    t = t.replace(month=dt.datetime.strptime(mon, "%b").month, day=int(day))
    if t < now - dt.timedelta(days=1): t = t.replace(year=t.year + 1)
elif t <= now: t += dt.timedelta(days=1)
print(int((t + dt.timedelta(seconds=int(sys.argv[2]))).timestamp()))
PY
}

export KOFXI_NIGHTLY=1   # batch.sh starts the permuter worker only under this driver
log "overnight $STAMP: batch.sh $N, max runtime ${MAX_RUNTIME}s, max restarts $MAX_RESTARTS"
run_batch() {   # run_batch ARGS... : one batch.sh, background + wait so the signal trap runs at once; sets code
  ( set -o pipefail; scripts/batch.sh "$@" 2>&1 | tee -a "$OLOG" ) & bpid=$!; wait "$bpid"; code=$?
}
# permuter only (no Claude calls) for the rest of the runtime cap, then stop: permute_rest REASON
permute_rest() {
  local left=$((START + MAX_RUNTIME - $(date +%s))); [ -n "${PERMUTE_ONLY_MAX:-}" ] && [ "$left" -gt "$PERMUTE_ONLY_MAX" ] && left=$PERMUTE_ONLY_MAX   # PERMUTE_ONLY_MAX: test-batch.sh only
  log "$1: permuter only (no Claude calls) for the remaining $((left / 60)) min"
  if [ "$left" -gt 0 ]; then ( scripts/permute_only.sh "$left" 2>&1 | tee -a "$OLOG" ) & bpid=$!; wait "$bpid"; fi
  log "stopping: runtime cap reached (permuter-only time used)"
  code=0   # a normal cap stop: exit 0, not the last batch.sh code (the 7 of the usage limit that led here)
}
# readability tiers' per-night caps (user decision 2026-12-28: start small, raise after the first morning's review): naming
# bundles (40 names each), struct files, permclean functions. Counted as this run's `<tier>: ` commits since START, so a
# restart after a usage limit keeps the night's count.
# STRUCT_NIGHT 0 (user decision 2026-12-29): the struct tier waits until the files it works on are consolidated (docs/CONSOLIDATION.md)
NAMING_NIGHT=${NAMING_NIGHT:-3}; STRUCT_NIGHT=${STRUCT_NIGHT:-0}; PERMCLEAN_NIGHT=${PERMCLEAN_NIGHT:-10}   # raised 2026-12-30 after the user's review (was 1 and 5)
night_count() { git log --since="@$START" --format=%s | grep -c "^$1: "; }
cap_left() { local c; c=$(night_count "$1"); echo $(( $2 - c )); }
tier_open() {   # tier_open TIER TOOL CAP: items left and tonight's cap not reached
  [ "$(python3 -I "$2" peek)" != none ] && [ "$(cap_left "$1" "$3")" -gt 0 ]
}
all_empty() {   # every tier of config/nightly_tiers.tsv empty (or at tonight's cap): nothing for Claude to do until a new phase, new bundles or the next night
  local t pk cap em
  [ -f config/nightly_tiers.tsv ] || { log "config/nightly_tiers.tsv missing: tiers not known, not treated as empty"; return 1; }
  while IFS=$'\t' read -r t pk cap em; do
    case $t in ''|'#'*) continue;; esac
    [ "$(eval "$pk" </dev/null)" = none ] && continue
    [ "$cap" != - ] && [ "$(cap_left "$t" "${!cap}")" -le 0 ] && continue
    return 1
  done < config/nightly_tiers.tsv
  return 0
}
tier_names() { grep -v '^#' config/nightly_tiers.tsv 2>/dev/null | cut -f1 | paste -sd, | sed 's/,/, /g'; }
# items the newest batch summary started ([i/N] lines)
items_run() { grep -c '^\[[0-9]*/[0-9]*\] 0x' "$(ls -t logs/batch-*.txt 2>/dev/null | head -1)" 2>/dev/null || echo 0; }
while :; do
  # each round (the first start and every restart after a usage limit): retry-tier rows first (Opus first), then the rest of the queue
  # (todo, then any retry rows added meanwhile); the two passes share the N budget.
  left=$N; code=0
  if [ "$(python3 -I scripts/fn.py peek --tier retry)" != none ]; then
    log "round: retry tier first ($(python3 -I scripts/progress.py --ro 2>/dev/null | grep -o '[0-9]* retry' | head -1))"
    run_batch --tier retry "$N"; log "batch.sh --tier retry exited $code"
    [ "$code" -eq 0 ] && left=$((N - $(items_run)))
  fi
  if [ "$code" -eq 0 ] && [ "$left" -gt 0 ] && [ "$(python3 -I scripts/fn.py peek)" != none ]; then
    run_batch "$left"; log "batch.sh exited $code"; [ "$code" -eq 0 ] && left=$((left - $(items_run)))
  fi
  # parked phase: todo and retry are empty -> the parked tier (one Opus attempt per parked row per phase, closest first) with what is left of N
  if [ "$code" -eq 0 ] && [ "$left" -gt 0 ] && [ "$(python3 -I scripts/fn.py peek)" = none ] && [ "$(python3 -I scripts/fn.py peek --tier parked)" != none ]; then
    log "round: todo and retry empty, parked tier (phase $(python3 -I scripts/fn.py parked-phase))"
    run_batch --tier parked "$left"; log "batch.sh --tier parked exited $code"; [ "$code" -eq 0 ] && left=$((left - $(items_run)))
  fi
  # naming phase: nothing left to match (todo, retry and this phase's parked rows done) -> naming-tier bundles (scripts/naming.py) with what is left of N
  if [ "$code" -eq 0 ] && [ "$left" -gt 0 ] && [ "$(python3 -I scripts/fn.py peek)" = none ] && [ "$(python3 -I scripts/fn.py peek --tier retry)" = none ] \
     && [ "$(python3 -I scripts/fn.py peek --tier parked)" = none ] && tier_open naming scripts/naming.py "$NAMING_NIGHT"; then
    nn=$(cap_left naming "$NAMING_NIGHT"); [ "$nn" -gt "$left" ] && nn=$left
    log "round: nothing left to match, naming tier ($(python3 -I scripts/naming.py status); tonight's cap: $nn of $NAMING_NIGHT bundles left)"
    run_batch --tier naming "$nn"; log "batch.sh --tier naming exited $code"
    [ "$code" -eq 0 ] && left=$((left - $(grep -c '^\[[0-9]*/[0-9]*\] naming bundle' "$(ls -t logs/batch-*.txt 2>/dev/null | head -1)" 2>/dev/null || echo 0)))
  fi
  # member naming phase: function naming bundles done too -> struct member bundles (scripts/membername.py) with what is left of N
  if [ "$code" -eq 0 ] && [ "$left" -gt 0 ] && [ "$(python3 -I scripts/fn.py peek)" = none ] && [ "$(python3 -I scripts/fn.py peek --tier retry)" = none ] \
     && [ "$(python3 -I scripts/fn.py peek --tier parked)" = none ] && [ "$(python3 -I scripts/naming.py peek)" = none ] && [ "$(python3 -I scripts/membername.py peek)" != none ]; then
    log "round: function naming done, member naming tier ($(python3 -I scripts/membername.py status))"
    run_batch --tier members "$left"; log "batch.sh --tier members exited $code"
  fi
  # readability phases (after the matching and naming work): struct fields (scripts/structtier.py), then permuter cleanup
  # (scripts/permcleantier.py), each up to tonight's cap; one item each per batch.sh item, the gate commits `<tier>: UNIT ...`
  for rt in struct permclean; do
    case $rt in struct) rtool=scripts/structtier.py; rcap=$STRUCT_NIGHT;; permclean) rtool=scripts/permcleantier.py; rcap=$PERMCLEAN_NIGHT;; esac
    if [ "$code" -eq 0 ] && [ "$left" -gt 0 ] && [ "$(python3 -I scripts/fn.py peek)" = none ] && [ "$(python3 -I scripts/fn.py peek --tier retry)" = none ] \
       && [ "$(python3 -I scripts/fn.py peek --tier parked)" = none ] && tier_open "$rt" "$rtool" "$rcap"; then
      nn=$(cap_left "$rt" "$rcap"); [ "$nn" -gt "$left" ] && nn=$left
      log "round: $rt tier ($(python3 -I $rtool status); tonight's cap: $nn of $rcap left)"
      run_batch --tier "$rt" "$nn"; log "batch.sh --tier $rt exited $code"
      [ "$code" -eq 0 ] && left=$((left - $(grep -c "^\[[0-9]*/[0-9]*\] $rt item" "$(ls -t logs/batch-*.txt 2>/dev/null | head -1)" 2>/dev/null || echo 0)))
    fi
  done
  if [ "$code" -eq 10 ]; then log "!!!!!! STOPPING: claude sign-in/auth failure (batch.sh exit 10; see the batch log above). Not a usage limit, so no sleep or restart. Run \`claude auth login\` or set up the long-lived token (docs/TOOLS.md 'Sign-in for the nightly unit'), then start again !!!!!!"; break; fi
  # re-eligibility rule 3 (2026-12-23): every tier empty with time left -> once per run a new `auto` parked phase if the current one is at least
  # PARKED_PHASE_DAYS (7) old; it reopens rows whose last parked attempt was a gain. If it opens no row, the phase file is put back.
  if [ "$code" -eq 0 ] && [ "${auto_phase:-0}" = 0 ] && [ $(( $(date +%s) - START )) -lt "$MAX_RUNTIME" ] && all_empty; then
    auto_phase=1; old=$(python3 -I scripts/fn.py parked-phase)
    if am=$(python3 -I scripts/fn.py parked-phase auto 2>&1); then
      if [ "$(python3 -I scripts/fn.py peek --tier parked)" != none ]; then
        git add config/parked_phase.txt && git commit -q -m "parked: phase $am (automatic: every tier empty, phase $old was at least ${PARKED_PHASE_DAYS:-7} days old; reopens rows whose last parked attempt was a gain)" \
          && { log "every tier empty: automatic parked phase $am (rows whose last attempt was a gain)"; continue; }
        log "automatic parked phase: commit failed"; git checkout -q -- config/parked_phase.txt
      else git checkout -q -- config/parked_phase.txt; log "automatic parked phase: no row would be reopened (none with a gain), phase $old kept"; fi
    else log "automatic parked phase: $am"; fi
  fi
  if [ "$code" -eq 0 ] && [ $(( $(date +%s) - START )) -lt "$MAX_RUNTIME" ] && all_empty; then permute_rest "every tier empty or at tonight's cap ($(tier_names); parked phase $(python3 -I scripts/fn.py parked-phase)) with time left on the cap"; break; fi
  [ "$code" -eq 7 ] || { log "stopping: exit $code (0 = done; anything but 7 needs a look)"; break; }
  if [ "$restarts" -ge "$MAX_RESTARTS" ]; then log "stopping: $MAX_RESTARTS restarts used"; break; fi
  ilog=$(ls -t logs/2*.txt 2>/dev/null | grep -v '\.verify$' | head -1)   # the newest item log (a function, naming bundle, struct or permclean item)
  wake=$(reset_epoch "$ilog")
  if [ -z "$wake" ]; then log "stopping: exit 7 but no 'resets ...' line in $ilog (not a usage limit?)"; break; fi
  now=$(date +%s)
  if [ $((wake - START)) -gt "$MAX_RUNTIME" ]; then
    permute_rest "usage limit resets $(date -d @"$wake" '+%F %T'), past the runtime cap"; break
  fi
  restarts=$((restarts + 1)); log "usage limit ($(grep -h -o -i 'resets[^·]*' "$ilog" | tail -1)); sleeping until $(date -d @"$wake" '+%F %T') (restart $restarts/$MAX_RESTARTS)"
  [ "$wake" -gt "$now" ] && sleep $((wake - now))
  if [ $(( $(date +%s) - START )) -gt "$MAX_RUNTIME" ]; then log "stopping: max runtime reached"; code=0; break; fi   # a normal cap stop: exit 0
done
python3 -I scripts/progress.py --ro 2>&1 | tail -3 | tee -a "$OLOG"
# exit: 0 for a finished run or a normal runtime-cap stop; otherwise the code that stopped it (10 auth, 7 restarts used or no
# reset line, anything else from batch.sh)
exit "$code"
