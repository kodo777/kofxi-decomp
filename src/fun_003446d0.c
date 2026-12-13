#include "symbols.h"

extern int FUN_0020a360(unsigned short *s);

/* fun_003446d0 0x3446D0, 80 bytes */
/* desc: Truncates a UTF-16 name to 62 characters plus a marker and terminator when it is longer than 64. */
void net_truncateNetcnfName(unsigned short *p)
{
    if (FUN_0020a360(p) > 64) {
        p[62] = 0x11a;
        p[63] = 0x11a;
        p[64] = 0xffff;
    }
}
