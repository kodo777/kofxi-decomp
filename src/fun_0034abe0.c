#include "symbols.h"

extern unsigned int pad_readButtons(int a, int b, int c);
extern unsigned int menu_moveCursorByTable(void *p, int a, int b);
extern void FUN_0014e3f0(int a, int b);
extern void net_startScreenExit(void *p);
extern char net_listMenuInit[];
extern char D_3D7680[];
extern unsigned int g_1dfbe80;

/* net_recentListSelectLoop 0x34ABE0, 208 bytes */
/* desc: Selects an entry in the 20-entry recent list to add or remove its registration, or cancels to the list menu. */
void net_recentListSelectLoop(void)
{
    int s0 = pad_readButtons(3, 2, 0) & 0xFFFF;
    unsigned short a1;
    int r;
    r = menu_moveCursorByTable(D_3D7680, (unsigned char)g_1de4378, s0) & 0xFF;
    a1 = s0;
    g_1de4378 = r;
    if (a1 & 0x4000) {
        g_1de4378 = 0;
        FUN_0014e3f0(0x13E, 0);
        net_startScreenExit(net_listMenuInit);
        return;
    }
    if ((a1 & 0x2000) && ((unsigned int)(r % 20) < g_1dfbe80)) {
        FUN_0014e3f0(0x126, 0);
        net_recentToggleRegistration();
    }
}
