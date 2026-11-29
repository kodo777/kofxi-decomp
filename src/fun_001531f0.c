#include "symbols.h"

typedef struct E1531f0 { unsigned short a, b; } E1531f0;

/* FUN_001531f0 0x1531F0, 112 bytes */
int FUN_001531f0(E1531f0 *dst, int idx)
{
    unsigned short *tbl = (unsigned short *)stage_getParamSection(6);
    int r = *tbl < idx;
    E1531f0 *base = (E1531f0 *)(tbl + 1);
    E1531f0 *src;
    if (!r) {
        src = base + idx;
        r = 0;
        dst->a = src->a;
        dst->b = src->b;
    } else {
        r = -1;
    }
    return r;
}
