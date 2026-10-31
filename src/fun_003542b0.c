#include "symbols.h"

/* FUN_003542b0 0x3542B0, 64 bytes */
int FUN_003542b0(void)
{
    if (g_gameMode == 7 && (g_1dfbee4 & 0x8000)) {
        return 1;
    }
    return 0;
}
