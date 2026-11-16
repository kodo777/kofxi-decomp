/* NON-MATCHING best attempt: best 97.8%: remaining diffs: p lives in v1 instead of s5 (regalloc), -0x8000 folded into 0x7100 (target adds 0x7100 then -0x8000 separately), pcpyld for first 128-bit constant not produced (we emit two sd from lui/ori). Tried: g_1dc0370 as volatile int, ternary vs if/else, temp t (optimized away) */
/* symbols.h declares these with other types; this attempt keeps its own (scripts/nmref.sh: SAME) */
#define g_1dc0370 g_1dc0370_symbols_h
#include "symbols.h"
#undef g_1dc0370
extern volatile int g_1dc0370;

#define G ((int *)g_1dc0370)

/* FUN_00207cf0 0x207CF0, 544 bytes */
void FUN_00207cf0(short *a, short *b, unsigned char c, unsigned char d, unsigned char e, unsigned char f)
{
    int i;
    int p;
    int v;
    int t;

    long *q = (long *)g_700000d0;
    g_1dc0370 = (int)q;
    q[0] = 0x8026400000008001L;
    q[1] = 0x51515151;
    p = g_1dc0370 + 16;
    g_1dc0370 = p;
    for (i = 0; i < 4; i++) {
        *(int *)(long)p = c;
        G[1] = d;
        G[2] = e;
        G[3] = f;
        p = g_1dc0370;
        g_1dc0370 = p + 16;
        ((int *)p)[4] = *a * 16 + 0x6c00;
        v = g_9cb280 ? (((t = *b * 16 + 0x7100) - 0x8000) * 448 / 480 + 0x8000) : *b * 16 + 0x7100;
        a++;
        b++;
        G[1] = v;
        G[2] = -0x57cd;
        G[3] = 0;
        p = g_1dc0370 + 16;
        g_1dc0370 = p;
    }
    g_700000c0 = 0;
    *(int *)&g_700000c0 = 0x10000009;
    g_70000160 = 0;
    *(int *)&g_70000160 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_700000c0);
    while (g_1000a000 & 0x100)
        ;
}
