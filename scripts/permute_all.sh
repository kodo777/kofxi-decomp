#!/bin/bash
# Unattended permuter run over the parked 95%+ functions. Each gets HOURS hours (default 2) and stops early on score 0.
# Results: build/permuter/<name>/output-*/ (source.c per candidate) and build/permuter/<name>.log. Does not touch src/ or git.
# Usage: scripts/permute_all.sh [HOURS] [JOBS]   (setup: docs/TOOLS.md)
cd "$(dirname "$0")/.." || exit 1
H=${1:-2}; J=${2:-4}
for u in fun_0019ffc0 fun_00130980 fun_00156070 fun_001a3f30; do
  n=FUN_${u#fun_}
  python3 -I scripts/permute_setup.py "$n" "$u" >/dev/null || continue
  timeout "${H}h" tools/dl/permuter/venv/bin/python tools/dl/permuter/src/permuter.py "build/permuter/$n" -j"$J" --best-only --stop-on-zero > "build/permuter/$n.log" 2>&1
  echo "$(date +%F\ %T) $n done: $(tr '\r' '\n' < build/permuter/$n.log | grep -o 'new best score: [0-9]*\|base score = [0-9]*' | tail -1)" >> build/permuter/summary.txt
done
