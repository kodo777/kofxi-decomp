/* NON-MATCHING best attempt: best 96.0%: target loads count lhu v1 BEFORE addiu a0,v0,2 (tbl stays live past the load); ours always emits addiu first and reuses v0 for the count. Retry also tried: *tbl++ in condition, n=*tbl then base=tbl+1, n=*tbl;tbl++ (folds +2 into offsets, 87%), struct {u16 count; Entry ent[]} with ent local or &tbl->ent[idx] (folds, early-return form gives beqzl+b), precomputed bool bad=*tbl<idx. Next: permuter, or a caller-visible struct type / different callee return type */
#include "symbols.h"

int FUN_00152f20(short *dst, int idx)
{
    unsigned short *tbl = (unsigned short *)FUN_00152ae0(10);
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
