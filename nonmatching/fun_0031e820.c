/* NON-MATCHING best attempt: best 84.4%: int p + *(int*)(long)p gives target's sext-at-use only (no sext at def); (i>=2)?0x1c0:0 gives bnezl (slti lands in v0 not at); literal (int*)0x1000a000 / 0x700000c0 stores match target's unrelocated lui/sq (target lui per access, ours CSEs one lui), call arg &g_700000c0 stays symbol, h must be g_700000d0 symbol (literal gives ori). Remaining: p colours a7 not s5 (shifts src/i/luis by one reg), h in a1 not a0 so 0x1c0/0x280 are rematerialised before FUN_0010cee0, h[1] stored before h[0] */
#include "symbols.h"

/* FUN_0031e820 0x31e820, 512 bytes */
void FUN_0031e820(void)
{
    int i;
    int *src = &g_1da2a00;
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
