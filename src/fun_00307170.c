#include "symbols.h"

extern unsigned char g_9e9730;
extern unsigned short pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void pause_setPage(void *);
extern char pause_returnToMenuPage[];

/* pause_commandListPage 0x307170, 480 bytes */
/* desc: Runs the command list page: changes the list with the pad and handles closing or going back. */
void pause_commandListPage(void)
{
    int s = pad_readButtons(g_9e9730, 0, 0) & 0xFFFF;
    if (s & 0x20) {
        FUN_0014e3f0(0x125, 0);
        pause_nextCommandListPage();
    } else if (s & 0x80) {
        FUN_0014e3f0(0x125, 0);
        pause_prevCommandListPage();
    }
    pause_requestCommandListRender();
    if (g_gameMode == 8) {
        if (s & 1) {
            FUN_0014e3f0(0x13E, 0);
            pause_leaveCommandList();
        } else if (menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13E, 0);
            pause_leaveCommandList();
        }
    } else if ((unsigned)(g_9e95c0 - 1) < 2) {
        if (s & 1) {
            FUN_0014e3f0(0x13E, 0);
            pause_leaveCommandList();
        } else if (menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13E, 0);
            pause_leaveCommandList();
        }
    } else {
        if (s & 8) {
            pause_close();
        } else if (menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13E, 0);
            g_1dde818 = 0;
            pause_setPage(pause_returnToMenuPage);
        }
    }
}
