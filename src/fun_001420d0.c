#include "symbols.h"

/* FUN_001420d0 0x1420D0, 160 bytes */
unsigned short FUN_001420d0(short *p)
{
    unsigned short r = 0;
    if (p[1] < g_92f10c - g_stageH) r |= 0x1000;
    if (g_92f10e + g_stageH < p[1]) r |= 0x2000;
    if (p[0] < g_92f110 - g_stageW) r |= 0x4000;
    if (g_92f112 + g_stageW < p[0]) r |= 0x8000;
    return r;
}
