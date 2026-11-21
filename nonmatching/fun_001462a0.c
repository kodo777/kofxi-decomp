/* NON-MATCHING best attempt: best 99.3%: int f = *(unsigned char *)(p+140) declared FIRST (before x/y) plus int nx/ny results with per-branch (short) casts fixed lbu order and f=a1 (93->99.3%); only x/y regs swapped now (target x=a0,y=v1; ours x=v1,y=a0). Next to try: declare y before x (short y, x; then assign; keep int nx,ny in the decl block), or ny before nx. Same fix likely applies to 0x146130/0x145fc0/0x145e50. */
#include "symbols.h"

extern short *FUN_0018a010(int obj);
extern void FUN_00142d80(int obj, int b);

/* FUN_001462a0 0x1462A0, 368 bytes */
int FUN_001462a0(int unused, int obj, int b)
{
    short *p = FUN_0018a010(*(int *)(obj + 220));
    int f = *(unsigned char *)((char *)p + 140);
    short x = p[0];
    short y = p[1];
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
