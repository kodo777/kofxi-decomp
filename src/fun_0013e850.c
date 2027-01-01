#include "symbols.h"
extern int side_getCancelShiftTarget(int a, int b);

/* fun_0013e850 0x13E850, 96 bytes */
/* desc: Returns nonzero if side_getCancelShiftTarget gives an available (not 0xFF) shift member for either choice 0 or 1. */
int com_hasShiftPartner(int arg0)
{
    int r;
    if ((side_getCancelShiftTarget(arg0, 0) & 0xFF) != 0xFF) {
        r = 1;
    } else {
        r = (side_getCancelShiftTarget(arg0, 1) & 0xFF) != 0xFF;
    }
    return r;
}
