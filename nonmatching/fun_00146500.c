/* NON-MATCHING best attempt: best 99.9%: only FPU reg choice differs in the 4 obj-side adda/madd sequences (target cvt of the short local gets f5 and the f90/f94 load f4; ours swapped). Tried operand order of w1*f90, explicit float casts, local order; operand order only swaps madd args */
#include "symbols.h"

extern int FUN_00142270(int);
extern void FUN_00143850(char *obj, unsigned short a);
extern void FUN_003046e0(float a, int col, int z, float *v, int n, float b);
extern float math_fabsf(float x);

/* FUN_00146500 0x146500, 1616 bytes */
int FUN_00146500(unsigned short *p, char *obj)
{
    char *t;
    short hit = 0;
    unsigned short a = p[0];
    short w1 = p[1] * *(float *)(obj + 0x90);
    short h1 = p[2] * *(float *)(obj + 0x90);
    short w2 = p[3] * *(float *)(obj + 0x90);
    short h2 = p[4] * *(float *)(obj + 0x94);
    short flag = *(short *)(p + 5);
    short qw;
    short qh;
    short x, y;
    short dx;
    short dy;
    t = (char *)FUN_00142270((int)obj);
    qw = *(unsigned char *)(t + 0x357) * *(float *)(t + 0x90);
    qh = *(unsigned char *)(t + 0x358) * *(float *)(t + 0x94);
    if (*(unsigned char *)(obj + 0x8c) & 2)
        x = *(short *)obj + *(float *)(obj + 0x90) * (float)w1;
    else
        x = *(short *)obj - *(float *)(obj + 0x90) * (float)w1;
    if (*(unsigned char *)(obj + 0x8c) & 1)
        y = *(short *)(obj + 2) + *(float *)(obj + 0x94) * (float)h1;
    else
        y = *(short *)(obj + 2) - *(float *)(obj + 0x94) * (float)h1;
    {
        short tx, ty;
        if (*(unsigned char *)(t + 0x8c) & 2)
            tx = *(short *)t + *(short *)(t + 0x350) * *(float *)(t + 0x90);
        else
            tx = *(short *)t - *(short *)(t + 0x350) * *(float *)(t + 0x90);
        if (*(unsigned char *)(t + 0x8c) & 1)
            ty = *(short *)(t + 2) + *(short *)(t + 0x352) * *(float *)(t + 0x94);
        else
            ty = *(short *)(t + 2) - *(short *)(t + 0x352) * *(float *)(t + 0x94);
        dx = math_fabsf(tx - x);
        dy = math_fabsf(ty - y);
        if (dx <= qw + w2 && dy <= qh + h2)
            hit = 1;
    }
    if (flag == 0 && hit == 1) {
        FUN_00143850(obj, a);
    } else if (flag == 1 && hit == 0) {
        FUN_00143850(obj, a);
    }
    if (g_9ba208 & 0x800) {
        float v[10];
        v[0] = x - w2;
        v[2] = x - w2;
        v[8] = x - w2;
        v[4] = x + w2;
        v[6] = x + w2;
        v[1] = y - h2;
        v[7] = y - h2;
        v[9] = y - h2;
        v[3] = y + h2;
        v[5] = y + h2;
        FUN_003046e0(1.0f, 0xffff00, 0, v, 5, *(float *)(obj + 4));
    }
    return 6;
}
