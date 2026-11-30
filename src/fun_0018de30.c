#include "symbols.h"

/* actor_getCharBattleTable 0x18DE30, 80 bytes */
/* desc: Returns sub-table b of the character's f44 offset table, or 0 if absent or the offset is 0xFFFF. */
int actor_getCharBattleTable(unsigned char a, unsigned char b)
{
    int base = actor_getCharBattleTableBase(a);
    unsigned short off;
    if (base != 0) {
        off = *(unsigned short *)(base + b * 2);
        if (off != 0xffff) base += off;
        else base = 0;
    } else base = 0;
    return base;
}
