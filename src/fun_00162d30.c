#include "symbols.h"

/* gfx_alphaByStageX 0x162D30, 176 bytes */
/* desc: base value minus 0.3 times the distance from x 672, clamped to 0..255 */
unsigned char gfx_alphaByStageX(short a)
{
    short v = (short)(int)((float)g_9b4538 - 0.3f * (float)(672 - a));
    short r;
    if (v < 0) v = 0;
    if (v > 255) v = 255;
    r = v;
    return r & 0xff;
}
