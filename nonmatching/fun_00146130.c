/* NON-MATCHING best attempt: best 93.0%: regalloc differs (ours x=v1,y=a1,f=a0 vs target x=a0,y=v1,f=a1; extra dsll32 for y before branch); tried temp/order/int-vs-short variants */
#include "symbols.h"

extern short *FUN_00142270(int obj);
extern void FUN_00142d80(int obj, int b);

/* FUN_00146130 0x146130, 368 bytes */
int FUN_00146130(int unused, int obj, int b)
{
    short *p = FUN_00142270(obj);
    unsigned char f = *(unsigned char *)((char *)p + 140);
    short y = p[1];
    short x = p[0];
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
