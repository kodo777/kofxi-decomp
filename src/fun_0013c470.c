#include "symbols.h"

extern int side_getPointActor(int p);
extern int com_rollDecision(int p);

/* fun_0013c470 0x13C470, 96 bytes */
/* desc: Probability roll (table entry 1) for whether to react when an opposing projectile first appears. */
int com_rollProjectileReaction(int *a)
{
    if (side_getPointActor(a[55]) == 0) {
        return 0;
    }
    if (a[143] & 0x800) {
        return 0;
    }
    return com_rollDecision(1) != 0;
}
