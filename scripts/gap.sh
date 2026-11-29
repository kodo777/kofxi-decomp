#!/bin/sh
# Safe wrapper around mwccgap (tools/mwccgap) for the PS2 Metrowerks compiler through wibo.
#   usage: scripts/gap.sh BUILD_ID IN.c OUT.o [extra mwcc flags...]      (default flags: -O4,p; BUILD_ID defaults via $MWCC_BUILD)
# mwccgap's own order is `c_file o_file`; given the two swapped it deletes the C file and it blocks reading stdin when stdin is
# not a tty. This wrapper therefore: requires IN to be an existing *.c, refuses an OUT that ends in .c/.h/.s/.S/.asm or equals IN,
# refuses an existing OUT that is not an ELF object, redirects stdin from /dev/null, and bounds the run with timeout(1).
set -eu
die() { echo "gap.sh: $*" >&2; exit 2; }
[ $# -ge 3 ] || die "usage: gap.sh BUILD_ID IN.c OUT.o [mwcc flags...]"
B=$1; IN=$2; OUT=$3; shift 3
case "$IN" in *.c) ;; *) die "input must be a .c file (got '$IN'); argument order is BUILD IN.c OUT.o";; esac
case "$OUT" in *.c|*.h|*.s|*.S|*.asm|*.inc|*.py|*.sh|*.yaml|*.md) die "output '$OUT' looks like a source file; argument order is BUILD IN.c OUT.o";; esac
[ -f "$IN" ] || die "no such input file: $IN"
R=$(cd "$(dirname "$0")/.." && pwd)
INA=$(realpath "$IN"); OUTA=$(realpath -m "$OUT")
[ "$INA" != "$OUTA" ] || die "input and output are the same file"
[ -f "$R/tools/compilers/$B/mwccps2.exe" ] || die "unknown compiler build '$B' (tools/compilers/$B/mwccps2.exe)"
if [ -e "$OUTA" ] && [ "$(head -c 4 "$OUTA" | od -An -c | tr -d ' ')" != '177ELF' ]; then die "'$OUT' exists and is not an ELF object; refusing to overwrite"; fi
[ $# -eq 0 ] && set -- -O4,p
# splat's include/macro.inc (glabel/jlabel/dlabel/endlabel/nonmatching...) when it exists, else the minimal one used by calib/gap
MACRO="$R/include/macro.inc"; [ -f "$MACRO" ] || MACRO="$R/calib/gap/macro.inc"
mkdir -p "$(dirname "$OUTA")"
# The compiler's register allocation depends on the size of its process environment (argv+env on the stack; found 2026-11-10, FUN_00159030 only
# matches with GAP_ENV_PAD 696..1160), so a build must not inherit the caller's environment: fixed PATH/HOME and a fixed pad. GAP_ENV_PAD overrides it (for scans).
# Per-unit override: config/gap_pad.tsv (unit<TAB>pad<TAB>reason), only for a unit that fails at the default 930 and matches at its pad (the
# original compiled each file from its own path, so its argv length differed per file). GAP_ENV_PAD set by the caller still wins (scans).
UP=; if [ -z "${GAP_ENV_PAD:-}" ] && [ -f "$R/config/gap_pad.tsv" ]; then
  UP=$(awk -F'\t' -v u="$(basename "$INA" .c)" '$1 == u && $2 ~ /^[0-9]+$/ { print $2; exit }' "$R/config/gap_pad.tsv"); fi
PAD=$(printf '%*s' "${GAP_ENV_PAD:-${UP:-930}}" '' | tr ' ' x)
# The checkout path reaches the compiler too (argv), so everything goes through a fixed-length symlink; any clone or worktree then builds the same bytes.
L=/tmp/kg-$(printf %s "$R" | md5sum | cut -c1-12); ln -sfn "$R" "$L"
case "$INA" in "$R"/*) INL=$L${INA#"$R"};; *) INL=$INA;; esac; case "$OUTA" in "$R"/*) OUTL=$L${OUTA#"$R"};; *) OUTL=$OUTA;; esac
n=$#; while [ "$n" -gt 0 ]; do a=$1; shift; case "$a" in "$R"/*) a=$L${a#"$R"};; esac; set -- "$@" "$a"; n=$((n-1)); done
exec env -i PATH=/usr/local/bin:/usr/bin:/bin HOME=/nonexistent GAP_PAD="$PAD" timeout "${GAP_TIMEOUT:-300}" python3 "$L/tools/mwccgap/mwccgap.py" "$INL" "$OUTL" --mwcc-path "$L/tools/compilers/$B/mwccps2.exe" \
  --use-wibo --wibo-path "$L/tools/bin/wibo" --as-path mips64-linux-gnu-as --as-march r5900 --as-mabi o64 --as-flags -G0 \
  --macro-inc-path "$MACRO" --asm-dir-prefix "$L" -i "$L/calib/gap" -lang c -sdatathreshold 0 "$@" </dev/null
