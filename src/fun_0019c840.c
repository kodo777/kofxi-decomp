#include "symbols.h"

/* actor_setFlagFCBit0 0x19C840, 16 bytes */
/* desc: Sets bit 0x01 of the byte at offset 0xFC. */
void actor_setFlagFCBit0(unsigned char *p)
{
    p[252] |= 1;
}
