#include "symbols.h"

/* FUN_00171ab0 0x171AB0, 32 bytes */
int FUN_00171ab0(int a)
{
    int r = a & 3;
    if (a & 0x200) {
        r += 4;
    }
    return r;
}
