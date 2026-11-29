#include "symbols.h"
extern void FUN_003516e0(void);
extern void FUN_002099d0(void (*fn)(void));
extern int g_1dfbe80;
extern int g_1dfbe84;
extern int g_1dfbe88;

void s_3515d0(void)
{
    Side *a = &g_sides[g_9e9490];
    Side *b = &g_sides[g_9e9488];
    int i;
    int na, nb;

    net_resolveColorClash();
    na = 0;
    for (i = 0; i < 3; i++) {
        if (a->member[i].m05 >= 12) na++;
    }
    nb = 0;
    for (i = 0; i < 3; i++) {
        if (b->member[i].m05 >= 12) nb++;
    }
    g_1dfbe80 = na << 4;
    g_1dfbe84 = 0;
    g_1dfbe88 = nb << 4;
    g_1dfbe8c = 0;
    net_resetTimeout();
    FUN_002099d0(FUN_003516e0);
}
