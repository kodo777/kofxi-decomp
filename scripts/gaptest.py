"""Round-trip test for mwccgap on PS2: for several asm/C mixes of the calibration functions, build with mwccgap and with plain C,
then (1) compare the two objects per function (bytes unmasked, relocations), (2) 'ideal link' both against the original ELF bytes.
Usage: python3 -I scripts/gaptest.py [BUILD_ID] [FLAGS]    default: mwcps2-3.0.1b198-051011 -O4,p"""
import re, subprocess, sys, os
B = sys.argv[1] if len(sys.argv) > 1 else 'mwcps2-3.0.1b198-051011'
FL = sys.argv[2] if len(sys.argv) > 2 else '-O4,p'
R = os.getcwd()
SRC = {n: open('calib/%s.c' % n).read() for n in ('setSceneId', 'scene_TitleToDemo', 'scene_AttractRanking')}
def strip_decls(t): return t
# hand-merged declarations so that all functions share one translation unit
DECL = '''#include "include_asm.h"
typedef void (*SceneFn)(int);
extern unsigned short g_sceneId, g_prevSceneId;
extern unsigned char g_9bd9d0, g_92f360, g_9ba220, g_4155c0, g_4155c8;
extern int g_9ba228;
extern char s_3dc460[]; extern char s_3dc470[];
extern void setSceneId(unsigned short);
extern void FUN_001717d0(void); extern void FUN_00155a10(void); extern void FUN_0014d1f0(void); extern void FUN_001a0c00(void);
extern void FUN_0031e7f0(int, int, int); extern void scene_setNext(SceneFn); extern void FUN_001762f0(void);
extern void FUN_001768a0(int, int); extern void FUN_00178450(void); extern void scene_change(SceneFn, int);
extern void scene_ReturnToTitle(int); extern void scene_AttractLeaderSel(int); extern void FUN_00329760(int); extern void FUN_003297d0(int);
extern void FUN_001a0d40(void); extern void FUN_001558c0(void); extern void task_create(SceneFn, char *, int, int, int);
extern void scene_setLabel(char *); extern void FUN_00130180(int); extern void scene_TitleToDemo(int); extern void FUN_001300e0(int);
'''
def body(name):
    t = SRC[name]
    i = t.index('void %s(' % name) if name != 'setSceneId' else t.index('void setSceneId(')
    return t[i:]
def build(tag, asm):
    parts = [DECL]
    for n in ('setSceneId', 'scene_AttractRanking', 'scene_TitleToDemo'):
        parts.append('INCLUDE_ASM("calib/gap/asm", %s);\n' % n if n in asm else body(n))
    return ''.join(parts)
CASES = {'a': {'setSceneId'}, 'b': {'scene_TitleToDemo'}, 'c': {'setSceneId', 'scene_TitleToDemo'}, 'd': {'scene_AttractRanking'}, 'e': {'setSceneId', 'scene_AttractRanking', 'scene_TitleToDemo'}}
rc = 0
CASES_FUNCS = ('setSceneId', 'scene_AttractRanking', 'scene_TitleToDemo')
os.makedirs('build/gap', exist_ok=True)
for tag, asm in CASES.items():
    gp, pp = 'calib/gap/mix_%s.c' % tag, 'calib/gap/mixpure.c'
    open(gp, 'w').write(build(tag, asm)); open(pp, 'w').write(build(tag, set()))
    go, po = 'build/gap/mix_%s.o' % tag, 'build/gap/mixpure.o'
    for p in (go, po):
        if os.path.exists(p): os.remove(p)
    r = subprocess.run(['scripts/gap.sh', B, gp, go] + FL.split(), capture_output=True, text=True)
    if not os.path.exists(go): print(tag, 'mwccgap FAILED', r.stderr[-900:]); rc = 1; continue
    rp = subprocess.run(['scripts/gap.sh', B, pp, po] + FL.split(), capture_output=True, text=True)   # no INCLUDE_ASM -> plain compile
    if not os.path.exists(po): print(tag, 'plain-C compile FAILED', rp.stderr[-600:]); rc = 1; continue
    c1 = subprocess.run([sys.executable, '-I', 'scripts/objcmp.py', po, go], capture_output=True, text=True)
    c2 = subprocess.run([sys.executable, '-I', 'scripts/linkcheck.py', go], capture_output=True, text=True)
    same = [l for l in c1.stdout.splitlines() if 'bytes' in l or 'relocs' in l]
    allsame = len(same) >= 2 * len(CASES_FUNCS) and all(l.rstrip().endswith('same') for l in same)
    print('case %s asm=%-48s per-function bytes+relocs vs plain C: %s | ideal link vs original: %s' % (
        tag, sorted(asm), 'IDENTICAL' if allsame else 'DIFFERENT', 'ALL MATCH' if c2.returncode == 0 else 'FAIL'))
    if not allsame or c2.returncode: print(c1.stdout, c2.stdout); rc = 1
# jump-table case: switch function with .rodata table, as INCLUDE_ASM (asm + rodata) vs plain C
sw = open('calib/FUN_0014d580.c').read()
swbody = sw[sw.index('int FUN_0014d580'):]
for tag, asm in (('sw-asm', True), ('sw-c', False)):
    src = '#include "include_asm.h"\nextern signed char g_92f340;\n' + ('INCLUDE_ASM("calib/gap/asm", FUN_0014d580);\n' if asm else swbody)
    sp, so = 'calib/gap/%s.c' % tag.replace('-', '_'), 'build/gap/%s.o' % tag
    open(sp, 'w').write(src)
    if os.path.exists(so): os.remove(so)
    r = subprocess.run(['scripts/gap.sh', B, sp, so] + FL.split(), capture_output=True, text=True)
    if not os.path.exists(so): print(tag, 'FAILED', r.stderr[-900:]); rc = 1; continue
    c2 = subprocess.run([sys.executable, '-I', 'scripts/linkcheck.py', so, '--rodata', '0x3dcf90'], capture_output=True, text=True)
    print('case %-7s ideal link vs original (function + jump table): %s' % (tag, 'ALL MATCH' if c2.returncode == 0 else 'FAIL'))
    if c2.returncode: print(c2.stdout); rc = 1
sys.exit(rc)
