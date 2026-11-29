/* this attempt keeps its own declaration of menu_showChoiceDefaultFirst (it clashes with symbols.h): symbols.h's is renamed out of the way */
#define menu_showChoiceDefaultFirst FUN_002fe1b0_symbols_h
#include "symbols.h"
#undef menu_showChoiceDefaultFirst

extern unsigned char g_415cf0;
extern void menu_showChoiceDefaultFirst(int id, void (*fn)(void), int arg);
extern void FUN_002fdfa0(void (*fn)(void));

void FUN_00300830(void)
{
    menu_showChoiceDefaultFirst(1000, FUN_00300850, 0);
}

void FUN_00300850(void)
{
    FUN_002fdfa0(FUN_00300860);
}

void FUN_00300860(void)
{
    if (g_415cf0 != 0) {
        return;
    }
    FUN_001a1380();
    menu_showChoiceTimeout(1001, 0, (void (*)(void))(int)FUN_003008a0);
}
