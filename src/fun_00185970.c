#include "symbols.h"

/* FUN_00185970 0x185970, 80 bytes */
int FUN_00185970(char *p)
{
    unsigned int f = *(unsigned int *)(p + 0x498);
    if (f & 0x18000) {
        return 0;
    }
    if (f & 0x60000) {
        return 0x10;
    }
    if (f & 0x180000) {
        return 0x20;
    }
    return 0x30;
}
