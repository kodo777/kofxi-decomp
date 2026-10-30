#include "symbols.h"

/* FUN_001786f0 0x1786F0, 48 bytes */
void FUN_001786f0(float *p, unsigned char i, float x, float y)
{
    if (i < 4) {
        float *q = p + i * 2;
        q[0] = x;
        q[1] = y;
    }
}
