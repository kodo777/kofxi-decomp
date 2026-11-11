/* NON-MATCHING best attempt: best 99.1%: only register allocation differs (ours side=s0,sp=s1,p=s2; target side=s2,sp=s1,p=s0). Tried local declaration order permutations, for(j=0,p=row) init, hoisting p; permuter candidate */
#include "symbols.h"

extern int versus_clampedDiff(int a);
extern void FUN_0018d010(int a, int b, int c);

/* FUN_0018ce80 0x18CE80, 400 bytes */
void FUN_0018ce80(char *o)
{
    int i;
    int j;
    char *row = o + 0x4a6;
    short *p;
    char *sp;
    unsigned char side;
    side = (*(unsigned int *)(o + 0xdc) & 0xc) >> 2;
    sp = (char *)&g_sides[0] + side * 0x248;

    for (i = 0; i < 2; i++) {
        for (j = 0, p = (short *)row; j < 3; j++) {
            if (i == 0) {
                if (g_gameMode == 13 && versus_clampedDiff(side) >= 5) {
                    p[0x34 / 2] = 0;
                }
                if (!(*(unsigned int *)(o + 0x49c) & 0x4000000)) {
                    *(int *)(sp + 0x38) += p[0x34 / 2];
                } else {
                    if (p[0x34 / 2] <= 0) {
                        *(int *)(sp + 0x38) += p[0x34 / 2];
                    }
                }
                p[0x34 / 2] = 0;
            } else {
                if (g_gameMode == 13 && versus_clampedDiff(side) >= 3) {
                    p[0x34 / 2] = 0;
                }
                *(int *)(sp + 0x38) += p[0x34 / 2];
                p[0x34 / 2] = 0;
            }
            FUN_0018d010(i, j, side);
            p++;
        }
        row += 6;
        sp += 4;
    }
}
