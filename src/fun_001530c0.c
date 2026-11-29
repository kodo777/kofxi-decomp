#include "symbols.h"

typedef struct E { unsigned short a, b; int c, d, e, f; } E;

/* FUN_001530c0 0x1530C0, 144 bytes */
int FUN_001530c0(E *dst, int idx)
{
    unsigned short *tbl = (unsigned short *)stage_getParamSection(9);
    int r = *tbl < idx;
    E *base = (E *)(tbl + 1);
    E *src;
    if (!r) {
        src = base + idx;
        r = 0;
        dst->a = src->a;
        dst->b = src->b;
        dst->c = src->c;
        dst->d = src->d;
        dst->e = src->e;
        dst->f = src->f;
    } else {
        r = -1;
    }
    return r;
}
