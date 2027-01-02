#include "symbols.h"

extern int actor_getCharMoveTable(unsigned short idx, unsigned int flags);

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
/* actor_getMoveScript 0x141CA0, 80 bytes */
/* desc: Returns the script at an index of the character's move table by adding its offset to the end of the offset list. */
char *actor_getMoveScript(unsigned short a0, unsigned int a1, int idx)
{
    unsigned short *p = (unsigned short *)actor_getCharMoveTable(a0, a1);
    unsigned short n = *p;
    unsigned short *q = p + 1;
    unsigned short off = q[idx];
    return (char *)(q + n) + off;
}
#pragma pop
