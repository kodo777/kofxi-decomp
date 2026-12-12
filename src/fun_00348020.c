#include "symbols.h"

extern int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void (*)(void));

/* desc: Yes/no loop that either disconnects and leaves or returns to the server selection list. */
void net_serverSelectQuitConfirmLoop(void)
{
    unsigned int s = pad_readButtons(3, 0, 0) & 0xFFFF;
    if (s & 0xA0) {
        FUN_0014e3f0(0x125, 0);
        g_1de4378 = (g_1de4378 != 0) ^ 1;
    }
    if (s & 0x2000) {
        if (g_1de4378 == 0) {
            FUN_0014e3f0(0x126, 0);
            scene_setCurrentAndNext((int)net_closeSessionLoop, (SceneFn)net_shutdownTask);
        } else {
            FUN_0014e3f0(0x13E, 0);
            FUN_002099d0(net_serverSelectReturn);
        }
    }
}
