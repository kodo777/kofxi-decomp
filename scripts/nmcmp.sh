#!/bin/bash
# scripts/nmcmp.sh: compile every nonmatching/ attempt now and as it was at REF (its file and headers) and compare disassembly + relocations.
# REF=<commit> [PAT=regex] [NONAMES=1] scripts/nmcmp.sh  -> one line per attempt: SAME / DIFF / NOCOMPILE / REFFAIL. Writes only build/nmcheck/.
# The REF side is compiled in a detached worktree of REF (build/nmcheck/wt-REF, tools/ linked to this checkout's), so both compiles see
# the same relative paths: the compiler's argv (source path, -i paths) changes register allocation like the environment size does
# (docs/TOOLS.md, "Compiler output depends on the environment size"), and a copy at a longer path gave a false DIFF (fun_0032cc50).
R=$(cd "$(dirname "$0")/.." && pwd); cd "$R" || exit 1; REF=${REF:?set REF=commit to compare against}; REF=$(git rev-parse --short "$REF") || exit 1
S=$R/build/nmcheck/cmp-$REF$([ "${NONAMES:-0}" = 1 ] && printf %s -nn); W=$R/build/nmcheck/wt-$REF; mkdir -p $S
if [ ! -d "$W" ]; then
  git worktree add -q --detach "$W" "$REF" || exit 1
  mkdir -p "$W/tools"
  for t in "$R"/tools/*; do b=$(basename "$t")   # a directory that the commit tracks (tools/compilers) gets its entries linked one by one
    if [ -d "$W/tools/$b" ] && [ ! -L "$W/tools/$b" ]; then for e in "$t"/*; do [ -e "$W/tools/$b/$(basename "$e")" ] || ln -s "$(realpath "$e")" "$W/tools/$b/$(basename "$e")"; done
    else ln -sfn "$(realpath "$t")" "$W/tools/$b"; fi; done
fi
# INCLUDE_ASM attempts need build/asm_inc (scripts/inc_asm.py, from the split asm/): split the REF worktree once (orig/, .venv and, for commits before config/ghidra_starts.txt, analysis/ linked)
if [ ! -f "$W/build/split.stamp" ]; then
  for x in orig .venv analysis; do [ -e "$R/$x" ] && [ ! -e "$W/$x" ] && ln -s "$(realpath "$R/$x")" "$W/$x"; done
  (cd "$W" && BATCH_RUNNING=1 make -s split >/dev/null 2>&1) || { echo "nmcmp: make split failed in $W"; exit 1; }
fi
[ "$(git -C "$W" rev-parse --short HEAD)" = "$REF" ] || { echo "nmcmp: $W is not at $REF"; exit 1; }
comp() { (cd "$1" && rm -f "build/nmcmp/$2.o" && mkdir -p build/nmcmp && { ! grep -q build/asm_inc "nonmatching/$2.c" || python3 -I scripts/inc_asm.py --src "nonmatching/$2.c" >/dev/null 2>&1; } && scripts/gap.sh mwcps2-3.0.1b198-051011 "nonmatching/$2.c" "build/nmcmp/$2.o" -O4,p -i "$1/src" -i "$1/include" >/dev/null 2>&1); }
# NONAMES=1: every symbol name of that tree's config/symbol_addrs.txt is replaced by its address first, so a rename (naming pass) is SAME
nonames() { if [ "${NONAMES:-0}" = 1 ]; then python3 -I -c '
import re, sys
M = {m.group(1): "A_" + m.group(2).lower() for m in (re.match(r"(\w+) = 0x([0-9A-Fa-f]+);", l) for l in open(sys.argv[1])) if m}
sys.stdout.write(re.sub(r"[A-Za-z_]\w*", lambda m: M.get(m.group(0), m.group(0)), sys.stdin.read()))' "$1/config/symbol_addrs.txt"; else cat; fi; }
dis() { mips64-linux-gnu-objdump -d -r -m mips:5900 "$1" | sed -n '/<[A-Za-z_].*>:$/,$p' | sed 's/^ *[0-9a-f]*:\t[0-9a-f ]*\t//' | nonames "$2"; }
one() { u=$1
  [ -f $S/$u.ref.s ] || { [ -f "$W/nonmatching/$u.c" ] && comp "$W" $u && dis "$W/build/nmcmp/$u.o" "$W" > $S/$u.ref.s || { echo "$u REFFAIL"; return; }; }
  comp "$R" $u || { echo "$u NOCOMPILE"; return; }
  dis "$R/build/nmcmp/$u.o" "$R" > $S/$u.cur.s; cmp -s $S/$u.ref.s $S/$u.cur.s && echo "$u SAME" || echo "$u DIFF"; }
export -f one comp dis nonames; export R S W NONAMES
ls nonmatching/*.c | xargs -n1 basename | sed 's/\.c$//' | grep -E "${PAT:-.}" | xargs -P4 -I{} bash -c 'one {}'
