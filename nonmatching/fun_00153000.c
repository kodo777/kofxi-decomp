/* NON-MATCHING best attempt: best 98.6%: only bounds check differs (target slt v0 + bnezl with li -1 in delay slot; ours slt at/bnez). Tried early return, ret init -1/0, if/else, base ptr before/after compare, idx<=count */
#include "symbols.h"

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

/* FUN_00153000 0x153000, 192 bytes */
int FUN_00153000(short *dst, int idx)
{
    Tbl153000 *tbl = (Tbl153000 *)FUN_00152ae0(11);
    Ent153000 *base = tbl->ent;
    Ent153000 *e;
    unsigned short a, b, c;
    int ret = -1;

    if (idx <= tbl->count) {
        ret = 0;
        e = base + idx;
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
    }
    return ret;
}
