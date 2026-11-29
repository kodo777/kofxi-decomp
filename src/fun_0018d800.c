#include "symbols.h"


/* actor_getCharHitTable 0x18D800, 80 bytes */
/* desc: Returns sub-table b of the character resource's offset table at f40, whose entries drive hit and attack reactions. */
char *actor_getCharHitTable(unsigned short a, unsigned char b)
{
    char *p = g_charRes[g_charSlot[a]].f40;
    return p + *(unsigned short *)(p + b * 2);
}
