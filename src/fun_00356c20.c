#include "symbols.h"


/* FUN_00356c20 0x356C20, 496 bytes */
int FUN_00356c20(void)
{
    unsigned char s = g_1dfbed2;
    switch (s) {
    case 0:
        g_1dfbed2 = s + 1;
        break;
    case 1: {
        unsigned a;
        g_sides[g_9e9720].i38 = 0x230;
        g_sides[g_9e9720].i3c = 0xE0;
        a = g_sides[g_9e9720].flags0c;
        if ((a & 8) && !(g_1dfbee0 & 0x4000)) {
            g_1dfbee0 |= 0x2000;
        }
        if ((a & 0x10) && (g_1dfbee0 & 0x2000)) {
            g_1dfbedc |= 0x4000;
            g_1dfbed2 = g_1dfbed2 + 1;
            if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
                return 1;
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 2;
        }
        break;
    }
    case 2: {
        g_sides[g_9e9720].i38 = 0x230;
        g_sides[g_9e9720].i3c = 0xE0;
        if (g_1dfbee0 == 0) {
            return 1;
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 1;
        }
        break;
    }
    }
    return 0;
}
