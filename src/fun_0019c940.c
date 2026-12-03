#include "symbols.h"

/* actor_setFlagFCBit4 0x19C940, 16 bytes */
/* desc: Sets bit 0x10 of the byte at offset 0xFC. */
void actor_setFlagFCBit4(unsigned char *p)
{
    p[0xFC] |= 0x10;
}
