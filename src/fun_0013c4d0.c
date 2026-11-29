#include "symbols.h"

extern int side_getPointActor(int p);
extern int com_rollDecision(int p);

/* fun_0013c4d0 0x13C4D0, 96 bytes */
/* desc: Probability roll (table entry 2) for reacting again while an opposing projectile is still present. */
int com_rollProjectileRetry(int *a)
{
    if (side_getPointActor(a[55]) == 0) {
        return 0;
    }
    if (a[143] & 0x800) {
        return 0;
    }
    return com_rollDecision(2) != 0;
}
