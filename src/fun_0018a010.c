#include "symbols.h"

extern int *side_getOpponentPointTask(void);

/* side_getPointActor 0x18A010, 48 bytes */
/* desc: Returns the actor work of the side's first current member, or 0. */
int side_getPointActor(void)
{
    int *p = side_getOpponentPointTask();
    if (p == 0) {
        return 0;
    }
    return p[4];
}
