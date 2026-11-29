"""Rewrite nonmatching attempts from their REF version so they compile with the current headers and keep their code: every
function or Task type the attempt declares itself, and every include/funcs.h function it called undeclared, is renamed out of the
shared headers with #define/#undef around #include "symbols.h" (docs/TOOLS.md, check-nonmatching); undeclared calls get `extern int f();`.
Usage: REF=<commit> python3 -I scripts/nmfix.py UNIT...   (run scripts/nmcmp.sh with the same REF first: it unpacks REF; then rerun it to check SAME)"""
import re,sys,subprocess
sys.path.append('scripts'); import funcs as FN
import os
REF='build/nmcheck/wt-%s/' % subprocess.run(['git', 'rev-parse', '--short', os.environ['REF']], capture_output=True, text=True).stdout.strip()
FH=set()
for h in ('include/funcs.h','include/task.h'):
    for l in open(h):
        l=re.sub(r'/\*.*?\*/','',l).strip()
        f=FN.parse_fn(l) if l.endswith(';') else None
        if f: FH.add(f[0])
oldsym=open(REF+'src/symbols.h').read()+''.join(open(p).read() for p in __import__('glob').glob(REF+'include/*.h'))
for u in sys.argv[1:]:
    p='nonmatching/%s.c'%u; t=open(REF+p).read(); st=FN.strip_comments(t)
    D=set(); defs=set()
    for k,s,a,b in FN.toplevel(st):
        f=FN.parse_fn(s) if re.search(r'\w\s*\(',s) and not re.match(r'\s*typedef',s) else None
        if f: (defs if k=='def' else D).add(f[0])
        if k=='stmt': D|=set(re.findall(r'\b(\w+)\b',s))&FH
    types=set(re.findall(r'\}\s*(\w+)\s*;',st))|set(re.findall(r'\bstruct\s+(\w+)\s*\{',st))
    calls=set(re.findall(r'\b(\w+)\s*\(',st))
    clash=sorted((D|defs)&FH)
    implicit=sorted((calls&FH)-D-defs-set(re.findall(r'\b(\w+)\s*\(',oldsym)))
    ren=clash+implicit+(['Task'] if 'Task' in types else [])
    if not ren: print(u,'nothing to rename'); continue
    inc='#include "symbols.h"\n'
    assert inc in t,u
    pre=''.join('#define %s %s_shared_h\n'%(n,n) for n in ren)
    post=''.join('#undef %s\n'%n for n in ren)+''.join('extern int %s();   /* called undeclared in this attempt */\n'%n for n in implicit)
    t=t.replace(inc,'/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */\n'+pre+inc+post,1)
    open(p,'w').write(t); print(u,'renamed',' '.join(ren))
