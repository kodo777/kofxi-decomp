#include "symbols.h"

extern void FUN_0020e050(int a, unsigned short *b, int c, int d);

/* FUN_0020e440 0x20E440, 128 bytes */
void FUN_0020e440(int a, int b, int c, unsigned short *p)
{
    while (*p != 0xffff) {
        FUN_0020e050(c, p, a, b);
        p += 8;
    }
}
