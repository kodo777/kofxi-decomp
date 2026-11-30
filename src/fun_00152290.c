#include "symbols.h"

/* gfx_clearSpriteGroupQueue 0x152290, 80 bytes */
/* desc: Empties the 64-entry queue of multi-part sprite objects waiting to be drawn. */
void gfx_clearSpriteGroupQueue(void)
{
    unsigned int i;

    g_92f0f8 = 0;
    for (i = 0; i < 64; i++) {
        g_92eff0[i] = 0;
    }
}
