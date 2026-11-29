#include "symbols.h"


/* desc: Zeroes the side's table of per-category counters at vec. */
void side_clearBonusCounters(int slot) {
    Side *s = &g_sides[slot];
    char *p = (char *)s;
    int i = 0;
    do {
        Side *q = (Side *)p;
        q->vec[0].a = 0; q->vec[0].b = 0; q->vec[0].c = 0;
        i += 5;
        q->vec[1].a = 0; q->vec[1].b = 0; q->vec[1].c = 0;
        q->vec[2].a = 0; q->vec[2].b = 0; q->vec[2].c = 0;
        q->vec[3].a = 0; q->vec[3].b = 0; q->vec[3].c = 0;
        q->vec[4].a = 0; q->vec[4].b = 0; q->vec[4].c = 0;
        p += 30;
    } while (i < 6);
    s->vec[i].a = 0;
    s->vec[i].b = 0;
    s->vec[i].c = 0;
}
