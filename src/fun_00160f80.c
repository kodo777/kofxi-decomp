#include "symbols.h"

/* FUN_00160f80 0x160F80, 80 bytes */
int FUN_00160f80(int a, unsigned short idx, short x, short y, int e)
{
    short buf[2];
    buf[0] = x;
    buf[1] = y;
    g_361da0[idx & 0xf](buf, e, a);
    return -1;
}
