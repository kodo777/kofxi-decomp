#include "symbols.h"

/* FUN_00168d30 0x168D30, 48 bytes */
int FUN_00168d30(unsigned short a)
{
    if (a & 8) {
        return 1;
    }
    if (a & 4) {
        return 2;
    }
    return 0;
}
