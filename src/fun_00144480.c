#include "symbols.h"

/* bullet_cmdSetMask3E9 0x144480, 48 bytes */
/* desc: Script command that sets the byte at +0x3E9 to the single bit numbered by its argument, or to zero. */
int bullet_cmdSetMask3E9(unsigned short *a, char *b)
{
    unsigned short v = *a;
    if (v != 0) {
        b[0x3e9] = 1 << ((v & 0xffff) - 1);
    } else {
        b[0x3e9] = 0;
    }
    return 1;
}
