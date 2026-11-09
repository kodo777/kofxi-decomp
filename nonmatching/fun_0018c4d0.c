/* NON-MATCHING best attempt: best 99.6%: only FPU reg allocation differs (div.s/cvt/mul f0/f1 swapped); int locals with (short) casts, int return; operand order and float temps tried */
#include "symbols.h"

extern int FUN_0018ded0(int, int, int);
extern int FUN_0018c060(int, int, int);

/* FUN_0018c4d0 0x18C4D0, 304 bytes */
int FUN_0018c4d0(int a0, unsigned short a1, int a2, int a3, int t0, int t1, int t2)
{
    int r = 0;
    int s0 = (short)FUN_0018ded0(a0, a1, 2);
    int s1 = (short)FUN_0018c060(t0, t2, 0);
    if (s1 != 0) {
        int v = (short)FUN_0018ded0(a3, (unsigned short)t0, 1);
        float f = (float)s0 / 100.0f;
        float d = (float)(short)((short)s1 * (short)v / 100);
        int x = (short)(int)(f * d);
        if (x <= 0)
            x = 1;
        r = (short)-(short)x;
    }
    return r;
}
