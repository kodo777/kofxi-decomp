#include "symbols.h"

/* FUN_00307800 0x307800, 112 bytes */
void FUN_00307800(int a)
{
    g_1d11d48 = 0x80;
    if (a < 0x20) {
        g_1d11d48 = (a & 0xFF) << 2;
    } else if (a >= 0xC0) {
        g_1d11d48 = 0;
    } else if (a >= 0xA0) {
        g_1d11d48 = ((0xC0 - a) & 0xFF) << 2;
    }
}
