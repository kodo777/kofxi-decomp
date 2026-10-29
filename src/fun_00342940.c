#include "symbols.h"

/* FUN_00342940 0x342940, 112 bytes */
int FUN_00342940(void)
{
    int i;
    for (i = 0; i < 40; i++) {
        if (g_9bec90[i] != 0xFF) return 0;
    }
    for (i = 0; i < 34; i++) {
        if (g_9bec90[40 + i] != 0xFF) return 0;
    }
    return 1;
}
