#include "symbols.h"

/* FUN_0014a8f0 0x14A8F0, 64 bytes */
int FUN_0014a8f0(unsigned short *p)
{
    p[0] = p[0] | p[1];
    p[1] = 0;
    p[0] = p[0] & (unsigned short)~p[2];
    p[2] = 0;
    return 0;
}
