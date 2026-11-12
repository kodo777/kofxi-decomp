/* NON-MATCHING best attempt: best 99.0%: only reg alloc differs (target x in a0/e in v1/*q in v0; ours x a1, sign-ext temp a0, *q v1). Tried: add/sub arm order, v[] slot mapping, e copy var, y local for *q, x local loaded in both arms */
#include "symbols.h"

extern short g_92f10c;
extern short g_92f10e;
extern short *FUN_00142270(char *obj);
extern void FUN_00143850(char *obj, unsigned short a);
extern void FUN_003046e0(float a, int col, int z, float *v, int n, float b);

int FUN_00147040(unsigned short *p, char *obj)
{
    unsigned short a = p[0];
    short d = (short)(p[1] * *(float *)(obj + 0x90));
    short *q = FUN_00142270(obj);
    short x;
    if (*(unsigned char *)(obj + 0x8c) & 2) {
        x = *(short *)obj;
        d = x + d;
    } else {
        x = *(short *)obj;
        d = x - d;
    }
    if (d < x) {
        if (*q >= d && x >= *q) FUN_00143850(obj, a);
    } else {
        if (*q >= x && d >= *q) FUN_00143850(obj, a);
    }
    if (g_9ba208 & 0x800) {
        float v[10];
        v[0] = *(short *)obj;
        v[2] = *(short *)obj;
        v[8] = *(short *)obj;
        v[4] = d;
        v[6] = d;
        v[1] = g_92f10c;
        v[7] = g_92f10c;
        v[9] = g_92f10c;
        v[3] = g_92f10e;
        v[5] = g_92f10e;
        FUN_003046e0(1.0f, 0xffff00, 0, v, 5, *(float *)(obj + 4));
    }
    return 2;
}
