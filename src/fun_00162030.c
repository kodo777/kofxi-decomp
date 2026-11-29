#include "symbols.h"

extern unsigned char *aft_getWork();

/* FUN_00162030 0x162030, 64 bytes */
int FUN_00162030(void)
{
    unsigned char *p = aft_getWork();
    if (p != 0) {
        p[16] |= 1;
    }
    return 0;
}
