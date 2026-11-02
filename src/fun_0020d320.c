#include "symbols.h"

/* FUN_0020d320 0x20D320, 96 bytes */
void FUN_0020d320(int x, int y, int idx)
{
    unsigned short *p = g_39a880[idx];
    FUN_0020d130(x, y, p[0], p[1], p[2], p[3], p[4]);
    g_1c0a080 += 1;
}
