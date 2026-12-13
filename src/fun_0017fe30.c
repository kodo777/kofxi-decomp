#include "symbols.h"

extern char *actor_getCharHitTable(unsigned short a, unsigned char b);
extern unsigned short side_getH12(unsigned int arg);
extern int side_setH12(unsigned int a, unsigned short v);

/* actor_applyAttackEntry 0x17FE30, 160 bytes */
/* desc: Reads an entry from the actor's own character table, updates side flags and returns its animation id. */
short actor_applyAttackEntry(Actor *obj, unsigned char b, unsigned char idx, short *out)
{
    short *e = (short *)(actor_getCharHitTable(obj->charId, b) + idx * 6);
    unsigned short f = *out = e[0];
    side_setH12(obj->id, ((unsigned short)(side_getH12(obj->id) | 0x10)) & 0xdfdf);
    if ((unsigned short)f & 0x80)
        return -1;
    return e[1];
}
