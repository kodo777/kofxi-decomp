#include "symbols.h"

extern unsigned char *actor_getCharBattleTable(int a, int b);

/* actor_getCharBattleTableEntry 0x18E360, 160 bytes */
/* desc: Returns the 6-byte entry of character battle table 3 or 4, or null. */
unsigned char *actor_getCharBattleTableEntry(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char *p;
    switch (b) {
    case 0:
        p = actor_getCharBattleTable(a, 3);
        if (p != 0) {
            return p + c * 6;
        }
        break;
    case 1:
        p = actor_getCharBattleTable(a, 4);
        if (p != 0) {
            return p + c * 6;
        }
        break;
    }
    return 0;
}
