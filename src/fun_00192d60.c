#include "symbols.h"

/* FUN_00192d60 0x192D60, 64 bytes */
int FUN_00192d60(void)
{
    if (g_gameMode != 5 && g_gameMode != 3 && g_gameMode != 1) {
        return 0;
    }
    return 1;
}
