#include "symbols.h"

extern int *FUN_00189e90(int i);

/* FUN_00189ef0 0x189EF0, 48 bytes */
int FUN_00189ef0(int i)
{
    int *p = FUN_00189e90(i);
    if (p == 0) {
        return 0;
    }
    return p[4];
}
