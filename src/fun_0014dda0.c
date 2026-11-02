#include "symbols.h"

extern unsigned char FUN_0014d2a0(unsigned short *p);

/* FUN_0014dda0 0x14DDA0, 80 bytes */
int FUN_0014dda0(int a, unsigned short **b)
{
    unsigned char c = 0x30;
    c += FUN_0014d2a0(*b);
    return (a & ~0xFFF) | (c | 0x100);
}
