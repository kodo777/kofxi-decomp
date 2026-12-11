/* NON-MATCHING best attempt: declsweep 2026-12-11: declaration order swap0 gives 84.66% (was 84.42% as saved); best 84.4% (saved, peephole on). Parked retry 2026-11-26, 3 attempts with #pragma peephole off: 78.5%, same size. Peephole off leaves a redundant second dsll32/dsra32 pair on p (target has one), so the saved code is better. *(int*)p drops the sext entirely; (long long)p gives two. Swapping the 0x8001|hi<<32 operands changed nothing. Symbols g_700000c0/g_70000160 give the per-access lui shape but relocated (target is unrelocated); volatile literal casts still CSE one lui. Still open: p a7 vs s5, h in a1 vs a0 (0x1c0/0x280 rematerialised before FUN_0010cee0), h[1] stored before h[0] */
#include "symbols.h"

/* FUN_0031e820 0x31e820, 512 bytes */
void FUN_0031e820(void)
{
    int *src = &g_1da2a00;
    int i;
    int p;
    __int128 t;
    int *q;
    long long *h = (long long *)g_700000d0;
    g_1dc0370 = (int *)h;
    t = ((unsigned long long)0x80264000 << 32) | 0x8001;
    h[0] = t;
    h[1] = 0x51515151;
    p = (int)g_1dc0370 + 16;
    g_1dc0370 = (int *)p;
    for (i = 0; i < 4; i++) {
        int w = *src;
        int r = (w & 0xff0000) >> 16;
        int g = (w & 0xff00) >> 8;
        int b = w & 0xff;
        int x = (i & 1) ? 0x280 : 0;
        int y = (i >= 2) ? 0x1c0 : 0;
        *(int *)(long)p = r;
        src++;
        g_1dc0370[1] = g;
        g_1dc0370[2] = b;
        g_1dc0370[3] = 0x80;
        q = g_1dc0370;
        g_1dc0370 = q + 4;
        q[4] = x * 16 + 0x6c00;
        g_1dc0370[1] = y * 16 + 0x7200;
        g_1dc0370[2] = 0;
        g_1dc0370[3] = 0;
        p = (int)g_1dc0370 + 16;
        g_1dc0370 = (int *)p;
    }
    *(__int128 *)0x700000c0 = 0;
    *(int *)0x700000c0 = 0x10000009;
    *(__int128 *)0x70000160 = 0;
    *(int *)0x70000160 = 0x70000000;
    FUN_0010cee0(0, 0x1c0, 0x280);
    FUN_00102810(g_9be688, &g_700000c0);
    while (*(volatile unsigned int *)0x1000a000 & 0x100) ;
}
