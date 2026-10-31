#include "symbols.h"

/* FUN_00188930 0x188930, 208 bytes */
int FUN_00188930(char *p)
{
    unsigned int f;
    if (*(unsigned int *)(p + 0x490) & 3) return -1;
    if (*(unsigned int *)(p + 0x494) & 0x08000400) return -1;
    f = *(unsigned int *)(p + 0x48C);
    if (f & 0x840) return -1;
    if (g_gameMode == 7) {
        if (g_1dfbedb) return -1;
        if ((((*(unsigned int *)(p + 0xDC)) & 0xC) >> 2) == g_9e9720 && (g_1dfbee4 & 0x40000000)) return -1;
    }
    return -(char)(((f & 0x20) != 0) ^ 1);
}
