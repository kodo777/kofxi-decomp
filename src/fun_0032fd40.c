#include "symbols.h"

extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

/* FUN_0032fd40 0x32FD40, 128 bytes */
int FUN_0032fd40(void)
{
    g_1dde7e8 -= 8;
    if (g_1dde7e8 <= 0) {
        g_1dde7e8 = 0;
        return 1;
    }
    FUN_00302ea0(0, -16, -1, 640, 480, 0, 0, 16, 16, g_1dde7e8 & 0xff, 0, 0);
    return 0;
}
