#include "symbols.h"

extern int actor_getOpponentSide(unsigned int a);

/* side_getOpponentPointTask 0x189F60, 80 bytes */
/* desc: Returns the point member's task of the side opposing the given actor. */
int side_getOpponentPointTask(unsigned int a)
{
    return g_sides[(unsigned char)actor_getOpponentSide(a)].w64[0];
}
