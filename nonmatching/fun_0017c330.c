/* NON-MATCHING best attempt: 97.4%: case 1,3,5,7 return 10 then separate case 13 return 10 (gives target test order 13,7,5,3,1); i=0 before ptr setup fixes move v0 placement. Left: case-7 branch is beql to end (target plain beq+nop to the shared li 10 block), and slt/slti dest v1 vs target at (same as 0x17c410). a4-a6 vs t0-t2 is only naming. Tried this run: case 13 break to shared tail (82.9%) */
#include "symbols.h"

/* FUN_0017c330 0x17C330, 224 bytes */
int FUN_0017c330(unsigned arg)
{
    int i;
    Ent16 *p4, *p2, *p0, *t;

    switch (g_gameMode) {
    case 1:
    case 3:
    case 5:
    case 7:
        return 10;
    case 13:
        return 10;
    default:
        i = 0;
        p4 = g_92edf0;
        p2 = g_92ed50;
        p0 = g_92ee90;
        for (; i < 10; i++) {
            if (g_gameMode == 4)
                t = p4;
            else if (g_gameMode == 2)
                t = p2;
            else
                t = p0;
            if (arg >= t->thr)
                return i;
            p4++;
            p2++;
            p0++;
        }
        return 10;
    }
}
