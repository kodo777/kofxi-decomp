#include "symbols.h"

/* FUN_001a0c00 0x1A0C00, 112 bytes */
void FUN_001a0c00(void)
{
    g_9bdae0 &= 0xFC;
    g_9bdad8 &= 0xFC;
    switch (g_9e9780) {
    case 6:
    case 7:
        g_9bdad8 = 1 << (g_9e9720 ^ 1);
        break;
    default:
        break;
    }
}
