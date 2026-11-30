#include "symbols.h"


/* actor_getCharSpriteTable 0x18D780, 64 bytes */
/* desc: Returns the character resource's table at +0x1C, whose offsets locate the sprite data being drawn. */
int actor_getCharSpriteTable(unsigned short a)
{
    return g_charRes[g_charSlot[a]].f1c;
}
