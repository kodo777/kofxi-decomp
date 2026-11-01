#include "symbols.h"

extern int *FUN_00162f60();

/* FUN_00162fc0 0x162FC0, 48 bytes */
int FUN_00162fc0(void)
{
    int *p = FUN_00162f60();
    return p ? p[4] : 0;
}
