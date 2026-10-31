#!/bin/bash
# Unattended permuter worker. Reads the queue build/permuter_queue.tsv (lines: NAME UNIT [SEED.c]; scripts/batch.sh appends register-only
# failures to it), pops one line at a time, gives it HOURS hours (default 2, stops early on score 0), then takes the next; exits when the queue is empty.
# Results: build/permuter/<name>/output-*/ and build/permuter/<name>.log, one line per item in build/permuter/summary.txt. Never touches src/ or git.
# Usage: scripts/permute_all.sh [HOURS] [JOBS]   (setup: docs/TOOLS.md). A score-0 output still has to pass fn.py check by hand.
cd "$(dirname "$0")/.." || exit 1
H=${1:-2}; J=${2:-4}; Q=build/permuter_queue.tsv; mkdir -p build/permuter; touch $Q
while :; do
  line=$(flock $Q sh -c "head -n1 $Q; sed -i 1d $Q")
  [ -z "$line" ] && break
  set -- $line; n=$1; u=$2; seed=${3:-}
  python3 -I scripts/permute_setup.py "$n" "$u" $seed >/dev/null || { echo "$(date +%F\ %T) $n setup failed" >> build/permuter/summary.txt; continue; }
  timeout "${H}h" tools/dl/permuter/venv/bin/python tools/dl/permuter/src/permuter.py "build/permuter/$n" -j"$J" --best-only --stop-on-zero > "build/permuter/$n.log" 2>&1
  best=$(ls -d build/permuter/$n/output-* 2>/dev/null | sed 's|.*/output-||; s|-.*||' | sort -n | head -1)
  echo "$(date +%F\ %T) $n done: base $(tr '\r' '\n' < build/permuter/$n.log | grep -o 'base score = [0-9]*' | head -1) best ${best:-none}" >> build/permuter/summary.txt
  [ "${best:-none}" = 0 ] || printf '0x%s\tpermuter %s: no score-0 candidate (best %s, base score as logged in summary.txt)\n' "${n#FUN_}" "$(date +%F)" "${best:-none}" >> build/park_pending.tsv
done
