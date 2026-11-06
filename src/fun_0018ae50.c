#include "symbols.h"

extern unsigned char actor_getSide(void);

/* FUN_0018ae50 0x18AE50, 80 bytes */
unsigned short FUN_0018ae50(void)
{
    return g_sides[actor_getSide()].h12;
}
