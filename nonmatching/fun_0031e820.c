/* NON-MATCHING best attempt: best 83.4%: 128-bit pcpyld const via unsigned long long->__int128 ok; p as long + (int*)(int)p gives dsll32/dsra32; still differs in register allocation (target uses s0-s6, 0x80 frame, w loaded into s6 before ternaries) and loop reg assignment */
#include "symbols.h"

/* FUN_0031e820 0x31e820, 512 bytes */
void FUN_0031e820(void)
{
    int i;
    int *src = &g_1da2a00;
    long p;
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
        int y = (i < 2) ? 0 : 0x1c0;
        *(int *)(int)p = r;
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
    g_700000c0 = 0;
    *(int *)&g_700000c0 = 0x10000009;
    g_70000160 = 0;
    *(int *)&g_70000160 = 0x70000000;
    FUN_0010cee0(0, 0x1c0, 0x280);
    FUN_00102810(g_9be688, &g_700000c0);
    while (g_1000a000 & 0x100) ;
}
