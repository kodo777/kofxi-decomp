/* NON-MATCHING best attempt: 99.5%: only slt/slti dest is v1 in ours vs at in target (bnezl at); switch case order (source 1,3,5,7,13) and ternary polarity (==6 ? ec50 : ecd0) fixed; tried if-chain, p/q pointer increments, a>=thr */
#include "symbols.h"

/* FUN_0017c410 0x17C410, 176 bytes */
int FUN_0017c410(unsigned short a)
{
    int i;
    switch (g_gameMode) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 13:
        return 10;
    }
    for (i = 0; i < 10; i++) {
        Ent12 *t = (g_gameMode == 6) ? &g_92ec50[i] : &g_92ecd0[i];
        if (a >= t->thr)
            return i;
    }
    return 10;
}
