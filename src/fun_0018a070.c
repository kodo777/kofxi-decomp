#include "symbols.h"

extern int FUN_00189e10(void);
extern int *FUN_00189fb0(int);

/* FUN_0018a070 0x18A070, 48 bytes */
int FUN_0018a070(void)
{
    int *p = FUN_00189fb0(FUN_00189e10() & 0xFF);
    if (p == 0) {
        return 0;
    }
    return p[4];
}
