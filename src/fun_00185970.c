#include "symbols.h"

/* side_getShiftRequestType 0x185970, 80 bytes */
/* desc: Maps the shift request bits to a type nibble. */
int side_getShiftRequestType(char *p)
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
