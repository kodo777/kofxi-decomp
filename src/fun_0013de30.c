#include "symbols.h"

extern char *side_getPointActor(int p);
extern char *com_getCharRangeList(int p, int a, int b, int c);

/* com_isThreatInHeightRange 0x13DE30, 320 bytes */
/* desc: Tests the attacker's vertical position against the per-matchup height window from the AI data table. */
int com_isThreatInHeightRange(char *a, char *b)
{
    char *o;
    char *t;
    int s;
    int x, y;

    o = side_getPointActor(*(int *)(a + 220));
    if (o == 0) {
        return 0;
    }
    if (*(int *)(a + 1168) & 0x2000) {
        s = 9;
    } else {
        s = 8;
    }
    t = com_getCharRangeList(*(int *)(a + 220), *(unsigned short *)(a + 234), *(unsigned char *)(a + 247), 0);
    if (t == 0) {
        return 0;
    }
    t = t + *(unsigned short *)(o + 234) * 72 + s * 6;
    x = *(unsigned char *)(t + 4) * 2;
    y = *(unsigned char *)(t + 5) * 2;
    if (x == 0 && y == 0) {
        return 1;
    }
    if (s == 8) {
        if (*(short *)(b + 2) <= g_stage.marginBottom - x && *(short *)(b + 2) >= g_stage.marginBottom - y) {
            return 1;
        }
    } else {
        if (*(short *)(b + 2) <= *(short *)(a + 2) + x && *(short *)(b + 2) >= *(short *)(a + 2) - y) {
            return 1;
        }
    }
    return 0;
}
