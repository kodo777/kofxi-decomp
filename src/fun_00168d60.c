#include "symbols.h"

extern unsigned short *actor_getCharBattleTable(int a, int b);

/* actor_isOpponentBeyondButtonRange 0x168D60, 176 bytes */
/* desc: Returns whether the opponent's horizontal distance is at least twice the character's table 5 range for the pressed attack
 * button. */
int actor_isOpponentBeyondButtonRange(Actor *obj, unsigned short flags)
{
    unsigned short *p = actor_getCharBattleTable(obj->charId, 5);
    unsigned char idx;
    if (flags & 0x100) idx = 0;
    else if (flags & 0x200) idx = 1;
    else if (flags & 0x400) idx = 2;
    else if (flags & 0x800) idx = 3;
    else idx = 0;
    return actor_getOpponentDistanceX(obj->id) >= p[(unsigned char)idx] * 2;
}
