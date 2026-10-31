#include "symbols.h"

/* FUN_0020a360 0x20A360, 64 bytes */
int FUN_0020a360(unsigned short *s)
{
    int n = 0;
    while (*s != 0xffff) {
        s++;
        n++;
    }
    return n;
}
