#!/bin/bash
# Unattended permuter worker. Reads the queue build/permuter_queue.tsv (lines: NAME UNIT [SEED.c]; scripts/batch.sh appends register-only
# failures to it), pops one line at a time, gives it HOURS hours (default 2, stops early on score 0), then takes the next.
# Parked tier: when the queue is empty and a nightly run is active (unit kofxi-batch or kofxi-permute, or a scripts/permute_only.sh deadline in
# PERMUTE_ONLY_END; a one-off batch.sh does not count), it takes the next parked row
# from scripts/parked_perm.py (register-only parked rows, then group F in config/parked_perm.tsv), runs it PARKED_H hours (default 0.5; 0
# disables the tier) at nice 10 with the same JOBS, and records it in build/permuter/parked_tried.tsv with its base score and `turn 1`. Once every
# candidate has had its first turn, rows whose turn lowered the score without reaching 0 get one second turn of PARKED_H2 hours (default 2;
# 0: no second turns), seeded from their best output (`turn 2`; never run again after that; delete the lines to retry). The queue is checked
# again before every parked item, so batch routes go first, except that after every PARK_EVERY (default 2; 0: never) queue items in a row
# one parked item is taken first if there is one (2026-12-23: from 12-16 on, 5-9 rows routed each night at 2 h each never let the queue
# empty, and the parked tier got no turn for 12 days). parked_perm.py counts a finished queue run as the row's first turn and skips rows
# still in the queue. Exits when both are empty or no nightly run is active.
# Results: build/permuter/<name>/output-*/ and build/permuter/<name>.log, one line per item in build/permuter/summary.txt and one row per finished
# run in build/permuter/runs.tsv (start, end, seconds, tier, turn, hour cap, jobs, base, best: scripts/permstats.py prints finds per hour by setting;
# a run cut off by a deadline or stop is not recorded). Never touches src/ or git.
# Score-0 outputs are ported and verified by batch.sh pre-flight (scripts/permport.py). Queue losses go to build/park_pending.tsv; parked-tier
# losses do not (the row is already parked).
# Several workers may run at once (scripts/permute_only.sh, PERM_PAR): each picks under build/permuter/pick.lock and claims its function in
# build/permuter/inflight/<NAME> (its PID; a claim whose PID is gone is stale), so no two take the same queue line or parked row.
# Usage: scripts/permute_all.sh [HOURS] [JOBS]   (setup: docs/TOOLS.md). Environment: PARKED_H (0.5), PARKED_H2 (2), PARK_EVERY (2).
cd "$(dirname "$0")/.." || exit 1
H=${1:-2}; J=${2:-4}; PH=${PARKED_H:-0.5}; PE=${PARK_EVERY:-2}; qn=0; export PARKED_H2=${PARKED_H2:-2}; Q=build/permuter_queue.tsv; R=build/permuter/runs.tsv; mkdir -p build/permuter/inflight; touch $Q
claimed() { local f=build/permuter/inflight/$1; [ -f "$f" ] && kill -0 "$(cat "$f")" 2>/dev/null; }
trap 'rm -f build/permuter/inflight/${n:-none}' EXIT
nightly_active() {
  [ -n "${PERMUTE_ONLY_END:-}" ] && [ "$(date +%s)" -lt "$PERMUTE_ONLY_END" ] && return 0
  systemctl --user is-active --quiet kofxi-batch 2>/dev/null || systemctl --user is-active --quiet kofxi-permute 2>/dev/null
}
while :; do
  exec 7>build/permuter/pick.lock; flock 7   # one pick at a time: the queue line or parked row, then its claim
  line=; tier=queue; tag=; hours=$H; nice=0
  if [ "$PE" -gt 0 ] && [ "$qn" -ge "$PE" ] && [ -s $Q ] && awk -v h="$PH" 'BEGIN{exit !(h+0 > 0)}' && nightly_active; then
    qn=0; line=$(python3 -I scripts/parked_perm.py); [ -n "$line" ] && { tier=parked; tag=" (parked tier, between queue items)"; hours=$PH; nice=10; }
  fi
  [ -z "$line" ] && line=$(flock $Q sh -c "head -n1 $Q; sed -i 1d $Q")
  if [ -n "$line" ] && [ $tier = queue ] && claimed "${line%%[[:space:]]*}"; then
    echo "$(date +%F\ %T) ${line%%[[:space:]]*} skipped: another worker is permuting it" >> build/permuter/summary.txt; exec 7>&-; continue
  fi
  if [ -z "$line" ]; then qn=0
    awk -v h="$PH" 'BEGIN{exit !(h+0 > 0)}' && nightly_active || { exec 7>&-; break; }
    line=$(python3 -I scripts/parked_perm.py); [ -z "$line" ] && { exec 7>&-; break; }
    tier=parked; tag=" (parked tier)"; hours=$PH; nice=10
  fi
  set -- $line; n=$1; u=$2; seed=${3:-}; [ "$seed" = - ] && seed=; turn=-
  if [ $tier = parked ]; then turn=${4:-1}   # parked_perm.py prints the turn: 2 for a row due its second turn (turn 1 here or a queue run)
    [ "$turn" = 2 ] && { hours=$PARKED_H2; tag="${tag%)}, turn 2)"; }
  else qn=$((qn + 1)); fi
  if [ ! -f "nonmatching/$u.c" ]; then   # matched since it was queued (a stale line, e.g. from a PR replay): nothing to permute
    if [ -f "src/$u.c" ]; then why="skipped: already matched (src/$u.c, no nonmatching/$u.c)"; else why="setup failed ($tier): no nonmatching/$u.c and no src/$u.c"; fi
    echo "$(date +%F\ %T) $n $why" >> build/permuter/summary.txt
    [ $tier = parked ] && printf '0x%s\t%s\t%s\t-\tdone\n' "${n#FUN_}" "$(date +%F)" "${why%%:*}" >> build/permuter/parked_tried.tsv
    exec 7>&-; continue
  fi
  echo $$ > "build/permuter/inflight/$n"; exec 7>&-
  sm=$(python3 -I scripts/permute_setup.py "$n" "$u" $seed 2>&1 >/dev/null) || { exec 7>build/permuter/pick.lock; flock 7   # record + unclaim under the lock (below)
    echo "$(date +%F\ %T) $n setup failed ($tier): $(echo "$sm" | tail -1 | cut -c1-160)" >> build/permuter/summary.txt
    [ $tier = parked ] && printf '0x%s\t%s\tsetup failed\t-\tdone\n' "${n#FUN_}" "$(date +%F)" >> build/permuter/parked_tried.tsv; rm -f "build/permuter/inflight/$n"; exec 7>&-; continue; }
  t0=$(date +%s); timeout "${hours}h" nice -n "$nice" tools/dl/permuter/venv/bin/python tools/dl/permuter/src/permuter.py "build/permuter/$n" -j"$J" --best-only --stop-on-zero > "build/permuter/$n.log" 2>&1
  best=$(ls -d build/permuter/$n/output-* 2>/dev/null | sed 's|.*/output-||; s|-.*||' | sort -n | head -1); t1=$(date +%s)
  base=$(tr '\r' '\n' < build/permuter/$n.log | grep -o 'base score = [0-9]*' | head -1 | grep -o '[0-9]*$')
  [ -s $R ] || printf 'start\tend\tsecs\tname\ttier\tturn\thours\tjobs\tbase\tbest\n' > $R
  printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n' "$(date -d @$t0 +%F\ %T)" "$(date -d @$t1 +%F\ %T)" $((t1 - t0)) "$n" $tier $turn "$hours" "$J" "${base:--}" "${best:-none}" >> $R
  # the record and the claim's removal happen under the pick lock: a pick running meanwhile sees the claim or the record, never neither (0x141340,
  # 2026-12-10: a pick read parked_tried.tsv before the record and checked the claim after its removal, and ran the row a second time)
  exec 7>build/permuter/pick.lock; flock 7
  why=; [ -z "$base" ] && why=" (permuter did not start: $(tr '\r' '\n' < build/permuter/$n.log | grep -v '^\s*$' | head -1 | cut -c1-120); log kept as $n.nostart.log)" && cp "build/permuter/$n.log" "build/permuter/$n.nostart.log"
  echo "$(date +%F\ %T) $n done$tag: base $(tr '\r' '\n' < build/permuter/$n.log | grep -o 'base score = [0-9]*' | head -1) best ${best:-none}$why" >> build/permuter/summary.txt
  if [ $tier = parked ]; then printf '0x%s\t%s\tbest %s (%sh)\tbase %s\tturn %s\n' "${n#FUN_}" "$(date +%F)" "${best:-none}" "$hours" "${base:--}" $turn >> build/permuter/parked_tried.tsv
  else [ "${best:-none}" = 0 ] || printf '0x%s\tpermuter %s: no score-0 candidate (best %s, base score as logged in summary.txt)\n' "${n#FUN_}" "$(date +%F)" "${best:-none}" >> build/park_pending.tsv; fi
  rm -f "build/permuter/inflight/$n"; exec 7>&-
done
