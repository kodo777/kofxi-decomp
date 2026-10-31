#include "symbols.h"

/* FUN_00205c30 0x205C30, 80 bytes */
void FUN_00205c30(int a, int *b, int *c)
{
    int t = a + 32;
    *c = t;
    if (a == 127) {
        *b = 255;
        *c = 255;
    } else if (a > 0) {
        *b = g_3998d0[a];
    } else {
        *b = t;
    }
}
