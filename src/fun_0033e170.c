#include "symbols.h"
#include "scene.h"

extern void FUN_00311270(void *p, int a);
extern void FUN_0014b240(void);
extern void FUN_0033dfc0(unsigned char a);
extern void FUN_0033e0b0(int a);

static inline void selectSide(unsigned char a) {
    g_sides[a].b06 = 1;
    g_sides[a ^ 1].b06 = 0;
    FUN_0033dfc0(a ^ 1);
}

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
            selectSide((unsigned char)arg0 - 1);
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
