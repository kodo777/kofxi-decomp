#!/usr/bin/env bash
# Nightly run as a systemd user unit (survives closing the terminal):  scripts/nightly.sh start [N] [HOURS] | stop | follow | status
# Permuter only (no batch, no Claude calls; for days when the allowance is exhausted):  scripts/nightly.sh permute-start [HOURS] [JOBS] | permute-stop
#   unit kofxi-permute runs scripts/permute_only.sh for HOURS (default 10) with JOBS permuter jobs (default 3; >= 8: JOBS/4 functions in parallel
#   at -j4), log logs/permute-<stamp>.log; the next batch pre-flight ports score-0 results.
# HOURS (default 10) is the overall runtime cap (overnight.sh MAX_RUNTIME), including sleeps for usage limits.
# Also available as make nightly-start [N=150] [HOURS=10] / nightly-stop / nightly-follow / nightly-status (these are allowed while a batch runs).
# The unit is kofxi-batch (--collect, so a finished/failed unit is garbage-collected and the name can be reused), PATH is set explicitly
# (user units do not inherit the shell PATH), and systemd-inhibit keeps the machine from sleeping while it runs.
# Run `loginctl enable-linger $USER` once so the unit also survives logging out.
# Sign-in: start checks `claude auth status` (scripts/authcheck.py; refuses with exit 10 if signed out, warns if it ends within 3 days). If
#   ~/.config/kofxi/claude.env (KOFXI_CLAUDE_ENV) exists it is the unit's EnvironmentFile: CLAUDE_CODE_OAUTH_TOKEN=<token from `claude setup-token`>.
set -u
cd "$(dirname "$0")/.." || exit 1
# permuter turn lengths (hours, decimals allowed; batch.sh/permute_all.sh defaults 0.5 and 2): passed into the unit when set,
# e.g. PERM_PARKED_H=1 make nightly-start; the readability tiers' nightly caps the same way (STRUCT_NIGHT=5 make nightly-start)
PENV=(); for v in PERM_PARKED_H PERM_PARKED_H2 NAMING_NIGHT STRUCT_NIGHT PERMCLEAN_NIGHT; do x=${!v:-}; [ -z "$x" ] && continue
  [[ "$x" =~ ^[0-9]+(\.[0-9]+)?$ ]] || { echo "$v must be a number of hours (got '$x')"; exit 2; }; PENV+=(--setenv=$v="$x"); done
