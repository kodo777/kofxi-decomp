#include "symbols.h"

/* director_setQuadUv 0x323BA0, 192 bytes */
/* desc: Fills the texture coordinates and colour of a four-vertex quad from a texel rectangle. */
void director_setQuadUv(float *p, short x, short y, short w, short h, int tw, int th, int c)
{
    float u0 = (float)x / (float)tw;
    float v0 = (float)y / (float)th;
    float u1 = (float)(x + w) / (float)tw;
    float v1 = (float)(y + h) / (float)th;
    p[3] = u0;
    p[4] = v0;
    ((int *)p)[5] = c;
    ((int *)p)[6] = 0;
    p[10] = u0;
    p[11] = v1;
    ((int *)p)[12] = c;
    ((int *)p)[13] = 0;
    p[17] = u1;
    p[18] = v0;
    ((int *)p)[19] = c;
    ((int *)p)[20] = 0;
    p[24] = u1;
    p[25] = v1;
    ((int *)p)[26] = c;
    ((int *)p)[27] = 0;
}
