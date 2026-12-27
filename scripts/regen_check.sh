#!/bin/bash
# Generated files against their inputs: regenerate config/splat.yaml (scripts/gen_splat_yaml.py, from build/labels.json, config/cfiles.tsv,
# config/splat.base.yaml) and config/symbol_addrs.txt (scripts/gen_symbol_addrs.py, from calib/symbols.tsv and build/labels.json) and
# compare them with the working copies. A difference means a merge (or a hand edit) left a stale generated file: a conflict resolved by
# taking one side, or a fast-forward whose inputs changed without a regeneration (2026-12-21: the master merge kept master's splat.yaml
# without the relabel cuts; make verify still MATCHed, because cut points do not change the image).
#   scripts/regen_check.sh          report, restore the working copies, exit 1 on a difference
#   scripts/regen_check.sh --fix    keep the regenerated files (then commit them after make split / make verify)
# Not checked: docs/QUEUE.md. scripts/gen_queue.py also reads analysis/notes/SCENES.md, the private notes repo behind the analysis/
# symlink (not in this repo), so it is not determined by committed state (and it keeps QUEUE.md as it is when the notes are missing).
# Regenerate it on master by hand after a merge that changes labels or units (CLAUDE.md).
# scripts/test-batch.sh runs this on every pass (quick and full), on the real tree, after the census.
cd "$(dirname "$0")/.." || exit 2
FIX=0; [ "${1:-}" = --fix ] && FIX=1
case "$#:${1:-}" in 0:|1:--fix) ;; *) echo "usage: scripts/regen_check.sh [--fix]"; exit 2;; esac
FILES="config/splat.yaml config/symbol_addrs.txt"
T=$(mktemp -d) || exit 2; trap 'rm -rf "$T"' EXIT
for f in $FILES; do cp -p "$f" "$T/$(basename "$f")" || exit 2; done
make -s build/labels.json > "$T/make.log" 2>&1 || { echo "regen check: make build/labels.json failed:"; tail -5 "$T/make.log"; exit 2; }
python3 -I scripts/gen_splat_yaml.py > /dev/null 2> "$T/gen.err" || { echo "regen check: gen_splat_yaml.py failed:"; tail -5 "$T/gen.err"; exit 2; }
python3 -I scripts/gen_symbol_addrs.py > /dev/null 2>> "$T/gen.err" || { echo "regen check: gen_symbol_addrs.py failed:"; tail -5 "$T/gen.err"; exit 2; }
bad=0
# the struct sizes in calib/symbols.tsv (scripts/struct_ranges.py writes them as 0x%X; batch pre-flight refreshes them on every item):
# a hand-written size (2026-12-28: g_cam 0x2c) left symbol_addrs.txt modified after every pre-flight, a dirty tree in three scenarios
if ! python3 -I scripts/struct_ranges.py --check > "$T/sr.log" 2>&1; then
  bad=1; echo "STALE calib/symbols.tsv: $(tail -1 "$T/sr.log")"
  [ $FIX = 1 ] && { python3 -I scripts/struct_ranges.py > /dev/null && python3 -I scripts/gen_symbol_addrs.py > /dev/null; }
fi
for f in $FILES; do
  if ! cmp -s "$f" "$T/$(basename "$f")"; then
    bad=1; echo "STALE $f: regenerating it changes $(diff "$T/$(basename "$f")" "$f" | grep -c '^[<>]') line(s):"
    diff "$T/$(basename "$f")" "$f" | grep '^[<>]' | head -6 | sed 's/^/    /'
  fi
done
# put back the working copies (--fix keeps changed ones); an unchanged file gets its old mtime back (the generators rewrite it: no needless re-split)
for f in $FILES; do
  if cmp -s "$f" "$T/$(basename "$f")"; then touch -r "$T/$(basename "$f")" "$f"; elif [ $FIX = 0 ]; then cp -p "$T/$(basename "$f")" "$f"; fi
done
if [ $bad = 1 ]; then
  [ $FIX = 1 ] && echo "# regen check: regenerated files kept; run make split and make verify, then commit them" \
               || echo "# regen check: generated files are stale (scripts/regen_check.sh --fix, make split, make verify, commit)"
  exit 1
fi
echo "# regen check: config/splat.yaml and config/symbol_addrs.txt match their inputs, struct sizes up to date"
