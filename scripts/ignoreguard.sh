#!/bin/sh
# .gitignore guard: refuse loudly (exit 1) if the repo's ignore rules no longer cover the paths that must never be committed
# (CLAUDE.md: the ELF, ISO, extracted assets, generated asm/bin; also build/ outputs (game data dumps), PCSX2 .pnach files, tools).
# Probes path names with `git check-ignore` in an empty scratch repo holding only copies of the repo's .gitignore and info/exclude
# (no symlinked orig/, analysis or tools/ entries in the way, the user's global excludes and test-batch's env excludes switched off).
# Also checks that sources are NOT ignored (a stray `*`).
# Used by batch.sh pre-flight (exit 3) and scripts/hooks/pre-commit. Run by hand: scripts/ignoreguard.sh  (prints OK or the misses)
cd "$(git rev-parse --show-toplevel)" || exit 2
MUST='build/x build/scripts/00_ASH/cpu.txt orig/x orig/SLPS_256.60 SLPS_256.60 analysis analysis/notes/x x.elf x.iso disc/kofxi.iso x.pnach patches/x.pnach
asm/x.s asm/data/x.s assets/x x.bin src/x.o x.s out/x logs/x tmp/x .venv/x tools/compilers/mwcc tools/bin/x tools/dl/x tools/mwccgap/x tools/ps2dev tools/ps2dev/ee/bin/x
tools/wibo include/macro.inc src/auto/x.c calib/gap/asm/x.s'
MUSTNOT='src/x.c include/x.h scripts/x.py docs/x.md config/x.tsv nonmatching/x.c tools/compilers/.gitkeep .gitignore'
EX=$(git rev-parse --git-path info/exclude)
T=$(mktemp -d "${TMPDIR:-/tmp}/ignoreguard.XXXXXX") || exit 2; trap 'rm -rf "$T"' EXIT
G() { env -u GIT_CONFIG_COUNT -u GIT_CONFIG_KEY_0 -u GIT_CONFIG_VALUE_0 -u GIT_CONFIG_PARAMETERS -u GIT_DIR -u GIT_WORK_TREE -u GIT_INDEX_FILE \
        git -C "$T" -c core.excludesFile=/dev/null "$@"; }
G init -q || exit 2
[ -f .gitignore ] && cp .gitignore "$T/.gitignore"; [ -f "$EX" ] && cp "$EX" "$T/.git/info/exclude"
ci() { G check-ignore -q --no-index -- "$1"; }
bad=
for p in $MUST; do ci "$p" || bad="$bad $p"; done
worse=
for p in $MUSTNOT; do ci "$p" && worse="$worse $p"; done
if [ -n "$bad$worse" ]; then
  echo "!!!!!! .gitignore GUARD: the repo's ignore rules are broken !!!!!!" >&2
  [ -n "$bad" ] && echo "  NOT ignored (must be: ELF/ISO, build outputs and game data dumps, asm/assets, .pnach, tools):$bad" >&2
  [ -n "$worse" ] && echo "  ignored but must not be (sources/docs):$worse" >&2
  echo "  Restore .gitignore (git diff .gitignore; git checkout .gitignore) before committing or running a batch." >&2
  exit 1
fi
echo "ignoreguard: OK ($(echo $MUST | wc -w) paths ignored, $(echo $MUSTNOT | wc -w) not)"
