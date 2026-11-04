#include "symbols.h"

extern void FUN_0020a510(unsigned int mode, int a1, int a2, int *o1, int *o2, int *o3);
extern void FUN_0020bb80(int a0, int a1, int a2, int a3, int a4, unsigned short *p);

/* FUN_0020e6f0 0x20E6F0, 160 bytes */
void FUN_0020e6f0(int a, unsigned short *b, int c)
{
    int n, x, y;

    FUN_0020a510(b[5], b[6], b[7], &x, &y, &n);
    if (n != 0) {
        FUN_0020bb80(b[1] + x, b[2] + y, c, n, b[4], (unsigned short *)((char *)a + b[0] * 12));
    }
}
