/* NON-MATCHING best attempt: best 95.8%: first loop matches; second loop regs differ (target i2=s3,y=s0,j2=s2,x2=s4; ours i2=s0,y=s2,j2=s3). Tried decl order permutations, separate y2 (worse), comma-init for/j,x. g_3d4c58 ushort table added */
#include "symbols.h"

extern void FUN_0020da70(int, int, int, int, int, int);

/* FUN_003476e0 0x3476E0, 240 bytes */
void FUN_003476e0(int a0)
{
    int i, t, y, j, x;
    int i2, x2, j2;
    t = g_3d4c58[a0];

    y = 128;
    for (i = 0; i < 9; i++) {
        for (j = 0, x = 208; j < 5; j++) {
            FUN_0020da70(x, y, 128, 128, 128, t);
            t++;
            x += 32;
        }
        y += 32;
    }
    y = 128;
    for (i2 = 0; i2 < 9; i2++) {
        for (j2 = 0, x2 = 400; j2 < 5; j2++) {
            FUN_0020da70(x2, y, 128, 128, 128, t);
            t++;
            x2 += 32;
        }
        y += 32;
    }
}
