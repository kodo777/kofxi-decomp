#include "symbols.h"

/* gfx_initQuadParams 0x178670, 128 bytes */
/* desc: Initialises a quad parameter block with zero corner offsets and unit scale. */
void gfx_initQuadParams(float *p)
{
    gfx_setQuadCornerOffset(p, 0, 0.0f, 0.0f);
    gfx_setQuadCornerOffset(p, 1, 0.0f, 0.0f);
    gfx_setQuadCornerOffset(p, 2, 0.0f, 0.0f);
    gfx_setQuadCornerOffset(p, 3, 0.0f, 0.0f);
    gfx_setQuadScale(p, 1.0f, 1.0f);
}
