#include "symbols.h"

extern int versus_clampedDiff(int side);

/* versus_getHandicapDamageLevel 0x342F70, 144 bytes */
/* desc: Returns the damage scale level for a side from the rating difference, or the neutral level outside lobby type 4. */
int versus_getHandicapDamageLevel(int side)
{
    int d;
    if (g_1dedd90 != 4) {
        return 3;
    }
    d = versus_clampedDiff(side);
    switch (d) {
    case 7:
    case 8:
        return 2;
    case 9:
        return 1;
    case -8:
    case -9:
        return 4;
    default:
        return 3;
    }
}
