/* NON-MATCHING best attempt: best 99.5%: only FP reg numbering in debug-box block (target w=f3,x=f5,h=f2; ours f0/f1 order); tried float locals x/y/fw/fh (worse 93-99%) */
#include "symbols.h"

extern int math_compareOp(int a, int b, int op);
extern void FUN_00143850(char *obj, unsigned short a);
extern void FUN_003046e0(float a, int col, int z, float *v, int n, float b);

/* FUN_001449b0 0x1449B0, 512 bytes */
int FUN_001449b0(unsigned short *p, char *obj)
{
    unsigned short a;
    unsigned short b;
    short w;
    short h;
    int r1, r2;
    a = p[0];
    w = (short)(p[3] * *(float *)(obj + 0x90));
    b = p[4];
    h = (short)(p[5] * *(float *)(obj + 0x94));
    r1 = math_compareOp(*(short *)(obj + 0x430), w, p[2]) & 0xffff;
    r2 = math_compareOp(*(short *)(obj + 0x432), h, b) & 0xffff;
    if (r1 != 0 && r2 != 0) {
        FUN_00143850(obj, a);
    }
    if (g_9ba208 & 0x800) {
        float v[10];
        v[0] = *(short *)obj;
        v[2] = *(short *)obj;
        v[4] = *(short *)obj + w * *(float *)(obj + 0x90);
        v[6] = *(short *)obj + w * *(float *)(obj + 0x90);
        v[8] = *(short *)obj;
        v[1] = *(short *)(obj + 2);
        v[3] = *(short *)(obj + 2) + h * *(float *)(obj + 0x94);
        v[5] = *(short *)(obj + 2) + h * *(float *)(obj + 0x94);
        v[7] = *(short *)(obj + 2);
        v[9] = *(short *)(obj + 2);
        FUN_003046e0(1.0f, 0xffff00, 0, v, 5, *(float *)(obj + 4));
    }
    return 6;
}
