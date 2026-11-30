#include "symbols.h"

/* opt_propagation off around the function (found by scripts/optsweep.py --parked, 2026-11-25): without it 9 words differ */
#pragma push
#pragma opt_propagation off

typedef struct {
    unsigned short w0;
    short w1;
    short w2;
    unsigned short w3;
    unsigned short w4;
} Ent153000;

typedef struct {
    unsigned short count;
    Ent153000 ent[1];
} Tbl153000;

/* stage_getObjectRecord 0x153000, 192 bytes */
/* desc: Unpacks object record idx of stage parameter section 11, returning -1 if the index is out of range. */
int stage_getObjectRecord(short *dst, int idx)
{
    unsigned short *p = (unsigned short *)stage_getParamSection(11);
    unsigned short count = *p++;
    Ent153000 *e;
    unsigned short a, b, c;
    int ret;

    if (count >= idx) {
        ret = 0;
        e = (Ent153000 *)p + idx;
        a = e->w0;
        dst[0] = a & 0x1f;
        ((char *)dst)[13] = (a >> 12) & 0xf;
        ((char *)dst)[14] = (a >> 10) & 3;
        dst[1] = e->w1;
        dst[2] = e->w2;
        b = e->w3;
        dst[3] = b & 0x3fff;
        dst[4] = (b >> 14) & 3;
        c = e->w4;
        dst[5] = c & 0x3fff;
        ((char *)dst)[12] = (c >> 14) & 3;
    } else {
        ret = -1;
    }
    return ret;
}
#pragma pop
