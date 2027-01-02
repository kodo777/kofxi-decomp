#!/bin/bash
# native_fight.sh [--keep] : the standing native-vs-original check of the matched fight-path functions (docs/PORT.md 'Native
# checks'). Builds the probe binary for config/native_fightpath.txt (make -C port probe), runs two routes with captures,
# and compares every capture with the original MIPS in ee.py (scripts/nativediff.py):
#   practice  config/port_routes/practice.pads + practice-hits.pads (Practice, heavy punches then forward + punch and forward +
#             kick close), captures at frames 6390-6780
#   attract   config/port_routes/attract.pads (the attract demo's CPU fight), captures at frames 4048-4400
# Captures go to build/nativediff/<route>/ (arena images: local only, never in git; removed after a pass unless --keep).
#   rolltest  a constructed roll (scripts/rolltest.py): a recorded console roll exception at bullet_cmdSetVarRandom, frame 200
# Each route also reports the float table's misses (PORT_EEFLOAT_MISS: at-risk float operations the table does not hold),
# gameplay sites first (the headline), then rendering/other (scripts/eefloat_misses.py).
# Exit 0 every compared capture the same, 1 a difference (nativediff's 'first difference' names the function), 2 a route failure,
# 3 skipped (no port/local.cfg), 4 the probe build failed (a tooling error: the permclean/struct gates stop the batch on it). scripts/test-batch.sh --full runs it.
R=$(cd "$(dirname "$0")/.." && pwd)
cd "$R" || exit 2
KEEP=; [ "$1" = --keep ] && KEEP=1
[ -f port/local.cfg ] || { echo "# native fight: skipped (no port/local.cfg: the port cannot read the disc image here)"; exit 3; }
P=$(grep -v '^#' config/native_fightpath.txt | grep . | paste -sd,)
make -C port probe PROBE="$P" -j"$(nproc)" > build/nativediff-build.log 2>&1 || { tail -20 build/nativediff-build.log; echo "native_fight: probe build failed"; exit 4; }
rc=0
run() {   # route from to frames pads...
    local name=$1 from=$2 to=$3 frames=$4; shift 4
    local d=$R/build/nativediff/$name
    rm -rf "$d"; mkdir -p "$d"
    PORT_EEFLOAT_MISS=$d/eefloat_miss.txt PORT_PROBE_DIR=$d PORT_PROBE_FROM=$from PORT_PROBE_TO=$to PORT_PROBE_N=3 PORT_PROBE_MAX=80 PORT_STUBS=log PORT_ATTEMPTS=explore \
        timeout 1800 build/port-probe/kofxi --attempts --no-pace "$@" --frames "$frames" > "$d/run.log" 2>&1
    local st=$?
    if [ $st -ne 0 ]; then tail -5 "$d/run.log"; echo "native_fight: $name route exited $st"; rc=2; return; fi
    echo "== $name: $(wc -l < "$d/calls.log") probed calls in frames $from-$to"
    # the float table's misses over the whole route (docs/PORT.md 'Float table'): at-risk divisions, sqrts and products not in
    # it, the gameplay ones (scripts/eefloat_misses.py) first
    [ -s "$d/eefloat_miss.txt" ] && python3 -I scripts/eefloat_misses.py "$d/eefloat_miss.txt" build/port-probe/kofxi
    python3 -I scripts/nativediff.py "$d" > "$d/nativediff.txt" 2>&1; local n=$?
    grep -v '  same  ' "$d/nativediff.txt" | tail -20
    [ $n -eq 1 ] && [ $rc -eq 0 ] && rc=1
    [ $n -ge 2 ] && rc=2
    [ -n "$KEEP" ] || rm -f "$d"/*.before.raw
}
run practice 6390 6780 6790 $(cat config/port_routes/practice.pads) $(cat config/port_routes/practice-hits.pads)
run attract 4048 4400 4410 $(cat config/port_routes/attract.pads)
# the constructed roll (scripts/rolltest.py): a recorded console roll exception at a real roll site, bullet_cmdSetVarRandom;
# the port and the original in ee.py must both store the console's value
rolltest() {
    local d=$R/build/nativediff/rolltest spec
    rm -rf "$d"; mkdir -p "$d"
    spec=$(python3 -I scripts/rolltest.py pick) || { echo "== rolltest: skipped (no full console roll record)"; return; }
    PORT_ROLLTEST=$spec PORT_PROBE_DIR=$d PORT_PROBE_FROM=200 PORT_PROBE_TO=200 PORT_STUBS=log PORT_ATTEMPTS=explore \
        timeout 600 build/port-probe/kofxi --attempts --no-pace --frames 202 > "$d/run.log" 2>&1
    local st=$?
    if [ $st -ne 0 ]; then tail -5 "$d/run.log"; echo "native_fight: rolltest exited $st"; rc=2; return; fi
    python3 -I scripts/nativediff.py "$d" > "$d/nativediff.txt" 2>&1; local n=$?
    echo "== rolltest: $(tail -1 "$d/nativediff.txt")"
    python3 -I scripts/rolltest.py check "$d"; local c=$?
    [ $n -eq 1 ] && [ $rc -eq 0 ] && rc=1
    [ $n -ge 2 ] && rc=2
    grep -q '  same  ' "$d/nativediff.txt" || { [ $rc -eq 0 ] && rc=1; echo "native_fight: rolltest capture not compared the same"; }
    [ $c -eq 1 ] && [ $rc -eq 0 ] && rc=1
    [ $c -ge 2 ] && rc=2
    [ -n "$KEEP" ] || rm -f "$d"/*.before.raw
}
rolltest
echo "native_fight: $([ $rc -eq 0 ] && echo pass || ([ $rc -eq 1 ] && echo DIFFERENCES || echo FAILED))"
exit $rc
