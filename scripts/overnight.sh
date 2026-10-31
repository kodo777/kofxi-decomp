#!/usr/bin/env bash
# Unattended nightly driver: scripts/overnight.sh [N] (default 150)
# Loops `scripts/batch.sh N`. On exit 7 (usage limit) it parses "resets [Mon D, ]H[:MM]am|pm (Australia/Melbourne)" from the newest item log,
# sleeps until 5 minutes after that time, and restarts. Stops on exit 0 or any other code (3 dirty/verify, 4, 5, 6 infra, 8 timeout, 9 locked).
# Limits: MAX_RUNTIME seconds (default 36000 = 10 h) and MAX_RESTARTS (default 6). Log: logs/overnight-<stamp>.log.
# Survives closing the terminal:  systemd-run --user --unit=kofxi-overnight --working-directory="$PWD" scripts/overnight.sh 150
#   watch:  journalctl --user -u kofxi-overnight -f   or   tail -f logs/overnight-*.log     stop:  systemctl --user stop kofxi-overnight
# (without lingering, a user unit ends at logout: run `loginctl enable-linger $USER` once.)
set -u
cd "$(dirname "$0")/.." || exit 1
N=${1:-150}
MAX_RUNTIME=${MAX_RUNTIME:-36000}; MAX_RESTARTS=${MAX_RESTARTS:-6}; MARGIN=${MARGIN:-300}
STAMP=$(date +%Y%m%d-%H%M%S); OLOG=logs/overnight-$STAMP.log; mkdir -p logs
START=$(date +%s); restarts=0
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

log "overnight $STAMP: batch.sh $N, max runtime ${MAX_RUNTIME}s, max restarts $MAX_RESTARTS"
while :; do
  scripts/batch.sh "$N" 2>&1 | tee -a "$OLOG"; code=${PIPESTATUS[0]}
  log "batch.sh exited $code"
  [ "$code" -eq 7 ] || { log "stopping: exit $code (0 = done; anything but 7 needs a look)"; break; }
  if [ "$restarts" -ge "$MAX_RESTARTS" ]; then log "stopping: $MAX_RESTARTS restarts used"; break; fi
  ilog=$(ls -t logs/2*-0x*.txt 2>/dev/null | head -1)
  wake=$(reset_epoch "$ilog")
  if [ -z "$wake" ]; then log "stopping: exit 7 but no 'resets ...' line in $ilog (not a usage limit?)"; break; fi
  now=$(date +%s)
  if [ $((wake - START)) -gt "$MAX_RUNTIME" ]; then log "stopping: wake time $(date -d @"$wake" '+%F %T') is past the max runtime"; break; fi
  restarts=$((restarts + 1)); log "usage limit ($(grep -h -o -i 'resets[^·]*' "$ilog" | tail -1)); sleeping until $(date -d @"$wake" '+%F %T') (restart $restarts/$MAX_RESTARTS)"
  [ "$wake" -gt "$now" ] && sleep $((wake - now))
  if [ $(( $(date +%s) - START )) -gt "$MAX_RUNTIME" ]; then log "stopping: max runtime reached"; break; fi
done
python3 -I scripts/progress.py --ro 2>&1 | tail -3 | tee -a "$OLOG"
exit "$code"
