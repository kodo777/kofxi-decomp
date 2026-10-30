#include "symbols.h"

/* FUN_00187030 0x187030, 48 bytes */
void FUN_00187030(short *p)
{
    if (p[640] > 0) {
        p[640] = p[640] - 1;
    }
    if (p[640] <= 0) {
        p[640] = 0;
    }
}
