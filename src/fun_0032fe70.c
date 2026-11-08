#include "symbols.h"
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

/* FUN_0032fe70 0x32FE70, 256 bytes */
void FUN_0032fe70(void)
{
    if (g_1dde818 == 0) {
        FUN_00155ca0();
        return;
    }
    g_1dde7e8 += 2;
    if (g_1dde7e8 > 30) {
        g_1dde7e8 = 30;
        FUN_00155ca0();
        g_1dde810 |= 8;
    }
    FUN_00302ea0(0, -16, -1, 640, g_1dde7e8 * 8, 0, 0, 16, 16, 255, 0, 0);
    FUN_00302ea0(0, 464 - g_1dde7e8 * 8, -1, 640, g_1dde7e8 * 8, 0, 0, 16, 16, 255, 0, 0);
}
