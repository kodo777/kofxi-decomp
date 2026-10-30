#include "symbols.h"

extern int g_3dcb6c[];

/* FUN_0013d510 0x13D510, 48 bytes */
int FUN_0013d510(unsigned char a, int i)
{
    if (i > 0) {
        return a - (g_3dcb6c[i] + 1);
    }
    return a;
}
