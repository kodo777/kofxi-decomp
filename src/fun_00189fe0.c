#include "symbols.h"

/* FUN_00189fe0 0x189FE0, 48 bytes */
int FUN_00189fe0(void)
{
    int *p = FUN_00189f20();
    if (p == 0) {
        return 0;
    }
    return p[4];
}
