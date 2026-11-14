#include "symbols.h"

/* FUN_00350d10 0x350D10, 112 bytes */
void FUN_00350d10(void)
{
    g_9bd9b0 = 1;
    if (g_settings.opt0 == 1) {
        g_stageId = g_1dfbec0 % 7;
    } else {
        g_stageId = g_1dfbec0 % 17;
    }
}
