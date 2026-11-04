#include "symbols.h"

extern int FUN_0020a360(unsigned short *s);

/* FUN_003429b0 0x3429B0, 144 bytes */
int FUN_003429b0(unsigned short *a, unsigned short *b)
{
    if (FUN_0020a360(a) != FUN_0020a360(b)) {
        return 1;
    }
    while (*a != 0xffff) {
        if (*a++ != *b++) {
            return 1;
        }
    }
    return 0;
}
