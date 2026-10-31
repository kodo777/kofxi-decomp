#include "symbols.h"

/* FUN_001a0e00 0x1A0E00, 80 bytes */
void FUN_001a0e00(int side, int v)
{
    Side *s = &g_sides[side];

    if (s->b01 == v) {
        s->h24++;
    } else {
        s->h26++;
    }
}
