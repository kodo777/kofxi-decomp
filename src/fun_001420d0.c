#include "symbols.h"

/* stage_outcodeFar 0x1420D0, 160 bytes */
unsigned short stage_outcodeFar(short *p)
{
    unsigned short r = 0;
    if (p[1] < g_stage.outTop - g_stage.h) r |= 0x1000;
    if (g_stage.outBottom + g_stage.h < p[1]) r |= 0x2000;
    if (p[0] < g_stage.outLeft - g_stage.w) r |= 0x4000;
    if (g_stage.outRight + g_stage.w < p[0]) r |= 0x8000;
    return r;
}
