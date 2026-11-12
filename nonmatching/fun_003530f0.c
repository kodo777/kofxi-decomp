/* NON-MATCHING best attempt: best 95.9%: y=(240-h/2)-16 gets folded into the call (target keeps s1=y, s0=x with separate addiu -16 after w/2 shift); h/w regs match, x/y regs swapped. Tried decl order, statement order, y-=16 forms */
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
    y = 240 - h / 2;
    x = 320 - w / 2;
    y = y - 16;
    FUN_00302f50(x, y, -22477, w, h, 32, 0, 192, 512, 208, 0, 0, 90);
    FUN_00302f50(x, y, -22477, w, h, 32, 0, 192, 512, 255, 0, 1, 90);
}
