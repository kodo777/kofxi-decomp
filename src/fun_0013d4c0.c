#include "symbols.h"

/* FUN_0013d4c0 0x13D4C0, 80 bytes */
int FUN_0013d4c0(int a)
{
    int i;
    int v = a & 0xff;

    for (i = 0; i < 20; i++) {
        if (v > g_3dcb70[i] || v < 0) continue;
        break;
    }
    if (i == 20) i = 19;
    return i;
}
