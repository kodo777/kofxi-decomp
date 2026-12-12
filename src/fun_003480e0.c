#include "symbols.h"

extern unsigned short pad_readButtons(int, int, int);
extern unsigned char menu_moveCursorByTable(void *, int, int);
extern void FUN_0014e3f0(int, int);
extern void net_startScreenExit(void *);
extern void net_setPendingScene(void *, void *);
extern void net_nameEntryInit(void);
extern char D_3d4aa0[];
extern char *g_3d4060;
extern int g_1dfbe80;
extern int g_1dfbe84;

/* desc: Handles the server selection list, including entering a server, password input, entry deletion prompt and quitting. */
void net_serverSelectLoop(void) {
    int pad;
    unsigned p2;
    pad = pad_readButtons(3, 2, 0) & 0xFFFF;
    g_1de4378 = menu_moveCursorByTable(D_3d4aa0, *(unsigned char *)&g_1de4378, pad);
    p2 = pad & 0xFFFF;
    if (p2 & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        net_startScreenExit(net_serverSelectQuitConfirmInit);
    }
    if (p2 & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        if (g_1de4378 < 5) {
            if (g_3d4060[g_1de4378 * 0x60] != 0x48) {
                g_1dfbe84 = 0;
                net_setPendingScene(net_sendNewServerEntry, net_serverSelectReturn);
                g_1dfbe80 = g_1de4378;
                net_startScreenExit(net_nameEntryInit);
            } else {
                net_startScreenExit(net_sendServerEnterRequest);
            }
        } else if (g_1de4378 < 10) {
            if (g_3d4060[g_1de4378 * 0x60 - 0x1e0] == 0x48) {
                net_startScreenExit(net_serverDeleteConfirmInit);
            }
        } else {
            net_startScreenExit(net_serverSelectQuitConfirmInit);
        }
    }
}
