#include "symbols.h"

extern unsigned char g_35c2e0[];
extern unsigned char *actor_getCharBattleTable(int a, int b);

/* FUN_0012e830 0x12E830, 144 bytes */
unsigned char FUN_0012e830(unsigned short a, unsigned char b)
{
    unsigned char *p;
    if (a != 0x30) {
        if (b >= 15) {
            b &= 0xf;
        }
        p = actor_getCharBattleTable(a, 6);
        if (p != 0) {
            return p[b];
        }
        return g_35c2e0[b];
    } else {
        return g_35c2e0[b];
    }
}
