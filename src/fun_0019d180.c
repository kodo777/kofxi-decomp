#include "symbols.h"

/* actor_setFlagFCBit5 0x19D180, 16 bytes */
/* desc: Sets bit 0x20 of the byte at offset 0xFC, like the actor_setFlagFCBit0..4 setters. */
void actor_setFlagFCBit5(unsigned char *p)
{
    p[0xFC] |= 0x20;
}
