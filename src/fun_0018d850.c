#include "symbols.h"

extern char *actor_getCharHitTable(unsigned short a, unsigned char b);

/* actor_getCharHitValue 0x18D850, 64 bytes */
/* desc: Returns the halfword at offset 2 of the indexed 6-byte record in a character hit table. */
short actor_getCharHitValue(unsigned short a, unsigned char b, unsigned char c)
{
    char *p = actor_getCharHitTable(a, b);
    return *(short *)(p + c * 6 + 2);
}
