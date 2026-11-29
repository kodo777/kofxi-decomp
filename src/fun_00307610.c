#include "symbols.h"

/* gfx_resetStillPacket 0x307610, 32 bytes */
/* desc: Resets the still image packet write pointer to the scratchpad buffer and clears the tile buffer index. */
void gfx_resetStillPacket(void)
{
    g_1d11dc0 = g_700000d0;
    g_1d11db0 = 0;
}
