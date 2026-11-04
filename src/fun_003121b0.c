#include "symbols.h"

extern int FUN_00312100(int a, int b);

/* FUN_003121b0 0x3121B0, 160 bytes */
void FUN_003121b0(void)
{
    int n;

    if (g_1d4d938 != 0) {
        g_1d4d938 = g_1d4d938 - 1;
        return;
    }
    n = g_1d4d920 - 1;
    g_1d4d938 = n;
    n = !FUN_00312100(*(unsigned char *)&g_1d4d940, n & 0xff);
    if (n) {
        do {
            n = g_1d4d938 - 1;
            g_1d4d938 = n;
        } while (!FUN_00312100(*(unsigned char *)&g_1d4d940, n & 0xff));
    }
}
