#include "symbols.h"

/* net_selectStage 0x350D10, 112 bytes */
/* desc: picks the net battle stage (game mode 13) from the value at g_1dfbec0 that is also used as the random seed */
void net_selectStage(void)
{
    g_9bd9b0 = 1;
    if (g_settings.arcadeMode == 1) {
        g_stageId = g_1dfbec0 % 7;
    } else {
        g_stageId = g_1dfbec0 % 17;
    }
}
