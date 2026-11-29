#include "symbols.h"

extern int *FUN_00189f60(void);

/* side_getPointActor 0x18A010, 48 bytes */
/* desc: Returns the actor work of the side's first current member, or 0. */
int side_getPointActor(void)
{
    int *p = FUN_00189f60();
    if (p == 0) {
        return 0;
    }
    return p[4];
}
