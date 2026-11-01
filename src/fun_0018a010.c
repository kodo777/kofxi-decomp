#include "symbols.h"

extern int *FUN_00189f60(void);

/* FUN_0018a010 0x18A010, 48 bytes */
int FUN_0018a010(void)
{
    int *p = FUN_00189f60();
    if (p == 0) {
        return 0;
    }
    return p[4];
}
