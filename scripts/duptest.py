"""mwccgap duplicate-symbol test in the real link. src/scene_next.c holds three adjacent functions (A scene_setNext @0x156340,
B FUN_00156350 @0x156350 calls C then A, C FUN_00156380 @0x156380). Each is either C or INCLUDE_ASM; every mix is built
and linked into the full image (make) and checked with make verify. Leaves src/scene_next.c as the all-C version."""
import itertools, subprocess, sys
HDR = '#include "include_asm.h"\n#include "symbols.h"\n\n'
ASM = 'INCLUDE_ASM("asm/nonmatchings/scene_next", %s);\n'
C = {'A': 'int scene_setNext(SceneFn fn)\n{\n    g_92f78c = fn;\n    return 1;\n}\n',
     'B': 'void FUN_00156350(int a, SceneFn b)\n{\n    FUN_00156380(a);\n    scene_setNext(b);\n}\n',
     'C': 'int FUN_00156380(int v)\n{\n    g_92f788 = v;\n    return 1;\n}\n'}
NAME = {'A': 'scene_setNext', 'B': 'FUN_00156350', 'C': 'FUN_00156380'}
def build(mix):   # mix e.g. 'cca' = A in C, B in C, C in asm
    return HDR + '\n'.join((C[k] if m == 'c' else ASM % NAME[k]) for k, m in zip('ABC', mix))
def run(mix):
    open('src/scene_next.c', 'w').write(build(mix))
    subprocess.run(['rm', '-f', 'build/src/scene_next.c.o'])
    m = subprocess.run(['make'], capture_output=True, text=True)
    if m.returncode: return 'BUILD FAILED: ' + (m.stderr or m.stdout)[-300:].replace('\n', ' ')
    dup = subprocess.run('mips64-linux-gnu-nm build/src/scene_next.c.o', shell=True, capture_output=True, text=True).stdout
    names = [l.split()[-1] for l in dup.splitlines()]
    dups = sorted({n for n in names if names.count(n) > 1})
    v = subprocess.run(['make', 'verify'], capture_output=True, text=True)
    return ('IDENTICAL' if v.returncode == 0 else 'DIFFERENT') + ('   (symbol listed twice in object: %s)' % dups if dups else '')
if __name__ == '__main__':
    res = {}
    for mix in sys.argv[1:] or ['ccc', 'cca', 'aca', 'cac', 'aaa', 'aac', 'caa', 'acc']:
        res[mix] = run(mix); print('A,B,C = %s   %s' % (','.join('C' if c == 'c' else 'asm' for c in mix), res[mix]), flush=True)
    open('src/scene_next.c', 'w').write(build('ccc'))
