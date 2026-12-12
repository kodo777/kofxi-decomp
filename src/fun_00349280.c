#include "symbols.h"

extern int pad_readButtons(int, int, int);
extern int menu_stepIndexUpDown(int, unsigned char, int);
extern void FUN_0014e3f0(int, int);
extern void net_startScreenExit(void *);
extern int g_1dfbe88;

/* net_listMenuLoop 0x349280, 272 bytes */
/* desc: Three-item menu that opens the recent list or one of the two registered name lists. */
void net_listMenuLoop(void)
{
    unsigned int pad = pad_readButtons(3, 2, 0) & 0xFFFF;
    unsigned short b;
    int r = menu_stepIndexUpDown(3, g_1de4378, pad) & 0xFF;
    b = pad;
    g_1de4378 = r;
    if (b & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        net_startScreenExit(net_listMenuBackToOption);
    } else if (b & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        switch (g_1de4378) {
        case 0:
            g_1dfbe88 = 0;
            net_startScreenExit(net_recentListLoadInit);
            break;
        case 1:
            g_1dfbe88 = 1;
            net_startScreenExit(net_listSelectInit);
            break;
        case 2:
            g_1dfbe88 = 2;
            net_startScreenExit(net_listSelectInit);
            break;
        }
    }
}
