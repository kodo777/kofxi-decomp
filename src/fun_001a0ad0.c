#include "symbols.h"

extern void FUN_001a0be0(int slot);

/* FUN_001a0ad0 0x1A0AD0, 176 bytes */
void FUN_001a0ad0(void)
{
    int i;

    for (i = 0; i < g_9bdaa0; i = (i + 1) & 0xff) {
        int m = 1 << (i & 0xff);
        if (g_9bdb00 & m) {
            g_9bdaf0 &= ~m;
            g_9bdaf0 &= ~(m * 4);
            FUN_001a0be0(i);
        }
    }
}
