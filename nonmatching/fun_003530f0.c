/* NON-MATCHING best attempt: best 98.3%: y = 240 - h/2 - 16 (or -16 + (240 - h/2)) folds to 224 - h/2; target keeps subu then addiu -16 into s1. x/y s-regs still swapped (target s0=x, s1=y). Earlier tries: y=..; y-=16 (95.9%, -16 got copied into each call), decl/statement order. Next: a non-foldable constant temp (int cy=240), or y/x decl swap together with the 98.3% form */
#include "symbols.h"

extern void FUN_00302f50(int, int, int, int, int, int, int, int, int, int, int, int, int);

/* FUN_003530f0 0x3530F0, 432 bytes */
void FUN_003530f0(void)
{
    int h, w, x, y;
    if (g_1dde818 != 1 || g_9e9738 == 0) {
        FUN_00155ca0();
        return;
    }
    if (g_1dfbf28 >= 0.05f) {
        g_1dfbf28 = g_1dfbf28 - 0.05f;
    } else {
        g_1dde810 = 2;
        g_1dfbf28 = 0;
    }
    w = 192.0f * (1.0f - g_1dfbf28);
    h = 512.0f * (1.0f - g_1dfbf28);
    y = -16 + (240 - h / 2);
    x = 320 - w / 2;
    FUN_00302f50(x, y, -22477, w, h, 32, 0, 192, 512, 208, 0, 0, 90);
    FUN_00302f50(x, y, -22477, w, h, 32, 0, 192, 512, 255, 0, 1, 90);
}
