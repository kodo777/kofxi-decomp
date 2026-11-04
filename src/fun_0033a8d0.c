#include "symbols.h"


/* practice_applyGaugeMode 0x33A8D0, 128 bytes */
void practice_applyGaugeMode(void)
{
    switch (g_practice.o6) {
    case 1:
        g_sides[0].i3c = 224;
        g_sides[1].i3c = 224;
        break;
    case 2:
    case 3:
        g_sides[0].i38 = 560;
        g_sides[1].i38 = 560;
        g_sides[0].i3c = 224;
        g_sides[1].i3c = 224;
        break;
    }
}
