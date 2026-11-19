/* NON-MATCHING best attempt: best 98.6%: retry 6 attempts. ret=-1 init + if(count>=idx) = 98.6% (slt v1/bnez). Copy-body-first if/else (if(count>=idx){ret=0;...}else ret=-1;) gives target bnezl v0 + li -1 in slot, BUT then base=tbl+2 addiu is hoisted before the count lhu (95.6%). Need that branch form plus count load first: tried &tbl->ent[idx] in body (95.5%), u16 *p; count=*p++ (95.3%). Not yet tried: base computed inside the if body as a separate local, volatile count read, early-return/ret var combos with copy-first if/else */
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
    unsigned short *p = (unsigned short *)FUN_00152ae0(11);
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
