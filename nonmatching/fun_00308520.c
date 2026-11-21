/* NON-MATCHING best attempt: best 98.8%: hoisting 'i = 0;' above t's setup in both loops (for (; i < 32; i++)) fixed loop 1 fully. Left: loop 2 register permutation (target t=t1,q=t0,i=a3; ours t=t0,q=a3,i=t1). for (i = 0;..) in loop 2 gives right regs but wrong %lo/i=0 order (96.5%); i=0 between t and q: no change. Next: separate counter j for loop 2, or permuter (register-only). */
/* symbols.h declares these with other types; this attempt keeps its own (scripts/nmref.sh: SAME) */
#define g_1d33ba0 g_1d33ba0_symbols_h
#include "symbols.h"
#undef g_1d33ba0
extern int g_1d33ba0;

/* FUN_00308520 0x308520, 336 bytes */
/* 98.8%: hoisting `i = 0;` above t's setup (for (; i < 32; i++)) fixed loop 1 entirely.
 * Loop 2 now has the right schedule but a register permutation: target t=t1,q=t0,i=a3;
 * ours t=t0,q=a3,i=t1. for (i = 0;...) in loop 2 restores regs but loses the schedule (96.5%);
 * i = 0 between t and q: no change. Next: separate counter j for loop 2, or permuter. */
void FUN_00308520(int *p)
{
    unsigned i;
    int a = *p;
    unsigned char *t;
    int *q;
    int *r;

    while (a & 0xf) a++;
    g_1d33ba0 = a;
    i = 0;
    t = (unsigned char *)(long)a;
    a += 32;
    q = g_1d33aa0;
    r = g_1d33a20;
    for (; i < 32; i++) {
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
    i = 0;
    t = (unsigned char *)(long)g_1d33ba0;
    q = g_1d33b20;
    for (; i < 32; i++) {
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
