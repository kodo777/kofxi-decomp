#include "symbols.h"
#include "scene.h"

/* actor_findMaxSideLevel 0x183930, 416 bytes */
/* desc: Returns the highest byte 0x4EA among eligible actors listed in a side record and stores it on the caller. */
signed char actor_findMaxSideLevel(char *self, int side)
{
    int i;
    long best;
    int j;
    int **q;

    best = -1;
    i = 0;
    q = (int **)&g_sides[side];   /* Side.memberPtr[] at q[30], the 0x100 table at q[64] */
    for (; i < 3; i++) {
        if (q[30 + i]) {
            char *o = *(char **)((char *)q[30 + i] + 0x10);
            unsigned f = *(unsigned *)(o + 0x49c);
            if (!(f & 0x800)) {
                if (!(f & 0x400) || (*(unsigned *)(self + 0x494) & 0x200)) {
                    if (g_settings.arcadeMode == 1 && (*(unsigned *)(o + 0x494) & 0x40000)) {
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
    for (j = 0; j < (g_settings.arcadeMode == 1 ? 8 : 16); q++, j++) {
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
