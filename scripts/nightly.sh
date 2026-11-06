#!/usr/bin/env bash
# Nightly run as a systemd user unit (survives closing the terminal):  scripts/nightly.sh start [N] [HOURS] | stop | follow | status
# HOURS (default 10) is the overall runtime cap (overnight.sh MAX_RUNTIME), including sleeps for usage limits.
# Also available as make nightly-start [N=150] [HOURS=10] / nightly-stop / nightly-follow / nightly-status (these are allowed while a batch runs).
# The unit is kofxi-batch (--collect, so a finished/failed unit is garbage-collected and the name can be reused), PATH is set explicitly
# (user units do not inherit the shell PATH), and systemd-inhibit keeps the machine from sleeping while it runs.
# Run `loginctl enable-linger $USER` once so the unit also survives logging out.
set -u
cd "$(dirname "$0")/.." || exit 1
UNIT=kofxi-batch
case "${1:-}" in
  start)
    N=${2:-150}; HOURS=${3:-10}
    [[ "$N" =~ ^[0-9]+$ ]] && [ "$N" -gt 0 ] || { echo "N must be a positive integer (got '$N')"; exit 2; }
    [[ "$HOURS" =~ ^[0-9]+([.][0-9]+)?$ ]] && awk -v h="$HOURS" 'BEGIN{exit !(h > 0)}' || { echo "HOURS must be a positive number (got '$HOURS')"; exit 2; }
    RUNTIME=$(awk -v h="$HOURS" 'BEGIN{printf "%d", h * 3600}')
    if systemctl --user is-active --quiet "$UNIT"; then echo "$UNIT is already running (scripts/nightly.sh follow)"; exit 9; fi
    systemctl --user reset-failed "$UNIT" 2>/dev/null
    PATHV="$HOME/.local/bin:$HOME/.cargo/bin:/usr/local/bin:/usr/bin:/bin"
    systemd-run --user --collect --unit="$UNIT" --description="KOF XI overnight matching" --working-directory="$PWD" \
      --setenv=PATH="$PATHV" --setenv=HOME="$HOME" --setenv=MAX_RUNTIME="$RUNTIME" \
      systemd-inhibit --what=sleep:idle --who=kofxi-batch --why="overnight matching batch" scripts/overnight.sh "$N"
    echo "started $UNIT (N=$N, runtime cap ${HOURS} h = ${RUNTIME} s). follow: scripts/nightly.sh follow   stop: scripts/nightly.sh stop   progress: make status" ;;
  stop)   # note the request in both logs first (batch.sh and overnight.sh log the signal itself when they receive it)
          systemctl --user is-active --quiet "$UNIT" && for f in "$(ls -t logs/overnight-*.log 2>/dev/null | head -1)" "$(ls -t logs/batch-*.txt 2>/dev/null | head -1)"; do
            [ -n "$f" ] && echo "$(date '+%F %T') nightly.sh stop: SIGTERM requested for $UNIT" >> "$f"; done
          systemctl --user stop "$UNIT" && echo "stopped $UNIT (an item in progress is recovered by the next batch's pre-flight)" ;;
  follow) exec journalctl --user -u "$UNIT" -f -n 40 ;;
  status) systemctl --user status "$UNIT" --no-pager 2>&1 | head -12; ls -t logs/overnight-*.log 2>/dev/null | head -1 | xargs -r tail -n 5; python3 -I scripts/progress.py --ro ;;
  *) echo "usage: scripts/nightly.sh start [N] [HOURS] | stop | follow | status"; exit 2 ;;
esac
