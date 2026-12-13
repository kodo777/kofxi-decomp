#include "symbols.h"

extern unsigned short FUN_00169ea0(void *a0);

/* FUN_00188290 0x188290, 96 bytes */
short FUN_00188290(void *arg0)
{
    unsigned short r;
    if (*(unsigned int *)((char *)arg0 + 0x49c) & 0x08000100) {
        return -1;
    }
    r = FUN_00169ea0(arg0);
    if (r == 0xffff) {
        return -1;
    }
    return r;
}
