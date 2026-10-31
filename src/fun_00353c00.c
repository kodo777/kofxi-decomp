#include "symbols.h"

/* FUN_00353c00 0x353C00, 64 bytes */
int FUN_00353c00(void)
{
    int i;
    for (i = 0; i < 40; i++) {
        if (g_9bec50[i] == 0)
            return 0;
    }
    return 1;
}
