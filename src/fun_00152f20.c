#include "symbols.h"

/* opt_propagation off around the function (found by scripts/optsweep.py --parked, 2026-11-25): without it 3 words differ */
#pragma push
#pragma opt_propagation off

/* desc: Unpacks panel record idx of stage parameter section 10, returning -1 if the index is out of range. */
int stage_getPanelRecord(short *dst, int idx)
{
    unsigned short *tbl = (unsigned short *)stage_getParamSection(10);
    unsigned short *e;
    unsigned short a, b, c;
    int bad = *tbl < idx;
    unsigned short *base = tbl + 1;
    if (!bad) {
        e = (unsigned short *)((char *)base + idx * 14);
        a = e[0];
        dst[0] = a & 0x1f;
        ((char *)dst)[12] = (a >> 12) & 0xf;
        dst[1] = ((short *)e)[1];
        dst[2] = ((short *)e)[2];
        b = e[3];
        dst[3] = b & 0xff;
        ((char *)dst)[16] = (b >> 8) & 3;
        ((char *)dst)[15] = (b >> 10) & 0x3f;
        dst[4] = e[4];
        dst[5] = e[5];
        c = e[6];
        ((char *)dst)[13] = c;
        ((char *)dst)[14] = (c >> 8) & 0x80;
        ((char *)dst)[17] = (c >> 8) & 0x7f;
        return 0;
    }
    return -1;
}
#pragma pop
