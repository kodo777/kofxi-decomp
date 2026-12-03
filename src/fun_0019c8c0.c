#include "symbols.h"

/* actor_setFlagFCBit2 0x19C8C0, 16 bytes */
/* desc: Sets bit 0x04 of the byte at offset 0xFC. */
void actor_setFlagFCBit2(unsigned char *p)
{
    p[252] |= 4;
}
