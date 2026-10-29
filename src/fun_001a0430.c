#include "symbols.h"

/* FUN_001a0430 0x1A0430, 128 bytes */
void FUN_001a0430(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        g_9bdac0[i] = 0;
        g_9bdab8[i] = 0;
        g_9bda90[i] = 0;
        FUN_001a0400(i);
    }
}
