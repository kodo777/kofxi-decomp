#include "symbols.h"

/* actor_startJumpAfterimage 0x1886C0, 80 bytes */
/* desc: Starts the afterimage effect for a jump when flag 2 of 0x498 is set. */
int actor_startJumpAfterimage(char *p)
{
    if (!(*(int *)(p + 0x498) & 2)) {
        return 0;
    }
    actor_startAfterimage(p, 2, 2, 15, 5, 0);
    return 0;
}
