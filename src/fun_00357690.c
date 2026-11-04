#include "symbols.h"
int FUN_00357690(void) {
    int i;
    switch (g_1dfbed2) {
    case 0:
        g_1dfbee4 |= 0x100000;
        g_1dfbee8 = 9;
        g_1dfbf0a = 2;
        g_1dfbf14 = 0xF;
        ((unsigned short *)((char *)&g_1dfbed2 + 0x3a))[g_9e9720] = 0;
        g_1dfbed2++;
        break;
    case 1:
        i = g_9e9720 ^ 1;
        g_sides[i].i38 = 0x230;
        g_sides[i].i3c = 0xE0;
        if (g_1d4d918 & 0x40000) return 1;
        if (g_1d4d918 & 0x80) return 2;
        break;
    }
    return 0;
}
