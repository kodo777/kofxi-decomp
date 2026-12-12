#include "symbols.h"

extern int pad_readButtons(int, int, int);
extern int menu_stepIndexUpDown(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void net_startScreenExitFade(void *);
extern void net_startScreenExit(void *);

/* D_3443F0 0x3443F0, 320 bytes */
void D_3443F0(void)
{
    int a;
    g_1de4378 = menu_stepIndexUpDown(4, *(unsigned char *)&g_1de4378, pad_readButtons(2, 2, 0) & 0xFFFF) & 0xFF;
    a = pad_readButtons(2, 0, 0) & 0xFFFF;
    if (a & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        net_startScreenExitFade(net_exitToMainMenu);
    } else if (a & 0x2000) {
        switch (g_1de4378) {
        case 0:
            FUN_0014e3f0(0x126, 0);
            menu_setConfirmPadPort();
            net_startScreenExit(net_kddiBootEnter);
            break;
        case 1:
            FUN_0014e3f0(0x126, 0);
            net_startScreenExitFade(net_bootNtguiInit);
            break;
        case 2:
            FUN_0014e3f0(0x126, 0);
            net_startScreenExitFade(net_bootNf25Init);
            break;
        case 3:
            FUN_0014e3f0(0x126, 0);
            net_startScreenExitFade(net_exitToMainMenu);
            break;
        }
    }
}
