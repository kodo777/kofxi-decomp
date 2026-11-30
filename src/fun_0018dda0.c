#include "symbols.h"

/* actor_getCharParamTable 0x18DDA0, 80 bytes */
/* desc: Returns sub-table b of the character's f20 offset table, or 0 if there is no table. */
int actor_getCharParamTable(unsigned char a, unsigned char b)
{
    int p = actor_getCharParamTableBase(a);
    return p ? p + *(unsigned short *)(p + b * 2) : 0;
}
