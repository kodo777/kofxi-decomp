#include "symbols.h"
extern void FUN_002fda10(void);
extern void FUN_002fdba0(void);
extern void FUN_002099d0(void (*fn)(void));
extern void (*g_1dfbe80)(void);
extern void (*g_1dfbe84)(void);

/* menu_showChoiceAllModes 0x2FE3D0, 144 bytes */
/* desc: Like menu_showChoiceDefaultFirst but uses the same handler in every game mode. */
void menu_showChoiceAllModes(unsigned short a, void (*b)(void), void (*c)(void))
{
    menu_loadMcMessageData(a);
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
    FUN_002099d0(FUN_002fdba0);
}
