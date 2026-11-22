/* NON-MATCHING best attempt: best 86.1%: ours 8 bytes short = 2 load-delay nops; diff is only FP reg/schedule: target converts t (f0) and reloaded b->x (f1) back to back before storing v[4]/v[6], ours stores f0 first and reuses one FP reg (the reload lh is present in both). Tried (parked tier): volatile short read of 2nd x, float temps computed before stores (identical 86.1%), chained v[4]=v[6]=t (worse). Earlier: x local, volatile, int x, m2c temp order */
#include "symbols.h"

extern int *FUN_00189f60(int);
extern void FUN_003046e0(float, float, int, int, float *, int);

/* FUN_00143c60 0x143c60, 384 bytes */
int FUN_00143c60(char *a, char *b)
{
    float v[12];
    float f0, f1, f2, f3;
    short t, d;
    int x;
    *(int *)(b + 0x470) |= 1;
    *(char **)(b + 0x478) = a;
    d = *(unsigned short *)(a + 2) * *(float *)(b + 0x90);
    FUN_00189f60(*(int *)(b + 0xdc));
    if (*(unsigned char *)(b + 0x8c) & 2) {
        x = *(short *)b;
        t = x + d;
    } else {
        x = *(short *)b;
        t = x - d;
    }
    if (g_9ba208 & 0x800) {
        v[0] = x;
        f2 = g_stage.outTop;
        f3 = g_stage.outBottom;
        f0 = t;
        f1 = *(short *)b;
        v[4] = f0;
        v[6] = f0;
        v[2] = f1;
        v[8] = f1;
        v[1] = f2;
        v[7] = f2;
        v[9] = f2;
        v[3] = f3;
        v[5] = f3;
        FUN_003046e0(1.0f, *(float *)(b + 4), 0xffff00, 0, v, 5);
    }
    return 2;
}
