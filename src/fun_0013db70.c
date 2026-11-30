#include "symbols.h"

extern char *side_getPointActor(int p);
extern char *com_getCharRangeList(int p, int a, int b, int c);

/* com_getThreatRangeBand 0x13DB70, 256 bytes */
/* desc: Returns which of five distance bands a target falls in, using the matchup's range table. */
int com_getThreatRangeBand(char *a0, short *a1)
{
    char *p = side_getPointActor(*(int *)(a0 + 220));
    char *q;
    int d, k, i;
    unsigned char *r;

    if (p == 0) {
        return 0;
    }
    d = (int)math_fabsf((float)(*a1 - *(short *)a0));
    if (*(int *)(a0 + 1168) & 0x2000) {
        k = 9;
    } else {
        k = 8;
    }
    q = com_getCharRangeList(*(int *)(a0 + 220), *(unsigned short *)(a0 + 234), *(unsigned char *)(a0 + 247), 0);
    if (q == 0) {
        return 0;
    }
    r = (unsigned char *)(q + *(unsigned short *)(p + 234) * 72 + k * 6);
    for (i = 0; i < 4; i++, r++) {
        if (*r * 2 >= d) {
            break;
        }
    }
    return i;
}
