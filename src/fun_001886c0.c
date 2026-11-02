#include "symbols.h"

/* FUN_001886c0 0x1886C0, 80 bytes */
int FUN_001886c0(char *p)
{
    if (!(*(int *)(p + 0x498) & 2)) {
        return 0;
    }
    FUN_00189dc0(p, 2, 2, 15, 5, 0);
    return 0;
}
