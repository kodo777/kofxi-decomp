/* NON-MATCHING best attempt: best 98.1%: retry tried 3 more: early return -1 with else (83.6%), r=-1/r=0 if/else (83.6%), if(idx<=*tbl){copy;return 0;} return -1 (93.7%: bnezl+li -1 structure now right, but lhu goes to v0 and slt to at, base addiu before lhu). Untried: int n=*tbl temp, base computed after compare in that last form, volatile/struct-header type for tbl */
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
