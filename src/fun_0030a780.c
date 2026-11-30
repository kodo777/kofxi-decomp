#include "symbols.h"

extern int g_1d33dc0[];
extern int g_1d33ba8;

/* stage_clearOpaqueDrawTable 0x30A780, 96 bytes */
/* desc: Zeroes the 470-entry node draw table and resets its count. */
void stage_clearOpaqueDrawTable(void)
{
    int *p;
    int i;

    p = g_1d33dc0;

    for (i = 0; i < 470; i++) {
        *p++ = 0;
    }
    g_1d33ba8 = 0;
}
