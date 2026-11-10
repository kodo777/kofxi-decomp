/* NON-MATCHING best attempt: best 93.0%: regalloc differs (target x=a0,y=v1,f=a1; ours x=v1,y=a1,f=a0, extra dsll32 for y); tried decl order, int locals, result temps, inline p[] reads */
#include "symbols.h"

extern short *FUN_0018a010(int obj);
extern void FUN_00142d80(int obj, int b);

/* FUN_001462a0 0x1462A0, 368 bytes */
int FUN_001462a0(int unused, int obj, int b)
{
    short *p = FUN_0018a010(*(int *)(obj + 220));
    short x = p[0];
    short y = p[1];
    unsigned char f = *(unsigned char *)((char *)p + 140);
    if (f & 2) {
        x = x + *(short *)(obj + 132) * *(float *)(obj + 144);
    } else {
        x = x - *(short *)(obj + 132) * *(float *)(obj + 144);
    }
    if (f & 1) {
        y = y + *(short *)(obj + 134) * *(float *)(obj + 148);
    } else {
        y = y - *(short *)(obj + 134) * *(float *)(obj + 148);
    }
    *(short *)(obj + 136) = x;
    *(short *)(obj + 138) = y;
    FUN_00142d80(obj, b);
    return 0;
}
