#include "symbols.h"

extern int FUN_001559f0(int a);

/* FUN_0032b6e0 0x32B6E0, 80 bytes */
int FUN_0032b6e0(unsigned short *p, int b, int c)
{
    unsigned short idx = p[0];
    unsigned short val = p[1];
    unsigned short *q = (unsigned short *)(FUN_001559f0(c) + idx * 2 + 0x242);
    *q -= val;
    return 2;
}
