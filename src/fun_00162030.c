#include "symbols.h"

extern unsigned char *FUN_00161e80();

/* FUN_00162030 0x162030, 64 bytes */
int FUN_00162030(void)
{
    unsigned char *p = FUN_00161e80();
    if (p != 0) {
        p[16] |= 1;
    }
    return 0;
}
