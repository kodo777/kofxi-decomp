#include "symbols.h"

/* stage_setQuadColors 0x150EE0, 64 bytes */
/* desc: Writes four corner colours with a shared alpha into a four-vertex quad. */
void stage_setQuadColors(int *p, int a, int b, int c, int d, unsigned int e)
{
    unsigned int hi = (e & 0xff) << 24;
    p[5] = a | hi;
    p[6] = 0;
    p[12] = b | hi;
    p[13] = 0;
    p[19] = c | hi;
    p[20] = 0;
    p[26] = d | hi;
    p[27] = 0;
}
