#include "symbols.h"

extern int FUN_001601b0(void *p);

/* fx_opWaitOwnerAnimFlag 0x1566C0, 64 bytes */
int fx_opWaitOwnerAnimFlag(int a0, int *a1)
{
    if (FUN_001601b0((char *)*(int *)(*(int *)(a1[0x5dc / 4] + 0x1c) + 0x10) + 0x268) != 0) {
        return 1;
    }
    return 0x80;
}
