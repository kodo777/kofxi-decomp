#include "symbols.h"

/* side_countMemberKo 0x1A0E00, 80 bytes */
/* desc: Increments one of two counters of a side depending on whether the knocked-out member is member b01. */
void side_countMemberKo(int side, int v)
{
    Side *s = &g_sides[side];

    if (s->b01 == v) {
        s->h24++;
    } else {
        s->h26++;
    }
}
