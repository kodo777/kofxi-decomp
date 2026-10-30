#include "symbols.h"

/* FUN_00187000 0x187000, 48 bytes */
void FUN_00187000(char *p)
{
    if (*(short *)(p + 0x4FE) > 0) {
        *(short *)(p + 0x4FE) = *(short *)(p + 0x4FE) - 1;
    }
    if (*(short *)(p + 0x4FE) <= 0) {
        *(short *)(p + 0x4FE) = 0;
    }
}
