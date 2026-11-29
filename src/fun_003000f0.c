#include "symbols.h"
extern void FUN_002fda10(void);

extern void FUN_0011ee38(int, int, int *, int *, int);
extern void FUN_001284a8(char *, ...);
extern void FUN_002099d0(void (*)(void));
extern char s_403150[];

/* FUN_003000f0 0x3000F0, 384 bytes */
void FUN_003000f0(void)
{
    int c;
    int b;
    int a;

    FUN_0011ee38(0, 0, &a, &b, 0);
    FUN_0011ed18(0, 0, &c);
    if (a != 2) {
        menu_showChoiceDefaultSecond(0, 0, (void (*)(void))(int)FUN_003000f0);
        return;
    }
    switch (c) {
    case -1:
        menu_showChoiceDefaultFirst(0x23, FUN_00300270, 0);
        return;
    case 0:
        break;
    case -2:
        FUN_002099d0(FUN_002fda10);
        return;
    default:
        menu_showChoiceDefaultSecond(0, 0, (void (*)(void))(int)FUN_002fff90);
        return;
    }
    FUN_001284a8(s_403150, s_4030e0);
    FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
    FUN_0011ed18(0, 0, &c);
    if (c > 0) {
        menu_showChoiceDefaultFirst(0x13, FUN_00300270, 0);
    } else if (b < 0xE1) {
        menu_showChoiceDefaultSecond(1, 0, (void (*)(void))(int)FUN_002fff90);
    } else {
        FUN_002099d0(FUN_002fda10);
    }
}
