#include "symbols.h"

extern short g_9bdb2c, g_9bdb2e;

/* FUN_001421f0 0x1421f0, 128 bytes */
unsigned short FUN_001421f0(short *p)
{
    unsigned short r = 0;
    short y = p[1];
    short x;
    if (y < g_9bdb2c) r |= 1;
    if (g_9bdb2e < y) r |= 2;
    x = p[0];
    if (x < g_9bdb30) r |= 4;
    if (g_9bdb32 < x) r |= 8;
    return r;
}
