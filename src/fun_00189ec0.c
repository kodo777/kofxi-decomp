#include "symbols.h"

extern int *FUN_00189e60(void);

/* FUN_00189ec0 0x189EC0, 48 bytes */
int FUN_00189ec0(void)
{
    int *p = FUN_00189e60();
    if (p == 0) {
        return 0;
    }
    return p[4];
}
