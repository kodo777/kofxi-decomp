#include "symbols.h"

extern float rand_gameUnitFloat(void);

static inline unsigned char add8(unsigned char x, unsigned char y)
{
    unsigned char z;
    z = y;
    z += x;
    return z;
}

/* FUN_0014ddf0 0x14DDF0, 176 bytes */
unsigned int FUN_0014ddf0(unsigned int a)
{
    unsigned char v = (unsigned char)(4.0f * rand_gameUnitFloat());
    if (v >= 4) {
        v = 0;
    }
    return (a & ~0xFFF) | (add8(v * 2, 1) | 0x100);
}
