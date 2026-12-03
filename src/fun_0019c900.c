#include "symbols.h"

/* actor_setFlagFCBit3 0x19C900, 16 bytes */
/* desc: Sets bit 0x08 of the byte at offset 0xFC. */
void actor_setFlagFCBit3(unsigned char *p)
{
    p[252] |= 8;
}
