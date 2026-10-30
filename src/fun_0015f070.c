#include "symbols.h"

/* FUN_0015f070 0x15F070, 48 bytes */
int FUN_0015f070(unsigned short *p, int flag)
{
    if (flag) {
        p[7] = p[7] | 0x40;
    } else {
        p[7] = p[7] & 0x40;
    }
    return 0;
}
