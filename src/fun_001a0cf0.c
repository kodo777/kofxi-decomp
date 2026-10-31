#include "symbols.h"

/* FUN_001a0cf0 0x1A0CF0, 80 bytes */
void FUN_001a0cf0(void)
{
    g_9bdae0 |= 2;
    g_9bdae0 &= 0xFE;
    if ((g_sceneId & 0xFF00) == 0x300) {
        g_9bdad8 |= 3;
    }
}
