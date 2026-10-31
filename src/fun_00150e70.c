#include "symbols.h"

/* FUN_00150e70 0x150E70, 112 bytes */
void FUN_00150e70(float *p, float a, float b, float c, float d, float e, float f)
{
    float u0 = a / e;
    float u1 = u0 + c / e;
    float v0 = b / f;
    float v1 = v0 + d / f;

    p[3] = u0;
    p[4] = v0;
    ((int *)p)[5] = -1;
    ((int *)p)[6] = 0;
    p[10] = u0;
    p[11] = v1;
    ((int *)p)[12] = -1;
    ((int *)p)[13] = 0;
    p[17] = u1;
    p[18] = v0;
    ((int *)p)[19] = -1;
    ((int *)p)[20] = 0;
    p[24] = u1;
    p[25] = v1;
    ((int *)p)[26] = -1;
    ((int *)p)[27] = 0;
}
