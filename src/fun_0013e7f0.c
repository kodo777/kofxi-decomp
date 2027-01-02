#include "symbols.h"
extern unsigned char side_getGuardCancelShiftTarget(int a, int b);

extern unsigned char side_getShiftTarget(int a, int b);

/* fun_0013e7f0 0x13E7F0, 96 bytes */
/* desc: Returns whether either of two shift checks allows switching to the given partner slot. */
int com_canShiftToPartner(int a, int b)
{
    if (side_getShiftTarget(a, b) != 0xFF) {
        return 1;
    }
    if (side_getGuardCancelShiftTarget(a, b) == 0xFF) {
        return 0;
    }
    return 1;
}
