#include "symbols.h"

/* actor_getColorSlotBase 0x12E8C0, 48 bytes */
/* desc: Computes a base slot number (index * 6 + 2) from the side and member bits of an actor id for actor and bullet work init. */
int actor_getColorSlotBase(unsigned int a)
{
    return (((a & 0x30) >> 4) + ((a & 0xc) >> 2) * 3) * 6 + 2;
}
