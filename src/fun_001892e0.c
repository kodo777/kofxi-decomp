#include "symbols.h"

/* actor_isDirectionMoveBlocked 0x1892E0, 64 bytes */
/* desc: Returns -1 when the actor's flags forbid a pad direction move. */
int actor_isDirectionMoveBlocked(int *p)
{
    if (!(p[0x490 / 4] & 3)) {
        return -((p[0x494 / 4] & 0x08000400) != 0);
    }
    return -1;
}
