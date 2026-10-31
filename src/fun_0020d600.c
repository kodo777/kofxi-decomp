#include "symbols.h"

/* FUN_0020d600 0x20D600, 80 bytes */
int FUN_0020d600(int c)
{
    unsigned char *p;
    int i;

    c &= 0xff;
    p = g_39a5d0;
    if (c == 0x20) {
        return 0xfffe;
    }
    for (i = 0; i < 280; i = (i + 1) & 0xffff, p++) {
        if (c == *p) {
            return i;
        }
    }
    return 0xfffe;
}
