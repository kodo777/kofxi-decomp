/* NON-MATCHING best attempt: best 57.9%: target is not CW output (sd s0/ra saves, sll/sra 24 char extend, args kept in t0/t1, 0x20 frame) - looks like Sony GCC library code (neighbours 0x20ED98/0x20F1F8 are libs); CW emits sq/dsll32. Tried char params, int params+signed char locals, non-variadic 6-arg prototype. */
#include "symbols.h"
#include "include_asm.h"

/* FUN_0020ed00 0x20ED00, 1328 bytes */
int FUN_0020ed00(int pa, int pb)
{
    register signed char a = pa;
    register signed char b = pb;
    FUN_00225fd8(g_39ab48, g_1c0a4e0, 32);
    g_39a928 = 1;
    g_39a938 = a;
    g_39a939 = b;
    g_39a93a = 0;
    FUN_00225f58(s_3ef9a8, 72, 9, s_3ef9b8, a, b);
    return 1;
}

/* library functions inside the unit range, not part of the queue: keep these lines */
INCLUDE_ASM("build/asm_inc", FUN_0020ed98);
INCLUDE_ASM("build/asm_inc", FUN_0020f1f8);
