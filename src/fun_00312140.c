#include "symbols.h"

extern int FUN_00312100(int a, int b);

/* fun_00312140 0x312140, 112 bytes */
void FUN_00312140(void)
{
    int n;

    if (g_1d4d938 == g_1d4d920 - 1) {
        g_1d4d938 = 0;
    } else {
        n = g_1d4d938 + 1;
        g_1d4d938 = n;
        if (FUN_00312100(*(unsigned char *)&g_1d4d940, n & 0xff) == 0) {
            g_1d4d938 = 0;
        }
    }
}
