#include "symbols.h"

/* bullet_cmdClearFlag3A4Bit10 0x144460, 32 bytes */
/* desc: Script command that clears bit 0x10 of the halfword flags at +0x3A4. */
int bullet_cmdClearFlag3A4Bit10(void *a, char *b)
{
    *(unsigned short *)(b + 0x3A4) &= 0xFFEF;
    return 0;
}
