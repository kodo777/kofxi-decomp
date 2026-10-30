#include "symbols.h"

/* FUN_001892e0 0x1892E0, 64 bytes */
int FUN_001892e0(int *p)
{
    if (!(p[0x490 / 4] & 3)) {
        return -((p[0x494 / 4] & 0x08000400) != 0);
    }
    return -1;
}
