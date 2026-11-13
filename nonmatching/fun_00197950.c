/* NON-MATCHING best attempt: best 95.7%: final 4x3 clear loop is rolled in target (inner loop with nops before bnez) but CW unrolls it in ours; also objdiff shows a4-a7 vs t0-t3 naming only. Tried: uchar flags, int big with (short) casts, decl order i,j,big,flags,b,a, if/else swap, d temp, pointer-advance loop */
#include "symbols.h"
extern float math_fabsf(float f);

typedef struct Obj97 {
    char pad0[0xdc];
    unsigned int fdc;
    char pad1[0x382 - 0xe0];
    short v[4][3];
    char pad2[0x3a4 - 0x39a];
    unsigned short f3a4;
} Obj97;

void FUN_00197950(short *p0)
{
    Obj97 *o = (Obj97 *)p0;
    int i, j;
    int big = 0;
    unsigned char flags = 0;
    unsigned int b = (o->fdc & 0xc) >> 2;
    unsigned int a = (o->fdc & 0x30) >> 4;
    if (o->f3a4 & 0x40) {
        flags |= 3;
    } else {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                short s = o->v[i][j];
                if (s < 0) flags |= 2;
                if (s > 0) flags |= 1;
                if (!(math_fabsf(s) < big))
                    big = (short)math_fabsf(s);
            }
        }
    }
    if (flags == 3) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                short d = o->v[i][j];
                int *m = g_sides[i].memberPtr[j];
                if (m != 0) {
                    Obj97 *t = *(Obj97 **)((char *)m + 0x10);
                    t->v[b][a] -= d;
                }
                o->v[i][j] = 0;
            }
        }
        return;
    }
    if (big != 0) {
        if (flags & 1)
            *p0 = *p0 + big;
        else
            *p0 = *p0 + (short)-(short)big;
        if (*p0 < g_9bdb1c) *p0 = g_9bdb1c;
        if (g_9bdb1e < *p0) *p0 = g_9bdb1e;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                o->v[i][j] = 0;
            }
            p0 += 3;
            o = (Obj97 *)p0;
        }
    }
}
