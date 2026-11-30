#include "symbols.h"
extern void FUN_002fda10(void);
extern void FUN_002fdba0(void);
extern void FUN_002fdd60(void);
extern void FUN_002099d0(void (*fn)(void));
extern void (*g_1dfbe80)(void);
extern void (*g_1dfbe84)(void);

/* menu_showChoiceDefaultSecond 0x2FE270, 192 bytes */
/* desc: Shows a two-way choice message with the cursor starting on the second callback. */
void menu_showChoiceDefaultSecond(int a, void (*cb1)(void), void (*cb2)(void))
{
    menu_loadMcMessageData(a & 0xffff);
    if (cb1) {
        g_1dfbe80 = cb1;
    } else {
        g_1dfbe80 = FUN_002fda10;
    }
    if (cb2) {
        g_1dfbe84 = cb2;
    } else {
        g_1dfbe84 = FUN_002fda10;
    }
    g_1dfbe90 = 1;
    if (g_gameMode == 15) {
        FUN_002099d0(FUN_002fdba0);
    } else {
        FUN_002099d0(FUN_002fdd60);
    }
}
