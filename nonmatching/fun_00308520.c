/* NON-MATCHING best attempt: best 94.7%: regalloc now matches (second-loop base read from g_1d33ba0 instead of a local). Left: i=0 and %lo(q) scheduling at both loop setups. Full [i] indexing (85.7%) fixed that order but lost t's pointer increment; next: pointer t++ with g_1d33aa0[i]/g_1d33a20[i]/g_1d33b20[i] indexed. */
/* symbols.h declares these with other types; this attempt keeps its own (scripts/nmref.sh: SAME) */
#define g_1d33ba0 g_1d33ba0_symbols_h
#include "symbols.h"
#undef g_1d33ba0
extern int g_1d33ba0;

/* FUN_00308520 0x308520, 336 bytes */
/* 94.7%: regalloc matches; only i=0 / %lo(q) scheduling at both loop setups differs.
 * Full [i] indexing (85.7%) fixed that ordering but broke t's pointer increment:
 * next try pointer t++ with g_1d33aa0[i]/g_1d33a20[i]/g_1d33b20[i] indexed. */
void FUN_00308520(int *p)
{
    unsigned i;
    int a = *p;
    unsigned char *t;
    int *q;
    int *r;

    while (a & 0xf) a++;
    g_1d33ba0 = a;
    t = (unsigned char *)(long)a;
    a += 32;
    q = g_1d33aa0;
    r = g_1d33a20;
    for (i = 0; i < 32; i++) {
        if (*t) {
            *q = a;
            if (*t == 8) a += 0x400; else a += 0x40;
            *r = a;
            if (*t == 8) a += 0x400; else a += 0x40;
        } else {
            *q = 0;
        }
        t++; q++; r++;
    }
    t = (unsigned char *)(long)g_1d33ba0;
    q = g_1d33b20;
    for (i = 0; i < 32; i++) {
        if (*t) {
            *q = a;
            if (*t == 8) a += 0x10000; else a += 0x8000;
        } else {
            *q = 0;
        }
        t++; q++;
    }
    *p = a;
}
