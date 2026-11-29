#include "symbols.h"

/* gfx_makeVertex 0x15CA40, 64 bytes */
/* desc: builds a 4-word vertex from x, colour, y, z */
void gfx_makeVertex(float *d, float x, int w, float y, float z)
{
    volatile float v[4];

    v[0] = x;
    *(volatile int *)&v[3] = w;
    v[1] = y;
    v[2] = z;
    d[0] = v[0];
    d[1] = v[1];
    d[2] = v[2];
    d[3] = v[3];
}
