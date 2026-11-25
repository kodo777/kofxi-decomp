/* NON-MATCHING best attempt: best 83.3% (this run 74.3%): the queue's optsweep hint opt_rotateloops off makes it worse (66.0%): the target loop IS rotated (beqz s5 guard + bnez back-edge). An inline scaleY() called from the if-arm still folds to -0xf00. #pragma opt_propagation off around the saved code keeps the target's separate addiu 0x7100 / addiu -0x8000 in the if-arm (fold gone) but the function grows to 720 bytes (ori 0x8000 const hoisted, other propagation lost). Next: find a source form that blocks only that fold (e.g. a z temp reused elsewhere) under default opts, or opt_propagation off plus fixes for the rest */
#include "symbols.h"

/* FUN_00314180 0x314180, 688 bytes */
void FUN_00314180(unsigned int *a)
{
    unsigned int i;
    float *src = (float *)(a + 1);
    long long *h = (long long *)g_700000d0;
    long p;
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
        *(int *)(int)p = (w & 0xff0000) >> 16;
        g_1dc0370[1] = (w & 0xff00) >> 8;
        g_1dc0370[2] = w & 0xff;
        n = (((unsigned int)w & 0xff000000) >> 24) + 1;
        g_1dc0370[3] = n / 2;
        q = g_1dc0370;
        g_1dc0370 = q + 4;
        q[4] = (int)src[0] * 16 + 0x6c00;
        if (g_9cb280 != 0) {
            int z = (int)src[1] * 16 + 0x7100;
            z = z - 0x8000;
            y = (z * 0x1c0 / 480 + 0x8000) & ~0xf;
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
        unsigned int t = a[0] * 2 + 1;
        char *e = g_700000d0 + t * 16;
        g_700000c0 = 0;
        *(int *)&g_700000c0 = t + 0x10000000;
        *(__int128 *)e = 0;
        *(int *)e = 0x70000000;
    }
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_700000c0);
    while (g_1000a000 & 0x100) ;
}
