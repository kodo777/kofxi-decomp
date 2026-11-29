#include "symbols.h"

/* bullet_cmdClearRangeValues 0x147580, 32 bytes */
/* desc: Script command that zeroes the four halfwords at +0x430 to +0x436. */
int bullet_cmdClearRangeValues(void *a, char *b)
{
    *(short *)(b + 0x430) = 0;
    *(short *)(b + 0x432) = 0;
    *(short *)(b + 0x434) = 0;
    *(short *)(b + 0x436) = 0;
    return 0;
}
