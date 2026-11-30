#include "symbols.h"
extern void FUN_002fda10(void);
extern void FUN_002fdb40(void);
extern void FUN_002fdca0(void);
extern void FUN_002099d0(void (*fn)(void));
extern void (*g_1dfbe80)(void);

/* menu_showMessageConfirm 0x2FE0D0, 128 bytes */
/* desc: Loads a message and shows it with the single-callback handler chosen by game mode. */
void menu_showMessageConfirm(int a, void (*cb)(void))
{
    menu_loadMcMessageData(a & 0xffff);
    if (cb != 0) {
        g_1dfbe80 = cb;
    } else {
        g_1dfbe80 = FUN_002fda10;
    }
    if (g_gameMode == 15) {
        FUN_002099d0(FUN_002fdb40);
        return;
    }
    FUN_002099d0(FUN_002fdca0);
}
