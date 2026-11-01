/* NON-MATCHING best attempt: best ~93%: retry2 (3 att) reached 92.8%: Side* indexed loops 86.8%; loop1 q[30+i] indexed + loop2 q++/q[64] puts best in v1 (as target) but then i takes v0 and base goes to a1; target computes side*0x248 before lui g_sides and inits i (a2) early, loop2 counter is a separate reg (t5); separate j counter no change. Next: try base expr (char*)g_sides+side*0x248 order, i declared/initialized before q */
#include "symbols.h"
#include "scene.h"

/* FUN_00183930 0x183930, 416 bytes */
signed char FUN_00183930(char *self, int side)
{
    int **q = (int **)&g_sides[side];
    long best = -1;
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        if (q[30 + i]) {
            char *o = *(char **)((char *)q[30 + i] + 0x10);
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
    for (j = 0; j < (g_92f35b == 1 ? 8 : 16); q++, j++) {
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
