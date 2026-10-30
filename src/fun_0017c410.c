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
    for (i = 0; i <= 9; i++) {
        Ent12 *t = (g_gameMode == 6) ? &g_92ec50[i] : &g_92ecd0[i];
        if (t->thr <= a)
            return i;
    }
    return 10;
}
