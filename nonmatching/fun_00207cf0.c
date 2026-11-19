/* NON-MATCHING best attempt: best 97.8%: retry findings: (1) __int128 t = ((unsigned long long)0x80264000<<32)|0x8001; q[0]=t; gives the pcpyld (as in 0x31e820) but CW then schedules ori 0x5151 before the first sd (97.0%); (2) splitting v = *b*16+0x7100; v -= 0x8000 into separate STATEMENTS (if/else, or a static inline helper) stops the -0xf00 fold, but if/else loses the beqzl+lh delay-slot fill and the b delay slot (nop x3, 93.1%); inside a ternary (comma expr, inline helper with one expression) it folds again. Next lever: statement form that keeps the beqzl layout (goto/else-first/do-while(0)), combine with __int128. p-in-s5 regalloc unchanged. */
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
