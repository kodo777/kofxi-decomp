/* NON-MATCHING best attempt: best 99.7%: only case4 reg swap left: a (uchar) gets a3 and constant 1 gets a2, target the reverse (a2=a, a3=1). Fixed: case1 lui order by writing g_sides[0].b06=0 before g_sides[1].b06=1 (scheduler reorders stores); g_sides[a].b06 / g_sides[a^1].b06 indexing instead of char* base (98.8->99.5). Tried: b=a^1 temp (worse), uchar arg0 param (95%), a^1 store first (worse), a declared in block, (unsigned char)arg0-1 */
#include "symbols.h"
#include "scene.h"

extern void FUN_00311270(void *p, int a);
extern void FUN_0014b240(void);
extern void FUN_0033dfc0(unsigned char a);
extern void FUN_0033e0b0(int a);

void FUN_0033e170(int arg0) {
    Side *s1;
    switch (g_practice.o8) {
    case 0:
        FUN_0014b240();
        return;
    case 1:
        g_sides[0].b06 = 0;
        g_sides[1].b06 = 1;
        FUN_0033dfc0(0);
        FUN_0014b240();
        return;
    case 2:
        g_sides[1].b06 = 0;
        g_sides[0].b06 = 1;
        FUN_0033dfc0(1);
        FUN_0014b240();
        return;
    case 4:
        if (arg0 != 0) {
            unsigned char a = (unsigned char)arg0 - 1;
            g_sides[a].b06 = 1;
            g_sides[a ^ 1].b06 = 0;
            FUN_0033dfc0(a ^ 1);
            FUN_0014b240();
            return;
        }
    case 3:
        g_sides[0].b06 = 0;
        g_sides[1].b06 = 0;
        FUN_00311270(&g_sides[0].member[0], 0);
        FUN_00311270(&g_sides[0].member[1], 1);
        FUN_00311270(&g_sides[0].member[2], 2);
        s1 = &g_sides[1];
        FUN_00311270(&s1->member[0], 3);
        FUN_00311270(&s1->member[1], 4);
        FUN_00311270(&s1->member[2], 5);
        FUN_0033e0b0(0);
        FUN_0033e0b0(1);
        FUN_0014b240();
        return;
    }
}
