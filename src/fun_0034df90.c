#include "symbols.h"

extern void FUN_00347010(int);
extern void FUN_0034d4d0(int);
extern void scene_WinQuote_B(int);
extern int g_1ddfe50;

void FUN_0034dfa0(void);

/* FUN_0034df90 0x34DF90, 128 bytes (incl. callback FUN_0034dfa0) */
void FUN_0034df90(void)
{
    FUN_00347260((void *)FUN_0034dfa0);
}

void FUN_0034dfa0(void)
{
    g_9e9478 = 0x1000000;
    if (g_1ddfe50 == 2) {
        FUN_00156350((int)FUN_00347010, FUN_0034d4d0);
    } else {
        FUN_00156350((int)FUN_00347010, scene_WinQuote_B);
    }
}
