#include "symbols.h"


/* actor_getCharParamTableBase 0x18DD60, 64 bytes */
/* desc: Returns the f20 offset-table pointer of the character resource loaded for the given id. */
int actor_getCharParamTableBase(unsigned short a)
{
    return g_charRes[g_charSlot[a]].f20;
}
