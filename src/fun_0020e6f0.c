#include "symbols.h"

/* FUN_0020e6f0 0x20E6F0, 160 bytes */
void FUN_0020e6f0(int a, unsigned short *b, int c)
{
    int n, x, y;

    FUN_0020a510(b[5], b[6], b[7], &x, &y, &n);
    if (n != 0) {
        FUN_0020bb80(b[1] + x, b[2] + y, c, n, b[4], (unsigned short *)((char *)a + b[0] * 12));
    }
}
