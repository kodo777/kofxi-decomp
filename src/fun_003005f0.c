#include "symbols.h"
extern void FUN_002fda10(void);

extern void FUN_0011ee38(int a, int b, int *c, int *d, int e);
extern void FUN_002099d0(void (*fn)(void));

void FUN_003005f0(void)
{
    int c, b, a;
    FUN_0011ee38(0, 0, &a, &b, 0);
    FUN_0011ed18(0, 0, &c);
    if (a != 2) {
        menu_showChoiceDefaultSecond(0, 0, (void (*)(void))(int)FUN_003005f0);
        return;
    }
    switch (c) {
    case -1:
        menu_showChoiceDefaultFirst(35, FUN_00300270, 0);
        return;
    case 0:
        if (a != 2) {
            menu_showChoiceDefaultFirst(0, 0, (void (*)(void))(int)FUN_00300450);
            return;
        }
        break;
    case -2:
        menu_showChoiceDefaultFirst(0, 0, (void (*)(void))(int)FUN_00300450);
        return;
    default:
        menu_showChoiceDefaultFirst(0, 0, (void (*)(void))(int)FUN_00300450);
        return;
    }
    FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
    FUN_0011ed18(0, 0, &c);
    if (c > 0) {
        menu_showMessageBrief(13, save_readFiles);
    } else if (b < 225) {
        menu_showChoiceDefaultSecond(26, 0, (void (*)(void))(int)FUN_00300450);
    } else {
        FUN_002099d0(FUN_002fda10);
    }
}
