#include "symbols.h"

/* clearTable_1d34520 0x30A730, 80 bytes */
void clearTable_1d34520(void)
{
    int *p;
    int i;
    p = g_1d34520;
    for (i = 0; i < 128; i++) {
        *p++ = 0;
    }
    g_1d33bb0 = 0;
}
