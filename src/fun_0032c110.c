#include "symbols.h"

extern char *FUN_001559f0(int c);
extern float FUN_0019f230(void);

/* FUN_0032c110 0x32C110, 208 bytes */
int FUN_0032c110(unsigned short *p, int unused, int c)
{
    unsigned short a = p[0];
    unsigned int b = p[1];
    char *s = FUN_001559f0(c);
    float f = FUN_0019f230();
    ((unsigned short *)(s + 0x242))[a] = (unsigned short)((float)b * f);
    return 2;
}
