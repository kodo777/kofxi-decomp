#include "symbols.h"

extern short g_92f10c, g_92f10e, g_92f110, g_92f112;

/* FUN_00142170 0x142170, 128 bytes */
unsigned short FUN_00142170(short *p)
{
    unsigned short r = 0;
    short y = p[1];
    short x;
    if (y < g_92f10c) r |= 0x10;
    if (g_92f10e < y) r |= 0x20;
    x = p[0];
    if (x < g_92f110) r |= 0x40;
    if (g_92f112 < x) r |= 0x80;
    return r;
}
