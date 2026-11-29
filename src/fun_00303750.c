#include "symbols.h"

/* gfx_clearPrimQueue 0x303750, 112 bytes */
/* desc: Zeroes the 256-entry primitive draw queue and its count. */
void gfx_clearPrimQueue(void)
{
    int i;
    for (i = 0; i < 256; i++) {
        g_1d11540[i].a = 0;
        g_1d11540[i].b = 0;
    }
    g_1d11530 = 0;
}
