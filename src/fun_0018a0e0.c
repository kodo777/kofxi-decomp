#include "symbols.h"

extern unsigned char actor_getSide(void);

/* FUN_0018a0e0 0x18A0E0, 80 bytes */
unsigned char FUN_0018a0e0(void)
{
    return g_sides[actor_getSide()].b04;
}
