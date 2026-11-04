#include "symbols.h"


/* FUN_0033ab40 0x33AB40, 208 bytes */
void FUN_0033ab40(void)
{
    if (g_gameMode == 8) {
        switch (g_practice.o4) {
        case 2:
            g_1dde8d8 = 60;
            break;
        case 3:
            if (g_practice.o0 == 0 && g_practice.o1 != 11) {
                signed char side = g_9e9748 ^ 1;
                g_sides[side].member[(signed char)g_sides[side].b03].s0e = -1;
            }
            break;
        }
    }
}
