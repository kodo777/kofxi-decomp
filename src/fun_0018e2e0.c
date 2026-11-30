#include "symbols.h"

extern short *actor_getCharBattleTable(int a, int b);

/* FUN_0018e2e0 0x18E2E0, 48 bytes */
short FUN_0018e2e0(unsigned char a)
{
    short *p = actor_getCharBattleTable(a, 11);
    if (p != 0) {
        return *p;
    }
    return 0;
}
