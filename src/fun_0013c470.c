#include "symbols.h"

extern int FUN_0018a010(int p);
extern int FUN_0013e200(int p);

/* fun_0013c470 0x13C470, 96 bytes */
/* desc: Probability roll (table entry 1) for whether to react when an opposing projectile first appears. */
int com_rollProjectileReaction(int *a)
{
    if (FUN_0018a010(a[55]) == 0) {
        return 0;
    }
    if (a[143] & 0x800) {
        return 0;
    }
    return FUN_0013e200(1) != 0;
}
