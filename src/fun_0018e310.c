#include "symbols.h"

extern char *actor_getCharFrameAttrTable(unsigned short a);

/* actor_getCharFrameAttrEntry 0x18E310, 80 bytes */
/* desc: Returns entry b of the character's frame attribute offset table, or 0 if there is no table. */
int actor_getCharFrameAttrEntry(unsigned char a, unsigned char b)
{
    char *p = actor_getCharFrameAttrTable(a);
    return p ? (int)p + *(unsigned short *)(p + b * 2) : 0;
}
