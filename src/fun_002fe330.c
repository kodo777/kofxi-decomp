#include "symbols.h"
extern void FUN_002fda10(void);
extern void FUN_002099d0(void (*fn)(void));
extern void (*g_1dfbe80)(void);
extern void (*g_1dfbe84)(void);
extern unsigned short g_1dfbe92;

/* menu_showChoiceTimeout 0x2FE330, 160 bytes */
/* desc: Shows a two-way choice that falls to the second callback after 900 frames. */
void menu_showChoiceTimeout(int a, void (*cb1)(void), void (*cb2)(void))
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
    g_1dfbe92 = 900;
    FUN_002099d0(FUN_002fde60);
}
