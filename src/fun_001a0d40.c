#include "symbols.h"

/* FUN_001a0d40 0x1A0D40, 128 bytes */
void FUN_001a0d40(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        int bit = 1 << i;
        if (g_9bdb08 & bit) {
            FUN_0019ffc0(i);
            g_9bdb08 &= ~bit;
        }
    }
}
