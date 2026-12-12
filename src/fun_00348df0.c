#include "symbols.h"

extern int g_3d64a0[];
extern int pad_readButtons();
extern int menu_stepIndexUpDown(int, unsigned char, int);
extern void FUN_0014e3f0(int, int);
extern void net_startScreenExit(void *);
extern void net_setPendingScene(int, SceneFn);
extern void net_requestCategoryList(void);
extern void net_listMenuInit(void);

/* net_optionMenuLoop 0x348DF0, 880 bytes */
/* desc: Handles the online option menu, changing four settings and opening the name lists, save or load. */
void net_optionMenuLoop(void)
{
    int s0 = pad_readButtons(3, 2, 0) & 0xffff;
    if (g_1dfbea9 != 0) {
        g_1de4378 = (unsigned char)menu_stepIndexUpDown(7, g_1de4378, s0);
    } else {
        g_1de4378 = g_3d64a0[(unsigned char)menu_stepIndexUpDown(7, g_1de4378, s0)];
    }
    s0 = (unsigned short)s0;
    if (s0 & 0x20) {
        switch (g_1de4378) {
        case 0:
            FUN_0014e3f0(0x125, 0);
            g_1dfbea9 = (g_1dfbea9 == 2) ? 0 : g_1dfbea9 + 1;
            break;
        case 1:
            FUN_0014e3f0(0x125, 0);
            g_1dfbea8 = (g_1dfbea8 == 4) ? 0 : g_1dfbea8 + 1;
            break;
        case 2:
            FUN_0014e3f0(0x125, 0);
            g_1dfbeaa = (g_1dfbeaa == 2) ? 0 : g_1dfbeaa + 1;
            break;
        case 3:
            FUN_0014e3f0(0x125, 0);
            g_1dfbeab = (g_1dfbeab == 3) ? 0 : g_1dfbeab + 1;
            break;
        }
    } else if (s0 & 0x80) {
        switch (g_1de4378) {
        case 0:
            FUN_0014e3f0(0x125, 0);
            g_1dfbea9 = (g_1dfbea9 == 0) ? 2 : g_1dfbea9 - 1;
            break;
        case 1:
            FUN_0014e3f0(0x125, 0);
            g_1dfbea8 = (g_1dfbea8 == 0) ? 4 : g_1dfbea8 - 1;
            break;
        case 2:
            FUN_0014e3f0(0x125, 0);
            g_1dfbeaa = (g_1dfbeaa == 0) ? 2 : g_1dfbeaa - 1;
            break;
        case 3:
            FUN_0014e3f0(0x125, 0);
            g_1dfbeab = (g_1dfbeab == 0) ? 3 : g_1dfbeab - 1;
            break;
        }
    }
    if (s0 & 0x4000) {
        FUN_0014e3f0(0x13e, 0);
        net_startScreenExit((void *)net_requestCategoryList);
    } else if (s0 & 0x2000) {
        switch (g_1de4378) {
        case 4:
            FUN_0014e3f0(0x126, 0);
            net_startScreenExit((void *)net_listMenuInit);
            break;
        case 5:
            FUN_0014e3f0(0x126, 0);
            g_gameMode = 15;
            net_setPendingScene((int)save_startWriteFlow, (SceneFn)net_optionMenuSetup);
            net_startScreenExit((void *)net_runStoredScene);
            break;
        case 6:
            FUN_0014e3f0(0x126, 0);
            g_gameMode = 15;
            net_setPendingScene((int)save_startReadFlow, (SceneFn)net_optionMenuSetup);
            net_startScreenExit((void *)net_runStoredScene);
            break;
        }
    }
}
