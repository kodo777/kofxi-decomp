#include "symbols.h"

/* side_countKoByType 0x1A0DC0, 64 bytes */
/* desc: Increments the side's halfword counter at 0x1c selected by b2b when it scores a knockout. */
void side_countKoByType(int side)
{
    Side *s = &g_sides[side];
    unsigned short *p = (unsigned short *)s;
    p[s->b2b + 0xe]++;
}
