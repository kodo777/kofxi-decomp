#include "symbols.h"

/* gfx_setQuadCornerOffset 0x1786F0, 48 bytes */
/* desc: Sets the x and y offset of one of the four quad corners. */
void gfx_setQuadCornerOffset(float *p, unsigned char i, float x, float y)
{
    if (i < 4) {
        float *q = p + i * 2;
        q[0] = x;
        q[1] = y;
    }
}
