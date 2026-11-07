#include "symbols.h"

extern int FUN_0020a360(unsigned short *p);

/* FUN_0020de20 0x20DE20, 192 bytes */
void FUN_0020de20(int a0, int a1, int a2, unsigned short *a3)
{
    unsigned short c;
    a0 -= FUN_0020a360(a3);
    if (a0 < 0) {
        a0 = 0;
    }
    a1 += a0 * 16;
    c = *a3;
    while (c != 0xffff) {
        if (c != 0xfffe) {
            FUN_0020dcf0(a1, a2, 128, 128, 128, c);
        }
        a3++;
        c = *a3;
        a1 += 16;
    }
}
