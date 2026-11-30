#include "symbols.h"

/* pad_getHorizontalDirIndex 0x168D30, 48 bytes */
/* desc: Returns 1 for input bit 8, 2 for bit 4 and 0 for neither. */
int pad_getHorizontalDirIndex(unsigned short a)
{
    if (a & 8) {
        return 1;
    }
    if (a & 4) {
        return 2;
    }
    return 0;
}
