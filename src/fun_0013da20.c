#include "symbols.h"

extern char *side_getPointActor(int p);
extern char *com_getCharRangeList(int p, int a, int b, int c);
extern int com_getCornerState(char *, char *, int, int);

/* com_updateRangeZone 0x13DA20, 336 bytes */
/* desc: Computes a corner or distance zone relative to the opponent and stores it on the actor. */
int com_updateRangeZone(char *a0)
{
    char *p = side_getPointActor(*(int *)(a0 + 220));
    char *t;
    int r, d, i;
    unsigned char *q;
    if (p == 0) return 0;
    t = com_getCharRangeList(*(int *)(a0 + 220), *(unsigned short *)(a0 + 234), *(unsigned char *)(a0 + 247), 0);
    if (t == 0) return 0;
    t = t + *(unsigned short *)(p + 234) * 72;
    r = com_getCornerState(a0, p, *(unsigned char *)(t + 0x3c) * 2, *(unsigned char *)(t + 0x42) * 2);
    if (r != 0) {
        r = r + 4;
        *(char *)(a0 + 597) = r;
        return r;
    } else {
        d = (int)math_fabsf((float)(*(short *)p - *(short *)a0));
        r = com_getSituationIndex(a0);
        t = com_getCharRangeList(*(int *)(a0 + 220), *(unsigned short *)(a0 + 234), *(unsigned char *)(a0 + 247), 0);
        if (t == 0) return 0;
        q = (unsigned char *)(t + *(unsigned short *)(p + 234) * 72 + r * 6);
        for (i = 0; i < 4; i++) {
            if (!(*q * 2 < d)) break;
            q++;
        }
        r = i;
    }
    *(char *)(a0 + 597) = r;
    return r;
}
