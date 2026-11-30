#include "symbols.h"
extern void FUN_002fda10(void);
extern void FUN_002fdba0(void);
extern void FUN_002fdd60(void);
extern void FUN_002099d0(void (*fn)(void));
extern void (*g_1dfbe80)(void);
extern void (*g_1dfbe84)(void);

/* menu_showChoiceDefaultFirst 0x2FE1B0, 192 bytes */
/* desc: Shows a two-way choice message with the cursor starting on the first callback. */
void menu_showChoiceDefaultFirst(int a, void (*b)(void), void (*c)(void))
{
    menu_loadMcMessageData(a & 0xffff);
    if (b != 0) {
        g_1dfbe80 = b;
    } else {
        g_1dfbe80 = FUN_002fda10;
    }
    if (c != 0) {
        g_1dfbe84 = c;
    } else {
        g_1dfbe84 = FUN_002fda10;
    }
    g_1dfbe90 = 0;
    if (g_gameMode == 0xF) {
        FUN_002099d0(FUN_002fdba0);
    } else {
        FUN_002099d0(FUN_002fdd60);
    }
}
