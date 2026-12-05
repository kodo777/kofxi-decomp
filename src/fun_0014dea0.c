#include "symbols.h"

extern float rand_gameUnitFloat(void);

/* FUN_0014dea0 0x14DEA0, 176 bytes */
unsigned int FUN_0014dea0(unsigned int a)
{
    unsigned char t = 2.0f * rand_gameUnitFloat();
    unsigned char c;
    if (t >= 2) t = 0;
    c = 10;
    c += t;
    return (a & ~0xFFF) | (c | 0x100);
}
