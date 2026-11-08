#!/bin/bash
# scripts/nmref.sh UNIT : compile a nonmatching/ attempt as it is now and as it was at the newest commit where it compiled (with that commit's
# src/ and include/), and compare the disassembly with relocations. SAME means a declaration fix kept the attempt's code (its stored % holds).
# Use it after fixing an attempt that make check-nonmatching reported. Writes only build/nmcheck/ref/.
# Usage: scripts/nmref.sh UNIT   (N=lines of diff to show, default 10)
set -u
R=$(cd "$(dirname "$0")/.." && pwd); u=${1:?usage: scripts/nmref.sh UNIT}; cd "$R"; S=$R/build/nmcheck; mkdir -p "$S/ref"
cc=$R/tools/compilers/mwcps2-3.0.1b198-051011
comp() { (cd "$cc" && MWCIncludes=/nonexistent "$R/tools/bin/wibo" mwccps2.exe -c -lang c -sdatathreshold 0 -O4,p -i "$1/src" -i "$1/include" -o "$3" "$2" >/dev/null 2>&1); }
dis() { mips64-linux-gnu-objdump -d -r -m mips:5900 "$1" | sed -n '/<[A-Za-z_].*>:$/,$p' | sed 's/^ *[0-9a-f]*:\t[0-9a-f ]*\t//' ; }
d=$S/ref/$u; found=
for c in $(git log --format=%h -- nonmatching/$u.c); do   # newest commit of the attempt that compiled with its own headers
  rm -rf "$d"; mkdir -p "$d/include"; paths="src nonmatching/$u.c"; git cat-file -e "$c:include" 2>/dev/null && paths="$paths include"
  git archive "$c" $paths | tar -x -C "$d" && comp "$d" "$d/nonmatching/$u.c" "$S/ref/$u.o" && { found=$c; break; }
done
[ -n "$found" ] || { echo "$u: no commit of the attempt compiles"; exit 2; }; c=$found
comp "$R" "$R/nonmatching/$u.c" "$S/ref/$u.cur.o" || { echo "$u: current file does not compile"; exit 3; }
dis "$S/ref/$u.o" > "$S/ref/$u.ref.s"; dis "$S/ref/$u.cur.o" > "$S/ref/$u.cur.s"
if cmp -s "$S/ref/$u.ref.s" "$S/ref/$u.cur.s"; then echo "$u: SAME as $c"; else echo "$u: DIFF vs $c"; diff "$S/ref/$u.ref.s" "$S/ref/$u.cur.s" | head -${N:-10}; fi
