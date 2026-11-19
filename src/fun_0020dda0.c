#include "symbols.h"

/* FUN_0020dda0 0x20DDA0, 128 bytes */
void FUN_0020dda0(int a, int b, unsigned short *p)
{
    unsigned short c = *p;

    while (c != 0xffff) {
        if (c != 0xfffe) {
            FUN_0020dcf0(a, b, 128, 128, 128, c);
        }
        p++;
        c = *p;
        a += 16;
    }
}
