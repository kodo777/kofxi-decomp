#include "symbols.h"

/* FUN_0018bc20 0x18BC20, 96 bytes */
int FUN_0018bc20(short *p)
{
    short v = *p;
    short hi = g_9bdb30 + 32;
    short lo = g_9bdb32 - 32;
    if (v <= hi)
        return -1;
    if (v >= lo)
        return -2;
    return 0;
}
