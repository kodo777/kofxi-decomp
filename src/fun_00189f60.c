#include "symbols.h"

extern unsigned char actor_getOpponentSide(void);

/* side_getOpponentPointTask 0x189F60, 80 bytes */
/* desc: Returns the point member's task of the side opposing the given actor. */
int side_getOpponentPointTask(void)
{
    return g_sides[actor_getOpponentSide()].w64[0];
}
