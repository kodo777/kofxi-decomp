/* NON-MATCHING best attempt: best 98.1%: only slt dest reg (v1 vs v0) and bnez vs bnezl (-1 in delay slot) differ; tried early-return, if/else, base ptr before/after, char* base (constant-folds, unaligned lwl/lwr with ushort* +2) */
#include "symbols.h"

typedef struct E { unsigned short a, b; int c, d, e, f; } E;

/* FUN_001530c0 0x1530C0, 144 bytes */
int FUN_001530c0(E *dst, int idx)
{
    unsigned short *tbl = (unsigned short *)FUN_00152ae0(9);
    E *base = (E *)(tbl + 1);
    E *src;
    int r = -1;
    if (!(*tbl < idx)) {
        src = base + idx;
        r = 0;
        dst->a = src->a;
        dst->b = src->b;
        dst->c = src->c;
        dst->d = src->d;
        dst->e = src->e;
        dst->f = src->f;
    }
    return r;
}
