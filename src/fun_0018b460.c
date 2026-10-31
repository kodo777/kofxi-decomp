#include "symbols.h"

/* side_incCounter 0x18B460, 80 bytes */
void side_incCounter(unsigned char side)
{
    g_sides[side].h14++;
    if (g_sides[side].h14 >= 99) {
        g_sides[side].h14 = 99;
    }
}
