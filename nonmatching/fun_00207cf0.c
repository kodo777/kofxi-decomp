/* NON-MATCHING best attempt: best 98.9%: (1) the -0xf00 fold is FIXED by an unsigned cast inside the ternary: v = g_9cb280 ? (int)((unsigned int)(*b*16+0x7100) - 0x8000)*448/480 + 0x8000 : *b*16+0x7100; (97.8->98.6%; (*b+0x710)<<4 also stops the fold but loses the sll/addiu 0x7100 distribution; else-first if/else keeps the beqzl layout but folds again). (2) *(__int128 *)q = 0x8026400000008001L; gives the pcpyld and the right schedule but stores with sq instead of sd (98.9%); next: try __int128 t=...; q[0]=(long)t or a union {__int128;long[2]} with the new ternary. (3) Remaining: p in v1 instead of s5 (target: q=g; g=q+16 puts q+16 in s5, slti in v1), regalloc only. opt_rotateloops off pragma hint is WRONG here (target loop is rotated; 67.2%). */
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
    *(__int128 *)q = 0x8026400000008001L;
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
        v = g_9cb280 ? (int)((unsigned int)(*b * 16 + 0x7100) - 0x8000) * 448 / 480 + 0x8000 : *b * 16 + 0x7100;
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
