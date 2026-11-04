#include "symbols.h"

extern unsigned char g_1dfbf15, g_1dfbf16;

int FUN_003550b0(void) {
    unsigned char s = g_1dfbed2;
    switch (s) {
    case 0:
        g_1dfbf15 = 7;
        g_1dfbf16 = 4;
        g_1dfbed9 = 10;
        g_1dfbef4 = 0;
        g_1dfbed2 = s + 1;
        break;
    case 1: {
        unsigned f;
        g_sides[g_9e9720].i3c = 0xE0;
        g_sides[g_9e9720].i38 = 0x230;
        f = g_1dfbedc;
        if (f & 4) {
            g_1dfbedc = f & ~4;
            g_1dfbef4 = g_1dfbef4 + 1;
            if ((int)g_1dfbef4 >= 10) {
                return 1;
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 2;
        }
        break;
    }
    default:
        break;
    }
    return 0;
}
