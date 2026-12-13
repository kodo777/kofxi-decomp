#include "symbols.h"

extern int *side_getOpponentPointTask(unsigned int a);

/* side_getPointActor 0x18A010, 48 bytes */
/* desc: Returns the actor work of the side's first current member, or 0. */
int side_getPointActor(unsigned int a)
{
    int *p = side_getOpponentPointTask(a);
    if (p == 0) {
        return 0;
    }
    return p[4];
}
