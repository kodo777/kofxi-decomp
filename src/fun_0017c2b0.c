#include "symbols.h"

/* FUN_0017c2b0 0x17C2B0, 128 bytes */
void FUN_0017c2b0(void)
{
    int i;
    for (i = 0; i < g_9bdaa0; i = (i + 1) & 0xff) {
        if (g_9bda58[i & 0xff] & 3) {
            FUN_0017c4c0(i);
        }
    }
}
