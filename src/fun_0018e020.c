#include "symbols.h"

extern unsigned char *actor_getCharBattleTable(int a, int b);

/* actor_getAttackParam 0x18E020, 352 bytes */
/* desc: Reads one field of an 18-byte per-character attack record, such as the gauge or score amounts. */
short actor_getAttackParam(unsigned char a, unsigned short b, unsigned char c)
{
    short r = 0;
    unsigned char *p = actor_getCharBattleTable(a, 0);
    if (p != 0) {
        p = p + b * 18;
        switch (c) {
        case 0: r = p[1]; break;
        case 1: r = p[0]; break;
        case 2: r = p[3]; break;
        case 3: r = p[2]; break;
        case 4: r = p[5]; break;
        case 5: r = p[4]; break;
        case 6: r = p[7]; break;
        case 7: r = p[6]; break;
        case 8: r = p[9]; break;
        case 9: r = p[8]; break;
        case 10: r = ((signed char *)p)[11]; break;
        case 11: r = ((signed char *)p)[10]; break;
        case 12: r = ((signed char *)p)[13]; break;
        case 13: r = ((signed char *)p)[12]; break;
        case 14: r = *(short *)(p + 14); break;
        case 15: r = *(short *)(p + 16); break;
        }
    }
    return r;
}
