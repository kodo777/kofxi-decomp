#include "symbols.h"

extern unsigned short *actor_getCharBattleTable(int a, int b);

/* FUN_00168d60 0x168D60, 176 bytes */
int FUN_00168d60(Actor *obj, unsigned short flags)
{
    unsigned short *p = actor_getCharBattleTable(obj->hea, 5);
    unsigned char idx;
    if (flags & 0x100) idx = 0;
    else if (flags & 0x200) idx = 1;
    else if (flags & 0x400) idx = 2;
    else if (flags & 0x800) idx = 3;
    else idx = 0;
    return actor_getOpponentDistanceX(obj->id) >= p[(unsigned char)idx] * 2;
}
