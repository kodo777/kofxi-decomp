#include "symbols.h"

/* FUN_001a2ca0 0x1A2CA0, 96 bytes */
int FUN_001a2ca0(void)
{
    if (((short)(g_9bea20 & 0xf09) ^ 0xf09) == 0) {
        return 1;
    }
    if (((short)(g_9bea2c & 0xf09) ^ 0xf09) != 0) {
        return 0;
    }
    return 2;
}
