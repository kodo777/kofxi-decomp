#include "symbols.h"

/* gfx_setQuadScale 0x178720, 16 bytes */
/* desc: Sets the two scale factors of a quad parameter block. */
void gfx_setQuadScale(float *p, float x, float y)
{
    p[8] = x;
    p[9] = y;
}
