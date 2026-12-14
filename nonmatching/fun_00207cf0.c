/* NON-MATCHING best attempt: best 98.9% (saved sq version kept). Retry 2026-12-15, 6 attempts: (a) __int128 local then q[0]=(long)w (block-local or top-declared) gives pcpyld+sd (opcode fixed) but stores q[1] 0x5151 before q[0] (schedule swap, 97.8%). (b) separate var r for the mid-loop reload, explicit p=g reloads for the second-half G[] writes, while-loop with i++ before a++: no change to s5/v1 swap. (c) do{...k=++i<4;...}while(k) with a user var k: second-half p/s5 now MATCHES target but k takes its own callee reg, shifting everything (88.8%). Next: combine (a) with a schedule fix, and find a way to create the slti before the loop-end lw g without a long-lived user var (colorsolve: n106 lw must be later-created than slti). */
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
    int r;
    __int128 w;

    long *q = (long *)g_700000d0;
    w = 0x8026400000008001L;
    g_1dc0370 = (int)q;
    q[0] = w;
    q[1] = 0x51515151;
    p = g_1dc0370 + 16;
    g_1dc0370 = p;
    for (i = 0; i < 4; i++) {
        *(int *)(long)p = c;
        G[1] = d;
        G[2] = e;
        G[3] = f;
        r = g_1dc0370;
        g_1dc0370 = r + 16;
        ((int *)r)[4] = *a * 16 + 0x6c00;
        v = g_9cb280 ? (int)((unsigned int)(*b * 16 + 0x7100) - 0x8000) * 448 / 480 + 0x8000 : *b * 16 + 0x7100;
        a++;
        b++;
        p = g_1dc0370;
        ((int *)p)[1] = v;
        p = g_1dc0370;
        ((int *)p)[2] = -0x57cd;
        p = g_1dc0370;
        ((int *)p)[3] = 0;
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
