/* NON-MATCHING best attempt: best 86.1%: optsweep pragma no_branch_likely is WRONG here (target uses beqzl twice; pragma -> 77.0%). Parked tier phase 2 tried: direct index-order stores v[0],v[4],v[6],v[2].. with no float temps (81.4%), f1=b->x computed before f0=t (83.6%, t/globals move to a4-a6 instead of t0-t2). Saved seed still best: only FP reg/schedule of t (f0) and reloaded b->x (f1) before v[4]/v[6] stores differs */
#include "symbols.h"

extern int *side_getOpponentPointTask(int);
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
    side_getOpponentPointTask(*(int *)(b + 0xdc));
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
