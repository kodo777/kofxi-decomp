#include "symbols.h"

/* FUN_002ffab0 0x2FFAB0, 128 bytes */
void FUN_002ffab0(void)
{
    int n;
    FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
    FUN_0011ed18(0, 0, &n);
    if (n > 0) {
        menu_showChoiceDefaultSecond(6, (void (*)(void))(int)FUN_002ffb30, (void (*)(void))(int)FUN_002ffed0);
    } else {
        FUN_002fdfa0(FUN_002ffb30);
    }
}
