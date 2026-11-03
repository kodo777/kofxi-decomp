#include "symbols.h"

/* FUN_00156d20 0x156D20, 48 bytes */
int FUN_00156d20(int a0, char *a1)
{
    int v = *(unsigned short *)(a1 + 0x266) - 1;
    *(short *)(a1 + 0x266) = v;
    if ((short)v < 0) {
        return 1;
    }
    return 0x80;
}
