/* NON-MATCHING best attempt: best 79.6%: control flow, register allocation and layout match; CW folds y-24 into each call's a2 arg instead of keeping s1 -= 24 in place (target uses bnel delay slot s1-=24, 4 insns fewer); tried hoisting y-=24 before the 14 test, if/else vs early return, register y, pointer-induction loop */
#include "symbols.h"

extern char s_3d2730[], s_3d273c[], s_3d2748[], s_3d2754[], s_3d2760[], s_3d276c[];
extern int g_3d2830[];
extern int g_3d2834[];
extern void FUN_00302b40(char *, int, int, int, int, int, int);

/* FUN_003392e0 0x3392E0, 480 bytes */
void FUN_003392e0(void)
{
    int i, p;
    int x = g_3d2830[g_1dde8f0 * 2];
    register int y = g_3d2834[g_1dde8f0 * 2];
    if (g_1dde8f0 == 0) {
        FUN_00302b40(s_3d2730, x, y, -22487, 32, 32, 255);
        FUN_00302b40(s_3d273c, x + 32, y, -22487, 128, 32, 255);
        FUN_00302b40(s_3d2748, x + 160, y, -22487, 32, 32, 255);
    } else {
        y -= 24;
        if (g_1dde8f0 == 14) {
            FUN_00302b40(s_3d2730, x, y, -22487, 32, 32, 255);
            FUN_00302b40(s_3d273c, x + 32, y, -22487, 128, 32, 255);
            FUN_00302b40(s_3d2748, x + 160, y, -22487, 32, 32, 255);
        } else {
            FUN_00302b40(s_3d2754, x, y, -22487, 32, 32, 255);
            p = x + 32;
            for (i = 0; i < 16; i++) {
                FUN_00302b40(s_3d2760, p, y, -22487, 32, 32, 255);
                p += 32;
            }
            FUN_00302b40(s_3d276c, x + 544, y, -22487, 32, 32, 255);
        }
    }
}
