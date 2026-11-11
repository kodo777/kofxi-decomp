/* NON-MATCHING best attempt: best 86.1%: ours 8 bytes short; target reloads x (lh) for the second float temp and keeps first vertex from branch-loaded v1, ours CSEs both loads; tried x local, volatile, int x, m2c temp order */
#include "symbols.h"

extern short g_92f10c;
extern short g_92f10e;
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
        f0 = t;
        f1 = *(short *)b;
        v[4] = f0;
        v[6] = f0;
        v[2] = f1;
        v[8] = f1;
        f2 = g_92f10c;
        f3 = g_92f10e;
        v[1] = f2;
        v[7] = f2;
        v[9] = f2;
        v[3] = f3;
        v[5] = f3;
        FUN_003046e0(1.0f, *(float *)(b + 4), 0xffff00, 0, v, 5);
    }
    return 2;
}
