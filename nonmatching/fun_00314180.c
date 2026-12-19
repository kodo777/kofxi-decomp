/* NON-MATCHING best attempt: best 83.3% (this run 83.0%, 3 tries): group D rule part broken: rule 3, the beqzl slot. Writing the if-arm as y = (int)src[1]*16 + 0x7100; y -= 0x8000; y = (y*0x1c0/480 + 0x8000) & ~0xf; (one variable with several defs, so no propagation) removes the -0xf00 fold and gives the target's addiu 0x7100 / addiu -0x8000, but beqzl + moved lwc1 becomes beqz + nop: the else-arm's first instruction (lwc1 4(a2)) is now blocked; the z-temp form keeps beqzl but folds. Next: keep the y form and find what blocks the slot (maybe give the else arm its own variable). Other fixes found: the tail uses literal addresses. __int128 *c = (__int128 *)0x700000c0; *c = 0; *(int *)c = t + 0x10000000; gives the target's store order. e must stay g_700000d0 + t*16 (symbol), because (c+t)[1] folds to 0xd0(v0). The loop pointer p: the target sign-extends at the loop head (dsll32/dsra32 s5,a1 before the first store). long p sign-extends at the def, and int p (81.1%) gives no sign-extension and spills to s-registers. Untried: int p with *(int *)(long)p. The head still stores h[1] before h[0]. The extra nop after the loop's bnez delay slot (0x314384) is still unexplained. */
#include "symbols.h"
#include "ee_hw.h"

/* FUN_00314180 0x314180, 688 bytes */
void FUN_00314180(unsigned int *a)
{
    unsigned int i;
    float *src = (float *)(a + 1);
    long long *h = (long long *)g_700000d0;
    int p;
    int *q;
    g_1dc0370 = (int *)h;
    h[0] = (unsigned long long)(a[0] >> 2) | 0x8026400000008000LL;
    h[1] = 0x51515151;
    p = (int)g_1dc0370 + 16;
    g_1dc0370 = (int *)p;
    for (i = 0; i < a[0]; i++) {
        int w = ((int *)src)[3];
        int n;
        int y;
        *(int *)(int)p =(w & 0xff0000) >> 16;
        g_1dc0370[1] = (w & 0xff00) >> 8;
        g_1dc0370[2] = w & 0xff;
        n = (((unsigned int)w & 0xff000000) >> 24) + 1;
        g_1dc0370[3] = n / 2;
        q = g_1dc0370;
        g_1dc0370 = q + 4;
        q[4] = (int)src[0] * 16 + 0x6c00;
        if (g_9cb280 != 0) {
            y = (int)src[1] * 16 + 0x7100;
            y -= 0x8000;
            y = (y * 0x1c0 / 480 + 0x8000) & ~0xf;
        } else {
            y = (int)src[1] * 16 + 0x7100;
        }
        g_1dc0370[1] = y;
        g_1dc0370[2] = -0x57cd;
        g_1dc0370[3] = 0;
        p = (int)g_1dc0370 + 16;
        g_1dc0370 = (int *)p;
        src += 4;
    }
    {
        __int128 *c = (__int128 *)0x700000c0;
        unsigned int t = a[0] * 2 + 1;
        *c = 0;
        *(int *)c = t + 0x10000000;
        (c + t)[1] = 0;
        *(int *)&(c + t)[1] = 0x70000000;
    }
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_700000c0);
    while (EE_HW_R32(D2_CHCR) & 0x100) ;
}
