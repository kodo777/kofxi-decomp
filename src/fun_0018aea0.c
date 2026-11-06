#include "symbols.h"

extern unsigned char actor_getSide(void);

/* FUN_0018aea0 0x18AEA0, 80 bytes */
int FUN_0018aea0(int unused, unsigned short arg)
{
    g_sides[actor_getSide()].h12 = arg;
    return 0;
}
