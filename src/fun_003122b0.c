#include "symbols.h"

extern void FUN_00311f50(int a, int b);

/* FUN_003122b0 0x3122B0, 64 bytes */
void FUN_003122b0(void)
{
    if (g_1d4d930 != 0) {
        FUN_00311f50(*(unsigned char *)&g_1d4d940, *(unsigned char *)&g_1d4d938);
        g_1d4d930 = 0;
    }
}
