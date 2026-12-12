#include "symbols.h"


/* practice_applyGuardOption 0x33AB40, 208 bytes */
/* desc: On each contact in practice mode, applies the dummy's GUARD option (g_practice.o4, labels g_3d2ab0): 1HIT-GUARD arms the 60-frame guard timer, CRASH empties the dummy's guard gauge. */
void practice_applyGuardOption(void)
{
    if (g_gameMode == 8) {
        switch (g_practice.o4) {
        case 2:
            g_1dde8d8 = 60;
            break;
        case 3:
            if (g_practice.o0 == 0 && g_practice.o1 != 11) {
                signed char side = g_9e9748 ^ 1;
                g_sides[side].member[(signed char)g_sides[side].b03].guardGauge = -1;
            }
            break;
        }
    }
}
