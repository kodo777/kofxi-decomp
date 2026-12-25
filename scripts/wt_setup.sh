#!/bin/bash
# wt_setup.sh DEST [--src MAIN] [--no-build] : set up the ignored inputs of a linked worktree (git worktree add) and build it from scratch.
#   symlinked from MAIN (default: the main checkout, the parent of git's common dir), never copied:
#     orig, analysis, .venv, tools/{bin,dl,mwccgap,wibo}, tools/compilers/*, port/local.cfg      (tools and inputs, read-only use)
#     build/fnstat (the PCSX2 captures), build/mipsdiff/{*.bin,*.raw,argdump*,arglog}            (shared read-only data: one copy, in MAIN)
#   build/mipsdiff itself is a real directory in DEST, so per-run outputs (argseed/ caches, obj/, diffs/, record.lock) stay in DEST.
#   copied: include/macro.inc (small). Everything else under build/, asm/ and assets/ is generated: make build/labels.json, make split,
#   scripts/dataref.py (build/dataref.tsv: filesplit, mergetier, gen_queue, portcensus), scripts/gen_target_objs.py (build/target/*.o:
#   permuter setup, objdiff), make verify (skipped with --no-build). Each step only if DEST lacks it, so it is safe to repeat.
# Before 2026-12-25 worktrees copied MAIN's build/ (cp --reflink=auto, a full copy on this filesystem: 12-35 GB per worktree; the disk
# filled). Built from scratch a worktree is ~100 MB and verifies in ~7 min. Shared data written in DEST goes to MAIN: treat it as read-only.
set -u
DEST=""; SRC=""; BUILD=1
while [ $# -gt 0 ]; do case "$1" in --src) SRC=$2; shift 2;; --no-build) BUILD=0; shift;; -*) echo "usage: wt_setup.sh DEST [--src MAIN] [--no-build]" >&2; exit 2;; *) DEST=$1; shift;; esac; done
[ -n "$DEST" ] || { echo "usage: wt_setup.sh DEST [--src MAIN] [--no-build]" >&2; exit 2; }
DEST=$(cd "$DEST" && pwd) || exit 2
[ -n "$SRC" ] || SRC=$(cd "$(git -C "$DEST" rev-parse --path-format=absolute --git-common-dir)/.." && pwd)
SRC=$(cd "$SRC" && pwd) || exit 2
[ "$SRC" != "$DEST" ] || { echo "wt_setup.sh: DEST is the main checkout ($SRC): nothing to set up" >&2; exit 2; }
[ "$(git -C "$DEST" rev-parse --show-toplevel 2>/dev/null)" = "$DEST" ] || { echo "wt_setup.sh: $DEST is not the top of a checkout" >&2; exit 2; }
lnk() { [ -e "$SRC/$1" ] || return 0; [ -e "$DEST/$1" ] || [ -L "$DEST/$1" ] || { mkdir -p "$(dirname "$DEST/$1")"; ln -s "$SRC/$1" "$DEST/$1"; }; }
for p in orig analysis .venv tools/bin tools/dl tools/mwccgap tools/wibo port/local.cfg build/fnstat; do lnk "$p"; done
for c in "$SRC"/tools/compilers/*; do b=$(basename "$c"); [ "$b" = .gitkeep ] || lnk "tools/compilers/$b"; done
if [ -d "$SRC/build/mipsdiff" ]; then
  mkdir -p "$DEST/build/mipsdiff"
  for f in "$SRC"/build/mipsdiff/*.bin "$SRC"/build/mipsdiff/*.raw "$SRC"/build/mipsdiff/argdump* "$SRC"/build/mipsdiff/arglog; do
    [ -e "$f" ] && lnk "build/mipsdiff/$(basename "$f")"; done
fi
[ -e "$DEST/include/macro.inc" ] || cp "$SRC/include/macro.inc" "$DEST/include/macro.inc"
mkdir -p "$DEST/build/scratch"
[ $BUILD = 1 ] || exit 0
cd "$DEST" || exit 2
echo "wt_setup: building $DEST from scratch (labels, split, verify) ..."
make build/labels.json > build/wt_setup.log 2>&1 && make -s split >> build/wt_setup.log 2>&1 || { echo "wt_setup: labels/split failed (build/wt_setup.log)"; tail -5 build/wt_setup.log; exit 1; }
python3 -I scripts/dataref.py >> build/wt_setup.log 2>&1 && python3 -I scripts/gen_target_objs.py >> build/wt_setup.log 2>&1 || { echo "wt_setup: dataref.py/gen_target_objs.py failed (build/wt_setup.log)"; exit 1; }
v=$(make -s verify 2>&1 | tail -1); echo "wt_setup: $v"
case "$v" in MATCH*) exit 0;; *) exit 1;; esac
