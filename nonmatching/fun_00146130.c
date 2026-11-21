/* NON-MATCHING best attempt: best 94.8%: int nx/ny results with per-branch (short) casts fixed the size (93->94.8%, sign-extend now in each branch); left: load order (target lbu f, lh x, lh y; ours lh x, lh y, lbu f regardless of decl order) and regalloc (target f=a1,x=a0,y=v1, result into x's reg; ours f=a0,x=v1,y=a1). Tried f decl first/last, short vs int results. */
#include "symbols.h"

extern short *FUN_00142270(int obj);
extern void FUN_00142d80(int obj, int b);

/* FUN_00146130 0x146130, 368 bytes */
int FUN_00146130(int unused, int obj, int b)
{
    short *p = FUN_00142270(obj);
    short x = p[0];
    short y = p[1];
    unsigned char f = *(unsigned char *)((char *)p + 140);
    int nx, ny;
    if (f & 2) {
        nx = (short)(x + *(short *)(obj + 132) * *(float *)(obj + 144));
    } else {
        nx = (short)(x - *(short *)(obj + 132) * *(float *)(obj + 144));
    }
    if (f & 1) {
        ny = (short)(y + *(short *)(obj + 134) * *(float *)(obj + 148));
    } else {
        ny = (short)(y - *(short *)(obj + 134) * *(float *)(obj + 148));
    }
    *(short *)(obj + 136) = nx;
    *(short *)(obj + 138) = ny;
    FUN_00142d80(obj, b);
    return 0;
}
