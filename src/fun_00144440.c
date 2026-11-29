#include "symbols.h"

/* bullet_cmdSetFlag3A4Bit10 0x144440, 32 bytes */
/* desc: Script command that sets bit 0x10 of the halfword flags at +0x3A4. */
int bullet_cmdSetFlag3A4Bit10(void *a, char *b)
{
    *(unsigned short *)(b + 0x3A4) |= 0x10;
    return 0;
}
