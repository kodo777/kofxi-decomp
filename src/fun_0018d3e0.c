#include "symbols.h"

extern unsigned char g_9bdb10;

void side_addI44(int side, int n)
{
    if ((g_9bdb10 & 3) != 3) {
        g_sides[side].i44 += n;
    }
}
