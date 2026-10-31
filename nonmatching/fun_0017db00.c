/* NON-MATCHING best attempt: best 76.6%: loop body matches; register allocation of loop pointers (t0/a3/t1 vs a3/a4/a5) and hoisted 0xFF reg (a1) differ; tried for/do-while, split g_9bb831, unsigned char temps, register m */
#include "symbols.h"
#include "../include/scene.h"

/* FUN_0017db00 0x17DB00, 160 bytes */
void FUN_0017db00(void)
{
    int i;
    unsigned char *p;
    Side *s;
    int *a;
    unsigned char *b;

    register unsigned char m = 0xFF;
    unsigned char t;

    t = m & g_9bb830[0];
    t = t & g_9bb831;
    if (t & 0x80) {
        s = g_sides;
        p = g_9bb830;
        i = 0;
        do {
            i++;
            a = *(int **)((char *)s + 0x68);
            *p &= 0x7F;
            a[2] = g_363c40[*p];
            p++;
            s = (Side *)((char *)s + 0x248);
            b = (unsigned char *)a[4];
            b[1] = 0;
            b[2] = 0;
            b[3] = 0;
        } while (i < 2);
    }
}
