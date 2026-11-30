#include "symbols.h"


/* com_getCharDecisionData 0x18DC20, 64 bytes */
/* desc: Returns the character resource's CPU decision data at +0x68. */
int com_getCharDecisionData(unsigned short a)
{
    return g_charRes[g_charSlot[a]].f68;
}
