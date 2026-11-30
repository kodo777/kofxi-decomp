#include "symbols.h"

/* director_setQuadAlpha 0x324230, 48 bytes */
/* desc: Replaces the alpha byte of the colour on all four quad vertices. */
void director_setQuadAlpha(unsigned int *p, unsigned char a)
{
    unsigned int v = (p[5] & 0xFFFFFF) | (a << 24);
    p[5] = v;
    p[12] = v;
    p[19] = v;
    p[26] = v;
}
