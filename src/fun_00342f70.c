#include "symbols.h"

extern int versus_clampedDiff();

/* FUN_00342f70 0x342F70, 144 bytes */
int FUN_00342f70(void)
{
    int d;
    if (g_1dedd90 != 4) {
        return 3;
    }
    d = versus_clampedDiff();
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
