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
# MWCC=native (optional backend, 2026-12-11; docs/PRIOR-ART-2.md): tools/compilers/$B/mwccps2.native, the native build of sozud/mwcc-decomp,
# run directly instead of mwccps2.exe through wibo. Only for sweeps and the permuter: make verify keeps the exe (MWCC unset or exe).
case "${MWCC:-exe}" in
  exe) ;;
  native) [ -x "$R/tools/compilers/$B/mwccps2.native" ] || die "MWCC=native: no tools/compilers/$B/mwccps2.native (docs/TOOLS.md 'Native compiler')";;
  *) die "MWCC must be exe or native (got '$MWCC')";;
esac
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
# Size floor (2026-12-05): the size in bytes of the .c file the compiler reads also changes register allocation (boundaries 2071|2072 and
# 4088|4089; docs/TOOLS.md "Source file size"). Every source smaller than GAP_SIZE_FLOOR (default 4096) is compiled from a copy padded with a
# trailing comment to that size, so edits (comments, renames) cannot move a unit across a boundary. Units listed in config/size_small.txt
# (one unit per line, `#` comments; only ones that match unpadded and differ padded: scripts/sizefloor.sh) are compiled as they are.
# The copy is reached through a second fixed-length symlink (/tmp/kz-<hash> -> build/szf) at the same relative path, so argv has the same
# length as for the original; quoted includes still resolve through the -i paths. GAP_SIZE_FLOOR=0 turns it off (scans).
FL=${GAP_SIZE_FLOOR:-4096}; SZ=$(wc -c < "$INA")
# Large-file pad class (2026-12-26): a unit listed in config/size_large.txt (`unit size`, human-only like size_small.txt) is padded the same
# way up to its size (boundary 32760|32761: docs/TOOLS.md "Source file size"); it stands in for an original file larger than ours.
LG=; [ -f "$R/config/size_large.txt" ] && LG=$(awk -v u="$(basename "$INA" .c)" '$1 == u { print $2 }' "$R/config/size_large.txt")
[ -n "$LG" ] && [ "$FL" -gt 0 ] && FL=$LG
if [ "$FL" -gt 0 ] && [ "$SZ" -lt "$FL" ] && ! { [ -f "$R/config/size_small.txt" ] && grep -qx "$(basename "$INA" .c)" "$R/config/size_small.txt"; }; then
  L2=/tmp/kz-$(printf %s "$R" | md5sum | cut -c1-12); mkdir -p "$R/build/szf"; ln -sfn "$R/build/szf" "$L2"
  case "$INA" in "$R"/*) REL=${INA#"$R"/};; *) REL=ext/$(printf %s "$(dirname "$INA")" | md5sum | cut -c1-12)/$(basename "$INA");; esac
  mkdir -p "$R/build/szf/$(dirname "$REL")"; T="$R/build/szf/$REL.$$"; N=$((FL - SZ))
  { cat "$INA"; printf '/*%s*/\n' "$(printf '%*s' $((N > 5 ? N - 5 : 0)) '' | tr ' ' x)"; } > "$T"; mv -f "$T" "$R/build/szf/$REL"
  INL=$L2/$REL; fi
n=$#; while [ "$n" -gt 0 ]; do a=$1; shift; case "$a" in "$R"/*) a=$L${a#"$R"};; esac; set -- "$@" "$a"; n=$((n-1)); done
# the compiler (no spaces in $L: a fixed-length /tmp path, so the unquoted word split below is safe)
# MWCC_UB_FILL (native only): the value the native uses where b198 reads stack residue (operand=0x.. etc., mwcc-decomp include/compiler/ub_probe.h)
# MWCC_DIAG=<absolute file> (native only, a native built with patches/mwcc-diag): append the back end's decisions to the file (scripts/explain.py)
UBF=; if [ "${MWCC:-exe}" = native ]; then CCARGS="--mwcc-path $L/tools/compilers/$B/mwccps2.native"; UBF="${MWCC_UB_FILL:+MWCC_UB_FILL=$MWCC_UB_FILL} ${MWCC_DIAG:+MWCC_DIAG=$MWCC_DIAG}"
else CCARGS="--mwcc-path $L/tools/compilers/$B/mwccps2.exe --use-wibo --wibo-path $L/tools/bin/wibo"; fi
# Dead-strip stand-in (2026-12-26): a source defining a dstrip_ function gets its object passed through scripts/dstrip.py (its .text
# section renamed .dstrip, dropped by the linker script's /DISCARD/; docs/TOOLS.md "Dead-stripped functions").
if ! grep -q '\bdstrip_[A-Za-z0-9_]*[[:space:]]*(' "$INA"; then
exec env -i PATH=/usr/local/bin:/usr/bin:/bin HOME=/nonexistent GAP_PAD="$PAD" $UBF timeout "${GAP_TIMEOUT:-300}" python3 "$L/tools/mwccgap/mwccgap.py" "$INL" "$OUTL" $CCARGS \
  --as-path mips64-linux-gnu-as --as-march r5900 --as-mabi o64 --as-flags -G0 \
  --macro-inc-path "$MACRO" --asm-dir-prefix "$L" -i "$L/calib/gap" -lang c -sdatathreshold 0 "$@" </dev/null
fi
env -i PATH=/usr/local/bin:/usr/bin:/bin HOME=/nonexistent GAP_PAD="$PAD" $UBF timeout "${GAP_TIMEOUT:-300}" python3 "$L/tools/mwccgap/mwccgap.py" "$INL" "$OUTL" $CCARGS \
  --as-path mips64-linux-gnu-as --as-march r5900 --as-mabi o64 --as-flags -G0 \
  --macro-inc-path "$MACRO" --asm-dir-prefix "$L" -i "$L/calib/gap" -lang c -sdatathreshold 0 "$@" </dev/null || exit $?
DSTRIP_UNIT=$(basename "$INA" .c) python3 -I "$R/scripts/dstrip.py" "$OUTA"
