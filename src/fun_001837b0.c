#include "symbols.h"

/* actor_getIncomingGuardClass 0x1837B0, 384 bytes */
/* desc: Returns the highest byte 0x4EA among the side's active attackers, remembering it on the actor. */
int actor_getIncomingGuardClass(char *self, int side)
{
    int i;
    int j;
    signed char best;
    char *q;
    char *p;

    best = -1;
    i = 0;
    q = (char *)&g_sides[side];
    p = q;
    for (; i < 3; i++, p += 4) {
        char *o = *(char **)(p + 0x78);
        if (o) {
            char *m = *(char **)(o + 0x10);
            int fl = *(int *)(m + 0x49c);
            if (!(fl & 0x800) && (!(fl & 0x400) || (*(int *)(self + 0x494) & 0x200)) && (*(int *)(m + 0x490) & 1)) {
                unsigned char v = *(unsigned char *)(m + 0x4ea);
                if (best < v) {
                    *(unsigned char *)(self + 0x4f5) = v;
                    best = v;
                }
            }
        }
    }
    for (j = 0; j < (g_settings.arcadeMode == 1 ? 8 : 16); q += 4, j++) {
        char *o = *(char **)(q + 0x100);
        if (o) {
            char *m = *(char **)(o + 0x10);
            int fl = *(int *)(m + 0x49c);
            if (!(fl & 0x800) && (!(fl & 0x400) || (*(int *)(self + 0x494) & 0x200)) && (*(int *)(m + 0x490) & 1)) {
                unsigned char v = *(unsigned char *)(m + 0x4ea);
                if (best < v) {
                    *(unsigned char *)(self + 0x4f5) = v;
                    best = v;
                }
            }
        }
    }
    if (best == -1)
        best = *(signed char *)(self + 0x4f5);
    return best;
}
