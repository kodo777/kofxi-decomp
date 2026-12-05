#!/bin/bash
# scripts/sizefloor.sh FLOOR [UNIT...] : compile each src unit (default: all) as it is and padded with a trailing comment to >= FLOOR bytes,
# 3 at a time through gap.sh like the build; prints "unit size same|DIFF|ERR-a|ERR-b". Writes only build/floor/.
# The compiler's output can depend on the .c file's size in bytes (docs/TOOLS.md "Source file size"). Runs with GAP_SIZE_FLOOR=0;
# a unit that is "same" unpadded-vs-padded needs no entry in config/size_small.txt, a DIFF one that matches unpadded does.
W=$(cd "$(dirname "$0")/.." && pwd); cd "$W" || exit 2
FL=${1:?usage: scripts/sizefloor.sh FLOOR [UNIT...]}; shift
[ $# -gt 0 ] || set -- $(ls src/*.c | xargs -n1 basename | sed 's/\.c$//')
one() { u=$1; d=build/floor/$u; mkdir -p $d; s=$(wc -c < src/$u.c)
  grep -q build/asm_inc src/$u.c && python3 -I scripts/inc_asm.py --src src/$u.c >/dev/null 2>&1
  cp src/$u.c $d/$u.c; scripts/gap.sh mwcps2-3.0.1b198-051011 $d/$u.c $d/a.o -O4,p -i $W/src -i $W/include >/dev/null 2>&1 || { echo "$u $s ERR-a"; return; }
  if [ $s -lt $FL ]; then n=$((FL - s)); { cat src/$u.c; printf '/*%s*/\n' "$(printf '%*s' $((n > 5 ? n - 5 : 0)) '' | tr ' ' x)"; } > $d/$u.c; fi
  scripts/gap.sh mwcps2-3.0.1b198-051011 $d/$u.c $d/b.o -O4,p -i $W/src -i $W/include >/dev/null 2>&1 || { echo "$u $s ERR-b"; return; }
  cmp -s $d/a.o $d/b.o && echo "$u $s same" || echo "$u $s DIFF"; }
export -f one; export W FL GAP_SIZE_FLOOR=0   # gap.sh's own size floor off: this script does the padding
printf '%s\n' "$@" | xargs -P3 -I{} bash -c 'one {}'
