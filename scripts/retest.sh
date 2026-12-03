#!/bin/bash
# scripts/retest.sh REF : the re-test pass after a naming or struct pass (docs/TOOLS.md "Re-test pass"). REF = the commit before the pass.
#   1. make verify                      (MATCH)
#   2. make check-nonmatching           (every saved attempt still compiles)
#   3. NONAMES=1 REF=REF nmcmp.sh       (each attempt's code now vs at REF, names mapped to addresses so renames are SAME)
#   4. rescore the DIFF attempts        (diffkind words now and at REF, next to the stored % in config/queue_pct.tsv)
#   5. scripts/test-batch.sh            (skip with --no-test-batch)
# Read-only apart from build/ (build/retest/, build/nmcheck/, the test-batch worktree). Exit 0 only if 1, 2 and 5 pass; DIFF attempts are
# reported, not failures (a header change may move an attempt either way; better ones are worth a fn.py check by hand).
R=$(cd "$(dirname "$0")/.." && pwd); cd "$R" || exit 2
REF=; TB=1
for a in "$@"; do case "$a" in --no-test-batch) TB=0;; -*) echo "usage: scripts/retest.sh REF [--no-test-batch]"; exit 2;; *) REF=$a;; esac; done
[ -n "$REF" ] || { echo "usage: scripts/retest.sh REF [--no-test-batch]   (REF = the commit before the pass)"; exit 2; }
REF=$(git rev-parse --short "$REF") || exit 2
if [ -f build/batch.lock ] && kill -0 "$(cut -d' ' -f1 build/batch.lock)" 2>/dev/null; then echo "a batch is running, refusing"; exit 9; fi
[ -z "$(git status --porcelain --untracked-files=no)" ] || { echo "tree not clean (test-batch builds from HEAD), refusing"; exit 3; }
O=build/retest/$(date +%Y%m%d-%H%M%S); mkdir -p "$O"; S=$O/summary.txt; fail=0
say() { echo "$*" | tee -a "$S"; }
say "retest of $(git rev-parse --short HEAD) against $REF"

v=$(make -s -j"$(nproc)" verify 2>&1 | tail -1); say "1. make verify: $v"; case "$v" in MATCH*) ;; *) fail=1;; esac

make -s check-nonmatching > "$O/check-nonmatching.txt" 2>&1; r=$?
say "2. check-nonmatching: $(tail -1 "$O/check-nonmatching.txt")"; [ $r = 0 ] || fail=1

NONAMES=1 REF=$REF scripts/nmcmp.sh > "$O/nmcmp.txt" 2>&1
say "3. nmcmp (NONAMES) vs $REF: $(awk '{print $2}' "$O/nmcmp.txt" | sort | uniq -c | awk '{printf "%s %s  ", $2, $1}')"

W=build/nmcheck/wt-$REF; n=0
: > "$O/rescore.tsv"
for u in $(awk '$2 == "DIFF" {print $1}' "$O/nmcmp.txt"); do
  case "$u" in fun_[0-9a-f]*) a=0x${u#fun_};; *) echo -e "$u\t-\t-\t-\t-\tno address in the unit name" >> "$O/rescore.tsv"; continue;; esac
  a=0x${a#0x}; sz=$(python3 -I scripts/fn.py size "$a"); pct=$(python3 -I scripts/fn.py pct "$a")
  now=$(python3 -I scripts/diffkind.py "$u" "$a" "$sz" 2>&1 | tail -1)
  was=$( (cd "$W" && python3 -I scripts/diffkind.py "$u" "$a" "$sz") 2>&1 | tail -1)
  echo -e "$u\t$a\t${pct:--}\t$was\t$now" >> "$O/rescore.tsv"; n=$((n + 1))
done
say "4. rescore: $n DIFF attempts (unit, addr, stored %, diffkind at $REF, diffkind now) in $O/rescore.tsv"
[ $n = 0 ] || column -t -s$'\t' "$O/rescore.tsv" | sed 's/^/   /' | tee -a "$S"

if [ $TB = 1 ]; then
  scripts/test-batch.sh > "$O/test-batch.txt" 2>&1; r=$?
  say "5. test-batch: $(tail -1 "$O/test-batch.txt") ($(grep -c 'PASS:' "$O/test-batch.txt") PASS lines)"; [ $r = 0 ] || fail=1
else say "5. test-batch: skipped"; fi
say "$([ $fail = 0 ] && echo 'RETEST PASS' || echo 'RETEST FAILED') ($S)"
exit $fail
