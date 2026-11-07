#include "symbols.h"

extern int g_1dfbe88;
extern unsigned short g_1dfbe96;

/* FUN_0034a0b0 0x34A0B0, 176 bytes */
void FUN_0034a0b0(void)
{
    int i = g_1dfbe96 % 20;
    switch (g_1dfbe88) {
    case 1:
        FUN_001272d8(&g_9bef90[i], 0xFF, 32);
        break;
    case 2:
        FUN_001272d8(&g_9bece0[i], 0xFF, 32);
        break;
    default:
        g_1dfbe88 = 0;
        break;
    }
}
