/* NON-MATCHING best attempt: best ~93%: structure matches, only v0/v1 swap (best vs side-base ptr); tried decl orders, long vs signed char accumulator, p=q copy with p[30], loop incr order */
#include "symbols.h"

/* FUN_00183930 0x183930, 416 bytes */
signed char FUN_00183930(char *self, int side)
{
    int i;
    int **q = (int **)&g_sides[side];
    int **p = q;
    long best = -1;

    for (i = 0; i < 3; i++, p++) {
        if (p[30]) {
            char *o = *(char **)((char *)p[30] + 0x10);
            unsigned f = *(unsigned *)(o + 0x49c);
            if (!(f & 0x800)) {
                if (!(f & 0x400) || (*(unsigned *)(self + 0x494) & 0x200)) {
                    if (g_92f35b == 1 && (*(unsigned *)(o + 0x494) & 0x40000)) {
                        unsigned char v = *(unsigned char *)(o + 0x4ea);
                        if ((signed char)best < (int)v) {
                            *(unsigned char *)(self + 0x4f5) = v;
                            best = (signed char)v;
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < (g_92f35b == 1 ? 8 : 16); q++, i++) {
        if (q[64]) {
            char *o = *(char **)((char *)q[64] + 0x10);
            unsigned f = *(unsigned *)(o + 0x49c);
            if (!(f & 0x800)) {
                if (!(f & 0x400) || (*(unsigned *)(self + 0x494) & 0x200)) {
                    if (*(unsigned *)(o + 0x494) & 0x40000) {
                        unsigned char v = *(unsigned char *)(o + 0x4ea);
                        if ((signed char)best < (int)v) {
                            *(unsigned char *)(self + 0x4f5) = v;
                            best = (signed char)v;
                        }
                    }
                }
            }
        }
    }
    if ((signed char)best == -1) {
        best = *(signed char *)(self + 0x4f5);
    }
    return (signed char)best;
}
