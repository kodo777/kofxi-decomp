#include "symbols.h"

/* FUN_00156690 0x156690, 48 bytes */
int FUN_00156690(int a0, char *a1)
{
    if (!(*(int *)(*(int *)(*(int *)(*(int *)(a1 + 0x5dc) + 0x1c) + 0x10) + 0x498) & 0x20)) {
        return 0x80;
    }
    return 1;
}
