/* NON-MATCHING best attempt: best ~90%: sp tables copied by 2x lh/sh loop (8 iters) in target; struct copy gives lq/sq, short-array loops get unrolled, pair-struct with casts nearly matches but base regs/andi differ; call arg order a2?2:1 ok */
#include "symbols.h"

typedef struct { short a, b; } P;
typedef struct { P p[8]; } Tbl;
extern Tbl g_tbl_363010;
extern Tbl g_tbl_363030;
extern unsigned short FUN_00171b30(int a, int b);

int FUN_00166eb0(int a, unsigned char k, int f)
{
    Tbl ta = g_tbl_363010;
    Tbl tb = g_tbl_363030;
    unsigned short v;
    if (f == 0) v = FUN_00171b30(a, 1) & 0xFF;
    else v = FUN_00171b30(a, 2) & 0xFF;
    if (k == 0) return 1;
    if (k == 1) {
        if (v == 0) return 1;
    } else if (k < 18) {
        unsigned short *pa = (unsigned short *)&ta;
        unsigned short *pb = (unsigned short *)&tb;
        if (pb[v & 0xF] & pa[k - 2]) return 1;
    } else if (k == 18) {
        if (v != 0) return 1;
    } else {
        unsigned short *pb = (unsigned short *)&tb;
        if (pb[v & 0xF] & ~pb[k - 3]) return 1;
    }
    return 0;
}
