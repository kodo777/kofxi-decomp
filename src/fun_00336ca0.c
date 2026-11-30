#include "symbols.h"

/* fun_00336ca0 0x336CA0, 96 bytes */
/* desc: Zeroes the display-settings option bytes g_9cb280..g_9cb286. */
void opts_resetDisplay(void)
{
    FUN_001272d8((void *)&g_9cb280, 0, 7);
    g_9cb280 = 0;
    g_9cb281 = 0;
    g_9cb282 = 0;
    g_9cb283 = 0;
    g_9cb284 = 0;
    g_9cb285 = 0;
    g_9cb286 = 0;
}
