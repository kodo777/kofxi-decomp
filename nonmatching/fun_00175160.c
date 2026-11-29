/* NON-MATCHING best attempt: best 87.3%: one shared local char *s assigned before the 2nd and 3rd gfx_drawString calls (s = g_3660c0[tens+20] / [ones+20]) fixes the 2nd call's arg schedule (84.3 -> 87.3); s only for the 2nd call or also s = s_366158 for the 1st call falls back to 84.3. Left: 1st call (target lwc1 f12 hoisted into prologue, 17.0 in v1), 3rd call (target: ones+20 first, then x/y lwc1, then string; ours beqzl hoists s1+20 into delay slot). Try separate locals for x2/y2 of 3rd call with s, or s declared before floats. */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define pad_getButtons FUN_00171cb0_shared_h
#define FUN_0019f6d0 FUN_0019f6d0_shared_h
#include "symbols.h"
#undef pad_getButtons
#undef FUN_0019f6d0

extern int FUN_0019f6d0(int a);
extern void side_setEntryGameOver(unsigned char idx);
extern unsigned short pad_getButtons(int a, int b);

/* FUN_00175160 0x175160, 896 bytes */
void FUN_00175160(int a)
{
    int tens, ones;
    float x, y;
    unsigned short in;
    char *s;

    gfx_drawString(g_363760[a], -4.0f, 17.0f, 512.0f, s_366158, g_9bd538, 0, 1, -1, 0);
    if (g_9b9e58 == 1) {
        if (FUN_0019f6d0(a) == 1) {
            g_9bda80 = 20;
            g_9bda82 = 60;
        }
    } else if (g_9b9e58 == 2) {
        if (FUN_0019f6d0(a) == 1) {
            g_9bda80 = 20;
            g_9bda82 = 60;
        }
    }
    tens = g_9bda80 / 10;
    ones = g_9bda80 % 10;
    x = g_363770[a * 4];
    y = g_363770[a * 4 + 1];
    if (tens != 0) {
        s = g_3660c0[tens + 20];
        gfx_drawString(x, y, 17.0f, 512.0f, s, g_9bd538, 0, 1, -1, 0);
    }
    s = g_3660c0[ones + 20];
    gfx_drawString(g_363770[a * 4 + 2], g_363770[a * 4 + 3], 17.0f, 512.0f, s, g_9bd538, 0, 1, -1, 0);
    if (--g_9bda82 < 0) {
        g_9bda82 = 59;
        if (--g_9bda80 < 0) {
            g_9bda80 = 0;
            g_9bdaf0 &= ~(1 << a);
            g_9bdaf0 |= (1 << a) * 4;
            side_setEntryGameOver(a & 0xff);
            g_9bda78 = 0;
            g_9bda7a = 59;
        }
    }
    in = pad_getButtons(a, 2);
    if (g_9bda80 < 18 && (unsigned short)(in & 0x1f00)) {
        if (--g_9bda80 < 0) {
            g_9bda80 = 0;
            g_9bda82 = 0;
            g_9bdaf0 &= ~(1 << a);
            g_9bdaf0 |= (1 << a) * 4;
            side_setEntryGameOver(a & 0xff);
            g_9bda78 = 0;
            g_9bda7a = 59;
        } else {
            g_9bda82 = 59;
        }
    }
}
