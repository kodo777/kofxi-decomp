#!/bin/bash
# scripts/nmcmp.sh: compile every nonmatching/ attempt now and as it was at REF (its file and headers) and compare disassembly + relocations.
# REF=<commit> [PAT=regex] scripts/nmcmp.sh  -> one line per attempt: SAME / DIFF / NOCOMPILE / REFFAIL. Writes only build/nmcheck/.
R=$(cd "$(dirname "$0")/.." && pwd); cd "$R" || exit 1; REF=${REF:?set REF=commit to compare against}; S=$R/build/nmcheck/cmp-$REF; mkdir -p $S/ref
[ -d $S/ref/src ] || git archive $REF src include nonmatching | tar -x -C $S/ref
comp() { rm -f "$3"; scripts/gap.sh mwcps2-3.0.1b198-051011 "$2" "$3" -O4,p -i "$1/src" -i "$1/include" >/dev/null 2>&1; }
dis() { mips64-linux-gnu-objdump -d -r -m mips:5900 "$1" | sed -n '/<[A-Za-z_].*>:$/,$p' | sed 's/^ *[0-9a-f]*:\t[0-9a-f ]*\t//' ; }
one() { u=$1
  [ -f $S/$u.ref.s ] || { comp $S/ref $S/ref/nonmatching/$u.c $S/$u.ref.o && dis $S/$u.ref.o > $S/$u.ref.s || { echo "$u REFFAIL"; return; }; }
  comp $R nonmatching/$u.c $S/$u.cur.o || { echo "$u NOCOMPILE"; return; }
  dis $S/$u.cur.o > $S/$u.cur.s; cmp -s $S/$u.ref.s $S/$u.cur.s && echo "$u SAME" || echo "$u DIFF"; }
export -f one comp dis; export R S
ls nonmatching/*.c | xargs -n1 basename | sed 's/\.c$//' | grep -E "${PAT:-.}" | xargs -P4 -I{} bash -c 'one {}'
