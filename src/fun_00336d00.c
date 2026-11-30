#include "symbols.h"

/* fun_00336d00 0x336D00, 80 bytes */
/* desc: Resets the sound-settings option bytes g_9cb268..g_9cb26b to defaults. */
void opts_resetSound(void)
{
    FUN_001272d8(&g_9cb268, 0, 4);
    g_9cb268 = 0;
    g_9cb269 = 1;
    g_9cb26a = 3;
    g_9cb26b = 3;
}
