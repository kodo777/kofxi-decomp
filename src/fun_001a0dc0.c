#include "symbols.h"

/* FUN_001a0dc0 0x1A0DC0, 64 bytes */
void FUN_001a0dc0(int side)
{
    Side *s = &g_sides[side];
    unsigned short *p = (unsigned short *)s;
    p[s->b2b + 0xe]++;
}
