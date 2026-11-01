/* NON-MATCHING best attempt: best 94.3%: same size, only regalloc differs (saved base lands in a2 not a1, const 8 in a1 not a2; lui/addiu order at loop setup). Tried local decl orders, (long) cast for dsll32/dsra32 sign-extend, base var placement. */
#include "symbols.h"

/* FUN_00308520 0x308520, 336 bytes */
void FUN_00308520(int *p)
{
    unsigned i;
    int a = *p;
    unsigned char *t;
    int *q;
    int *r;
    int base = 0;

    while (a & 0xf) a++;
    base = a;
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
    t = (unsigned char *)(long)base;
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
