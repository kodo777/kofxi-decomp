#!/bin/zsh
# T5 conflict/upgrade pass (scratch worktree only): put the definition prototype of every name in build/scratch/also.txt into include/funcs.h,
# exclude (config/funcs_exclude.txt) names that a unit then fails to compile with or whose callers object code changes (vs build/scratch/base_obj), repeat, verify.
# apply the conflict/upgrade candidates (build/scratch/also.txt), exclude compile errors and code changes, repeat
cd /home/z/re/kofxi-decomp/build/wt-split || exit 1
[ "$(git rev-parse --show-toplevel)" = /home/z/re/kofxi-decomp/build/wt-split ] || exit 1
for it in $(seq 1 12); do
  git diff --name-only -- src include | grep -v symbols.h | xargs -r git checkout --
  also=$(python3 -I - <<'P'
ex={l.split()[0] for l in open('config/funcs_exclude.txt') if l.strip() and not l.startswith('#')}
print(','.join(n for n in open('build/scratch/also.txt').read().strip().split(',') if n not in ex))
P
)
  python3 -I scripts/funcs.py apply 0 0 --also "$also"
  make -s -k -j4 build/slps.bin > build/scratch/t5build.txt 2>&1
  for f in $(grep -o "Error compiling [^ ]*/src/[a-z0-9_]*\.c" build/scratch/t5build.txt | sed 's|.*/src/|src/|' | sort -u); do
    echo "@@FILE $f"; scripts/gap.sh mwcps2-3.0.1b198-051011 $f build/scratch/one.o -O4,p -i $PWD/src -i $PWD/include 2>&1 | grep -A3 "^#  *[0-9]*:"
  done > build/scratch/t5errs.txt
  new=$(python3 -I - <<'P'
import re
t=open('build/scratch/t5errs.txt').read()
ex={l.split()[0] for l in open('config/funcs_exclude.txt') if l.strip() and not l.startswith('#')}
cand=set(open('build/scratch/also.txt').read().strip().split(','))-ex
names=set(n for n in re.findall(r"function call '(\w+)\(",t) if n in cand)
cur=None
for l in t.split('\n'):
    if l.startswith('@@FILE '): cur=l.split()[1]; continue
    m=re.match(r'#\s+(\d+): ',l)
    if m and cur:
        L=open(cur).read().split('\n'); n=int(m.group(1))
        names|={x for x in re.findall(r'\b(\w+)\b','\n'.join(L[max(0,n-4):n])) if x in cand}
        mac=re.findall(r'^#define(?:[^\n]*\\\n)*[^\n]*', '\n'.join(L), re.M)
        names|={x for x in re.findall(r'\b(\w+)\b','\n'.join(mac)) if x in cand}
print(' '.join(sorted(names)))
P
)
  if [ -n "$new" ]; then for n in ${=new}; do echo "$n  compile error with the definition's prototype (conflict/upgrade pass)" >> config/funcs_exclude.txt; done; echo "it $it: compile-excluded $(echo $new | wc -w)"; continue; fi
  if grep -q "Error compiling" build/scratch/t5build.txt; then echo "unattributed errors"; grep -E "Error" -B3 -A3 build/scratch/t5build.txt | head -30; exit 1; fi
  # code changes: units whose object differs from the baseline
  new=$(python3 -I - <<'P'
import glob,os,re,subprocess
added=set(open('build/scratch/also.txt').read().strip().split(','))
ex={l.split()[0] for l in open('config/funcs_exclude.txt') if l.strip() and not l.startswith('#')}
added-=ex
def dis(p): return re.sub(r'^.*file format.*$','',subprocess.run(['mips64-linux-gnu-objdump','-dr','-s',p],capture_output=True,text=True).stdout,flags=re.M)
out=set(); nd=0
for p in sorted(glob.glob('build/src/*.c.o')):
    b='build/scratch/base_obj/'+os.path.basename(p)
    if not os.path.exists(b) or os.path.getmtime(p)<=os.path.getmtime(b)+0: continue
    if open(p,'rb').read()==open(b,'rb').read(): continue
    if dis(p)==dis(b): continue
    nd+=1
    src=open('src/'+os.path.basename(p)[:-2]).read()
    out|={n for n in re.findall(r'\b(\w+)\s*\(',src) if n in added}
import sys; print(nd, file=sys.stderr)
print(' '.join(sorted(out)))
P
)
  if [ -n "$new" ]; then for n in ${=new}; do echo "$n  changes code with the definition's prototype (conflict/upgrade pass)" >> config/funcs_exclude.txt; done; echo "it $it: code-change-excluded $(echo $new | wc -w)"; continue; fi
  make -s -j4 verify 2>&1 | grep -E "MATCH|DIFFERENT"; exit 0
done
exit 1
