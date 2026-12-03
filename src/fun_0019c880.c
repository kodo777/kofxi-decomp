#include "symbols.h"

/* actor_setFlagFCBit1 0x19C880, 16 bytes */
/* desc: Sets bit 0x02 of the byte at offset 0xFC. */
void actor_setFlagFCBit1(unsigned char *p)
{
    p[252] |= 2;
}
