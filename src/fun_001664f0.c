#include "symbols.h"

extern int FUN_00166560(void *p, int n);

/* fun_001664f0 0x1664F0, 112 bytes */
int FUN_001664f0(unsigned char *p)
{
    int r = 0;
    if (p[0x3c3] != 0) {
        if (FUN_00166560(p, 0) != 0) {
            r |= 1;
        } else {
            r |= 2;
        }
    }
    if (p[0x3df] != 0) {
        if (FUN_00166560(p, 1) != 0) {
            r |= 4;
        } else {
            r |= 8;
        }
    }
    return r;
}
