/* NON-MATCHING best attempt: best 84.7%: target is 8 bytes longer: the FUN_0010cee0 args reuse the loop-hoisted a1=0x1c0/a2=0x280 (no li) while all four post-loop 0x7000 luis stay separate (ours CSEs them to one and rematerialises the args). Tried 2026-12-16 (no change, byte-identical output each): locals width/height shared by loop and call (constant-propagated away), volatile casts on all four post-loop stores, post-loop stores+call in an inline helper taking (h,w). Untried: post-loop block as a real non-inline-expanded macro/asm-free form that defeats lui CSE, -O level pragma on the tail */
#include "symbols.h"
#include "ee_hw.h"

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
        int y = (i > 1) ? 0x1c0 : 0;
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
    while (EE_HW_R32(D2_CHCR) & 0x100) ;
}
