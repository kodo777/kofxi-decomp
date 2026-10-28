#!/bin/sh
# usage: scripts/gap.sh BUILD_ID OUT.o IN.c [extra mwcc flags...]   (defaults: -O4,p)
# mwccgap with the PS2 Metrowerks compiler through wibo, GNU as for r5900.
B=$1; O=$(realpath -m "$2"); I=$(realpath "$3"); shift 3
[ $# -eq 0 ] && set -- -O4,p
R=$(cd "$(dirname "$0")/.." && pwd)
exec python3 "$R/tools/mwccgap/mwccgap.py" "$I" "$O" --mwcc-path "$R/tools/compilers/$B/mwccps2.exe" \
  --use-wibo --wibo-path "$R/tools/bin/wibo" --as-path mips64-linux-gnu-as --as-march r5900 --as-mabi eabi --as-flags -G0 \
  --macro-inc-path "$R/calib/gap/macro.inc" --asm-dir-prefix "$R/calib/gap" -i "$R/calib/gap" -lang c -sdatathreshold 0 "$@" </dev/null
