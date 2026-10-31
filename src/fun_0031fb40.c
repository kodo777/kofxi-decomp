#include "symbols.h"

/* FUN_0031fb40 0x31FB40, 64 bytes */
int FUN_0031fb40(int a)
{
    int d = a - (short)g_9bdb22;
    if (d > 16) {
        d = 16;
    } else if (d < -16) {
        d = -16;
    }
    return d;
}
