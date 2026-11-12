#include "symbols.h"
#include "scene.h"

extern unsigned char g_1dfbed2;
extern unsigned char g_1dfbed9;
extern int g_1dfbef4;
extern int FUN_0018a040(int);

/* FUN_003553f0 0x3553F0, 464 bytes */
int FUN_003553f0(void)
{
    switch (g_1dfbed2) {
    case 0:
        g_1dfbed9 = 5;
        g_1dfbef4 = 0;
        g_1dfbed2 += 1;
        break;
    case 1:
        g_sides[g_9e9720].i3c = 224;
        g_sides[g_9e9720].i38 = 560;
        if (!FUN_0018a040(g_9e9720)) {
            return 0;
        }
        if (g_sides[g_9e9720].flags0c & 0x80) {
            g_1dfbedc |= 0x10;
            if (++g_1dfbef4 >= 5) {
                g_1dfbed2 += 1;
                return 1;
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            g_1dfbed2 += 1;
            return 2;
        }
        if (g_sides[g_9e9720].h24 + g_sides[g_9e9720].h26 >= 2) {
            g_1dfbed2 += 1;
            return 2;
        }
        break;
    }
    return 0;
}
