#include "symbols.h"
#include "scene.h"

/* FUN_00357ae0 0x357AE0, 736 bytes */
int FUN_00357ae0(void)
{
    unsigned char t;
    unsigned char s = g_1dfbed2;

    switch (s) {
    case 0:
        g_1dfbef4 = 0;
        g_1dfbed2 = s + 1;
        break;
    case 1:
        g_sides[g_9e9720].i38 = 0x230;
        g_sides[g_9e9720].i3c = 0xe0;
        if (g_1dfbee0 & 0x10000000) {
            if (g_1dfbee0 & 0x20000000) {
                t = g_sides[g_9e9720].b07;
                if (t >= 2) {
                    g_1dfbef4 = t;
                    g_1dfbed2 = s + 1;
                }
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 2;
        if (g_sides[g_9e9720].h24 + g_sides[g_9e9720].h26 > 0) return 2;
        break;
    case 2:
        g_sides[g_9e9720].i38 = 0x230;
        g_sides[g_9e9720].i3c = 0xe0;
        t = g_sides[g_9e9720].b07;
        if ((int)g_1dfbef4 < (int)t) {
            g_1dfbed2 = s + 1;
            if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 1;
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 2;
        if (t == 0) g_1dfbed2 = 0;
        break;
    case 3:
        g_sides[g_9e9720].i38 = 0x230;
        g_sides[g_9e9720].i3c = 0xe0;
        if (g_sides[g_9e9720].b07 == 0) return 1;
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 1;
        break;
    }
    return 0;
}
