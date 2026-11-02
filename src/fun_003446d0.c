#include "symbols.h"

extern int FUN_0020a360(void);

/* fun_003446d0 0x3446D0, 80 bytes */
void FUN_003446d0(unsigned short *p)
{
    if (FUN_0020a360() > 64) {
        p[62] = 0x11a;
        p[63] = 0x11a;
        p[64] = 0xffff;
    }
}
