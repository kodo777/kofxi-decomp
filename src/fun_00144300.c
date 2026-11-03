#include "symbols.h"

/* FUN_00144300 0x144300, 48 bytes */
int FUN_00144300(void *a, unsigned char *p)
{
    if (p[0x438] & 2) {
        p[0x438] |= 0x40;
    }
    return 0;
}
