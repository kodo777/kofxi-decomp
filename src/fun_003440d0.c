#include "symbols.h"
extern int FUN_002ed5e0(int, int, void *, int);
extern void FUN_002ed718(int, void *, int, int);

extern unsigned short g_1ddeae0;

/* net_exchangeInputFrame 0x3440D0, 256 bytes */
/* desc: Sends the local pad word, receives both peers' words via input_updateEdges, and aborts the session after 600 frames
 * without a reply. */
int net_exchangeInputFrame(unsigned short *p)
{
    if (g_9e9478 & 0xFE000000) {
        g_1ddeae0 = *p;
        FUN_002ed718(0, &g_1ddeae0, 2, 0);
        if (FUN_002ed5e0(0, g_9e9490, &g_1ddeae0, 2) != 0) {
            input_updateEdges(g_1ddeae0, g_9e9490);
        }
        if (FUN_002ed5e0(0, g_9e9488, &g_1ddeae0, 2) != 0) {
            input_updateEdges(g_1ddeae0, g_9e9488);
            g_1de4310 = 0;
        } else {
            g_1de4310 += 1;
            if (g_1de4310 >= 600) {
                net_abortSession(9);
            }
        }
        return 1;
    }
    return 0;
}
