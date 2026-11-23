/* NON-MATCHING best attempt: best 84.3%: same size now; (unsigned short)(in & 0x1f00) fixed the extra andi 0xffff, x/y preloaded as g_363770[a*4], [a*4+1] after tens/ones fixes s0/s1 layout and float hoist; if/else-if (switch is worse, 81.7%). Left: arg scheduling of all three FUN_001788c0 calls (target materialises 17.0/512.0 in v1/v0 late, string ptr first). float h=17,w=512 locals gave no change. */
#include "symbols.h"

extern int FUN_0019f6d0(int a);
extern void FUN_001a0be0(unsigned char idx);
extern unsigned short FUN_00171cb0(int a, int b);

/* FUN_00175160 0x175160, 896 bytes */
void FUN_00175160(int a)
{
    int tens, ones;
    float x, y;
    unsigned short in;

    FUN_001788c0(g_363760[a], -4.0f, 17.0f, 512.0f, s_366158, g_9bd538, 0, 1, -1, 0);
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
        FUN_001788c0(x, y, 17.0f, 512.0f, g_3660c0[tens + 20], g_9bd538, 0, 1, -1, 0);
    }
    FUN_001788c0(g_363770[a * 4 + 2], g_363770[a * 4 + 3], 17.0f, 512.0f, g_3660c0[ones + 20], g_9bd538, 0, 1, -1, 0);
    if (--g_9bda82 < 0) {
        g_9bda82 = 59;
        if (--g_9bda80 < 0) {
            g_9bda80 = 0;
            g_9bdaf0 &= ~(1 << a);
            g_9bdaf0 |= (1 << a) * 4;
            FUN_001a0be0(a & 0xff);
            g_9bda78 = 0;
            g_9bda7a = 59;
        }
    }
    in = FUN_00171cb0(a, 2);
    if (g_9bda80 < 18 && (unsigned short)(in & 0x1f00)) {
        if (--g_9bda80 < 0) {
            g_9bda80 = 0;
            g_9bda82 = 0;
            g_9bdaf0 &= ~(1 << a);
            g_9bdaf0 |= (1 << a) * 4;
            FUN_001a0be0(a & 0xff);
            g_9bda78 = 0;
            g_9bda7a = 59;
        } else {
            g_9bda82 = 59;
        }
    }
}
