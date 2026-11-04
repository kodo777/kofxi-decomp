#include "symbols.h"


/* stage_outcode 0x142170, 128 bytes */
unsigned short stage_outcode(short *p)
{
    unsigned short r = 0;
    short y = p[1];
    short x;
    if (y < g_stage.outTop) r |= 0x10;
    if (g_stage.outBottom < y) r |= 0x20;
    x = p[0];
    if (x < g_stage.outLeft) r |= 0x40;
    if (g_stage.outRight < x) r |= 0x80;
    return r;
}
