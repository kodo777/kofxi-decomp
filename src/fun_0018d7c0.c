#include "symbols.h"


/* actor_getCharScriptBase 0x18D7C0, 64 bytes */
/* desc: Returns the character resource's script data base used by the animation interpreter. */
int actor_getCharScriptBase(unsigned short a)
{
    return g_charRes[g_charSlot[a]].f18;
}
