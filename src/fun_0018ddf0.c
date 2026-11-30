#include "symbols.h"


/* actor_getCharBattleTableBase 0x18DDF0, 64 bytes */
/* desc: Returns the f44 offset-table pointer of the character resource, which holds damage, hit and threshold tables. */
int actor_getCharBattleTableBase(unsigned short a)
{
    return g_charRes[g_charSlot[a]].f44;
}
