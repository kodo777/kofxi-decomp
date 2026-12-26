/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_3dc750 g_3dc750_shared_h
#define g_3dc758 g_3dc758_shared_h
#define g_3dc760 g_3dc760_shared_h
#include "symbols.h"
#undef g_3dc750
#undef g_3dc758
#undef g_3dc760

/* the script offsets per class: const, so the loads may move past the stores to the actor as in the original */
extern const unsigned char g_3dc750[8];
extern const unsigned char g_3dc758[3];
extern const unsigned char g_3dc760[3];

/* com_pickClassScript 0x13D8C0, 352 bytes */
/* desc: Picks the computer player's script class for where the actor is (ground, rising, falling), keeps it in comScriptClass
 * (0x40 rising, 0x80 falling) and returns one of the class's n entries of p at random. */
unsigned char com_pickClassScript(Actor *a, unsigned char *p)
{
    int where;
    int n;
    int unused;
    int r;
    int lv;

    if (!(a->flags490 & 0x2000)) {
        where = 0;
    } else if (a->velY < 0) {
        where = 2;
    } else {
        where = 1;
    }
    switch (where) {
    case 0:
        lv = com_rollGroundScriptClass();
        lv += g_415c68;
        if (lv < 0) {
            lv = 0;
        }
        if (lv >= 8) {
            lv = 7;
        }
        a->comScriptClass = lv;
        p += g_3dc750[lv];
        n = 4;
        break;
    case 1:
        lv = com_rollAirScriptClass();
        a->comScriptClass = lv;
        a->comScriptClass |= 0x40;
        p += g_3dc758[lv];
        n = 2;
        break;
    case 2:
        lv = com_rollAirScriptClass();
        a->comScriptClass = lv;
        a->comScriptClass |= 0x80;
        p += g_3dc760[lv];
        n = 2;
        break;
    }
    r = (int)((rand_unitFloat() * (float)n));
    p += r;
    return p[0];
}
