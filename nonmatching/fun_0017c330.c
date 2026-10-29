/* NON-MATCHING best attempt: 93.6%: same shape; switch sorts cases 1,3,7,13 vs target 13,7,5,3,1; loop ptrs in a4-a6 and slt dest v1 vs target t0-t2 and at (same at-vs-v1 issue as 0x17c410). Tried indexed loop, if-chain, if(13)+switch */
#include "symbols.h"

/* FUN_0017c330 0x17C330, 224 bytes */
int FUN_0017c330(unsigned arg)
{
    int i;
    Ent16 *p4, *p2, *p0, *t;

    switch (g_gameMode) {
    case 13:
        return 10;
    case 7:
    case 5:
    case 3:
    case 1:
        return 10;
    default:
        p4 = g_92edf0;
        p2 = g_92ed50;
        p0 = g_92ee90;
        for (i = 0; i < 10; i++) {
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
