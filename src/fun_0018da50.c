#include "symbols.h"


/* actor_getCharAnimAttrTable 0x18DA50, 64 bytes */
/* desc: Returns the character resource's per-animation attribute table at +0x24. */
int actor_getCharAnimAttrTable(unsigned short a)
{
    return g_charRes[g_charSlot[a]].f24;
}
