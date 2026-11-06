#include "symbols.h"

extern unsigned char actor_getSide(void);

/* FUN_00189f60 0x189F60, 80 bytes */
int FUN_00189f60(void)
{
    return g_sides[actor_getSide()].w64[0];
}
