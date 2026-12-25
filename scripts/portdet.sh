#!/bin/bash
# Port determinism check (docs/PORT.md 'Determinism'): identical inputs must give identical runs.
#   scripts/portdet.sh [FRAMES]   (default 600; run by scripts/test-batch.sh)
# Builds the port if it is out of date (make -C port), then runs it twice, one run after the other (at least a second apart, so a
# wall-clock read shows), the second with a 5000-byte larger environment and a longer argv (so a host stack address shows), with
# PORT_HASHLOG: per frame a hash of every MB of the arena, the scratchpad and GS local memory. Exit 0: identical; 1: the first
# differing frame and chunk, or the port build failed; 3: the port builds, runs skipped (no port/local.cfg: no disc image here).
# Negative control: PORTDET_RUN2_ENV=PORT_CLOCK=now scripts/portdet.sh 60  (the second run on the host clock: must fail at frame 0).
ROOT=$(cd "$(dirname "$0")/.." && pwd); cd "$ROOT" || exit 2
N=${1:-600}; D=build/portdet; mkdir -p $D
# the build first: it needs no disc image, so a header or rename gap in game C fails here on any checkout (test-batch quick mode too)
if ! make -s -C port -q >/dev/null 2>&1; then make -s -C port -j16 > $D/make.log 2>&1 || { echo "# port determinism: port build failed (see $D/make.log)"; exit 1; }; fi
[ -f port/local.cfg ] || { echo "# port determinism: port builds; runs skipped (no port/local.cfg)"; exit 3; }
run() { env "${@:2}" PORT_HASHLOG=$D/hash$1.txt PORT_STUBS=log PORT_ATTEMPTS=explore build/port/kofxi --attempts --frames $N --pad 180:LEFT --pad 200:CIRCLE --no-sha1 $([ $1 = 2 ] && echo --png $N $D/last.png) > $D/run$1.log 2>&1; }
run 1; sleep 1.2; run 2 PORTDET_PAD=$(printf '%*s' 5000 '' | tr ' ' x) ${PORTDET_RUN2_ENV:-}
python3 -I - "$D" "$N" <<'PY'
import sys
d, n = sys.argv[1], int(sys.argv[2])
a = open(d + '/hash1.txt').read().split('\n'); b = open(d + '/hash2.txt').read().split('\n')
if len(a) < n + 1 or len(b) < n + 1: print('# port determinism: a run stopped early (%d / %d frames; see %s/run*.log)' % (len(a) - 1, len(b) - 1, d)); sys.exit(1)
for x, y in zip(a, b):
    if x != y:
        X, Y = x.split(), y.split()
        ch = [i for i in range(1, len(X)) if X[i] != Y[i]]
        lab = ['arena 0x%X-0x%X' % (0x100000 * i, 0x100000 * (i + 1) - 1) if i <= 31 else 'scratchpad' if i == 32 else 'GS local memory MB %d' % (i - 33) for i in ch]
        print('# port determinism: runs differ from frame %s in %s (find the writer: --dump-at %d from two runs, diff)' % (X[0], ', '.join(lab), int(X[0]) + 1)); sys.exit(1)
print('# port determinism: two runs of %d frames identical (arena, scratchpad, GS memory every frame)' % n)
PY
