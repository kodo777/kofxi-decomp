#include "symbols.h"

/* FUN_0012e8f0 0x12E8F0, 48 bytes */
int FUN_0012e8f0(short *p, char c)
{
    *(char *)(p + 6) = c;
    p[3] = 0;
    p[4] = 0;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    *((char *)p + 13) = 0;
    *((char *)p + 14) = 0;
    p[5] = 0;
    return 1;
}
