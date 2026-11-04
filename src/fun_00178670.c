#include "symbols.h"

extern void FUN_001786f0(float *p, unsigned char i, float x, float y);
extern void FUN_00178720(float *p, float x, float y);

/* FUN_00178670 0x178670, 128 bytes */
void FUN_00178670(float *p)
{
    FUN_001786f0(p, 0, 0.0f, 0.0f);
    FUN_001786f0(p, 1, 0.0f, 0.0f);
    FUN_001786f0(p, 2, 0.0f, 0.0f);
    FUN_001786f0(p, 3, 0.0f, 0.0f);
    FUN_00178720(p, 1.0f, 1.0f);
}
