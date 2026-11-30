#include "symbols.h"


/* actor_getCharFrameAttrTable 0x18D740, 64 bytes */
/* desc: Returns the character resource's table at +0x58, used to look up animation frame attributes. */
int actor_getCharFrameAttrTable(unsigned short a)
{
    return g_charRes[g_charSlot[a]].f58;
}
