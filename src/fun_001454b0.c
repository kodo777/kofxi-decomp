#include "symbols.h"

extern int FUN_00142270(int obj);

/* FUN_001454b0 0x1454B0, 80 bytes */
int FUN_001454b0(unsigned short *p, int obj)
{
    unsigned short a = p[0];
    unsigned short b = p[1];
    unsigned short *q = (unsigned short *)(FUN_00142270(obj) + a * 2);
    q[515] += b;
    return 2;
}
