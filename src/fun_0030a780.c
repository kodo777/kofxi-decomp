#include "symbols.h"

extern int g_1d33dc0[];
extern int g_1d33ba8;

/* FUN_0030a780 0x30A780, 96 bytes */
void FUN_0030a780(void)
{
    int *p;
    int i;

    p = g_1d33dc0;

    for (i = 0; i < 470; i++) {
        *p++ = 0;
    }
    g_1d33ba8 = 0;
}
