#include "symbols.h"

/* gfx_setBgColors 0x31E7F0, 48 bytes */
void gfx_setBgColors(int a, int b, int c)
{
    g_1da2a00 = a;
    g_1da2a04 = b;
    g_1da2a08 = c;
    g_1da2a0c = c;
}
