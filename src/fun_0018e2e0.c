#include "symbols.h"

extern short *actor_getCharBattleTable(int a, int b);

/* actor_getCharBattleTable11Value 0x18E2E0, 48 bytes */
/* desc: Returns the first halfword of the character's battle sub-table 11, or 0 if the table is absent. */
short actor_getCharBattleTable11Value(unsigned char a)
{
    short *p = actor_getCharBattleTable(a, 11);
    if (p != 0) {
        return *p;
    }
    return 0;
}
