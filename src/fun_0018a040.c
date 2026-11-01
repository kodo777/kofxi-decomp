#include "symbols.h"

extern int *FUN_00189fb0(void);

/* FUN_0018a040 0x18A040, 48 bytes */
int FUN_0018a040(void)
{
    int *p = FUN_00189fb0();
    return p ? p[4] : 0;
}