UNIT=kofxi-batch; PUNIT=kofxi-permute
TOKENF=${KOFXI_CLAUDE_ENV:-$HOME/.config/kofxi/claude.env}   # optional: CLAUDE_CODE_OAUTH_TOKEN=<token from `claude setup-token`>, mode 600
PATHV="$HOME/.local/bin:$HOME/.cargo/bin:/usr/local/bin:/usr/bin:/bin"
hours() { [[ "$1" =~ ^[0-9]+([.][0-9]+)?$ ]] && awk -v h="$1" 'BEGIN{exit !(h > 0)}' || { echo "HOURS must be a positive number (got '$1')"; exit 2; }; awk -v h="$1" 'BEGIN{printf "%d", h * 3600}'; }
case "${1:-}" in
  start)
    N=${2:-150}; HOURS=${3:-10}
    [[ "$N" =~ ^[0-9]+$ ]] && [ "$N" -gt 0 ] || { echo "N must be a positive integer (got '$N')"; exit 2; }
    RUNTIME=$(hours "$HOURS") || { echo "$RUNTIME"; exit 2; }
    if systemctl --user is-active --quiet "$UNIT"; then echo "$UNIT is already running (scripts/nightly.sh follow)"; exit 9; fi
    if systemctl --user is-active --quiet "$PUNIT"; then echo "$PUNIT (permuter only) is running: stop it first (make permute-stop)"; exit 9; fi
    # sign-in: an optional env file with the long-lived token (CLAUDE_CODE_OAUTH_TOKEN=..., from `claude setup-token`) is passed to the unit as
    # EnvironmentFile (the token never appears on a command line); the same check batch.sh's pre-flight runs is done here first, in that environment
    EXTRA=(); if [ -f "$TOKENF" ]; then
      [ "$(stat -c %a "$TOKENF")" = 600 ] || echo "WARNING: $TOKENF should be mode 600 (chmod 600 $TOKENF)"
      EXTRA=(--property=EnvironmentFile="$TOKENF"); echo "sign-in: using the token in $TOKENF"
    fi
    auth=$( [ -f "$TOKENF" ] && { set -a; . "$TOKENF"; set +a; }; PATH="$PATHV" python3 -I scripts/authcheck.py status 2>&1 ) || { echo "!!!!!! $auth: not starting (claude auth login, or the token in $TOKENF; docs/TOOLS.md 'Sign-in for the nightly unit') !!!!!!"; exit 10; }
    case "$auth" in WARNING*) echo "!!!!!! $auth !!!!!!";; *) echo "claude $auth";; esac
    systemctl --user reset-failed "$UNIT" 2>/dev/null
    # MERGE_TIER=0 make nightly-start: the merge tier (pre-flight) is skipped for this run (it was off by default 2026-12-06 until filemerge kept comments)
    [ "${MERGE_TIER:-1}" = 1 ] || echo "merge tier off for this run (MERGE_TIER=0)"
    systemd-run --user --collect --unit="$UNIT" --description="KOF XI overnight matching" --working-directory="$PWD" \
      --setenv=PATH="$PATHV" --setenv=HOME="$HOME" --setenv=MAX_RUNTIME="$RUNTIME" --setenv=MERGE_TIER="${MERGE_TIER:-1}" "${PENV[@]}" "${EXTRA[@]}" \
      systemd-inhibit --what=sleep:idle --who=kofxi-batch --why="overnight matching batch" scripts/overnight.sh "$N"
    echo "started $UNIT (N=$N, runtime cap ${HOURS} h = ${RUNTIME} s). follow: scripts/nightly.sh follow   stop: scripts/nightly.sh stop   progress: make status" ;;
  stop)   # note the request in both logs first (batch.sh and overnight.sh log the signal itself when they receive it)
          systemctl --user is-active --quiet "$UNIT" && for f in "$(ls -t logs/overnight-*.log 2>/dev/null | head -1)" "$(ls -t logs/batch-*.txt 2>/dev/null | head -1)"; do
            [ -n "$f" ] && echo "$(date '+%F %T') nightly.sh stop: SIGTERM requested for $UNIT" >> "$f"; done
          systemctl --user stop "$UNIT" && echo "stopped $UNIT (an item in progress is recovered by the next batch's pre-flight)" ;;
  permute-start)
    HOURS=${2:-10}; RUNTIME=$(hours "$HOURS") || { echo "$RUNTIME"; exit 2; }
    PJ=${3:-3}; [[ "$PJ" =~ ^[0-9]+$ ]] && [ "$PJ" -gt 0 ] || { echo "JOBS must be a positive integer (got '$PJ')"; exit 2; }
    for u in "$UNIT" "$PUNIT"; do systemctl --user is-active --quiet "$u" && { echo "$u is running: one permuter worker at most (stop it first)"; exit 9; }; done
    if [ -f build/batch.lock ] && kill -0 "$(cut -d' ' -f1 build/batch.lock)" 2>/dev/null; then echo "a batch is running (build/batch.lock)"; exit 9; fi
    systemctl --user reset-failed "$PUNIT" 2>/dev/null; PLOG=logs/permute-$(date +%Y%m%d-%H%M%S).log
    systemd-run --user --collect --unit="$PUNIT" --description="KOF XI permuter only" --working-directory="$PWD" \
      --setenv=PATH="$PATHV" --setenv=HOME="$HOME" --setenv=PERMUTE_LOG="$PLOG" --setenv=PERM_JOBS="$PJ" "${PENV[@]}" \
      systemd-inhibit --what=sleep:idle --who=kofxi-permute --why="permuter-only run" scripts/permute_only.sh "$RUNTIME"
    echo "started $PUNIT (permuter only, ${HOURS} h = ${RUNTIME} s, $PJ jobs; log $PLOG). stop: make permute-stop   status: systemctl --user status $PUNIT" ;;
  permute-stop) systemctl --user stop "$PUNIT" && echo "stopped $PUNIT (score-0 outputs are ported by the next batch pre-flight)" ;;
  follow) exec journalctl --user -u "$UNIT" -f -n 40 ;;
  status) systemctl --user status "$UNIT" --no-pager 2>&1 | head -12; ls -t logs/overnight-*.log 2>/dev/null | head -1 | xargs -r tail -n 5; python3 -I scripts/progress.py --ro ;;
  *) echo "usage: scripts/nightly.sh start [N] [HOURS] | stop | follow | status | permute-start [HOURS] [JOBS] | permute-stop"; exit 2 ;;
esac
