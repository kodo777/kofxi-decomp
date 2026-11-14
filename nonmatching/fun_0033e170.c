/* NON-MATCHING best attempt: best 98.3%: register allocation only: case1/2 lui order for D_9BDD9E (separate symbol in orig), case4 a1/a3/v1 reg swap. Tried int/uchar arg0,b; base ptr p; s1 Side* for side1 members */
#include "symbols.h"
#include "scene.h"

extern void FUN_00311270(void *p, int a);
extern void FUN_0014b240(void);
extern void FUN_0033dfc0(unsigned char a);
extern void FUN_0033e0b0(int a);

void FUN_0033e170(int arg0) {
    unsigned char a;
    int b;
    char *p;
    Side *s1;
    switch (g_practice.o8) {
    case 0:
        FUN_0014b240();
        return;
    case 1:
        g_sides[1].b06 = 1;
        g_sides[0].b06 = 0;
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
            a = (arg0 & 0xff) - 1;
            p = (char *)&g_sides[0].b06;
            b = a ^ 1;
            *(p + a * 0x248) = 1;
            *(p + b * 0x248) = 0;
            FUN_0033dfc0(b);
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
