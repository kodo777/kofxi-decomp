#include "symbols.h"

extern int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void *);
extern char s_3465e0[];

/* net_categoryQuitConfirmLoop 0x34B170, 192 bytes */
/* desc: Yes/no loop that either disconnects and goes back to the first server or returns to the category list. */
void net_categoryQuitConfirmLoop(void)
{
    int pad = pad_readButtons(3, 0, 0) & 0xFFFF;
    if (pad & 0xA0) {
        FUN_0014e3f0(0x125, 0);
        g_1de4378 = (g_1de4378 != 0) ^ 1;
    }
    if (pad & 0x2000) {
        if (g_1de4378 == 0) {
            FUN_0014e3f0(0x126, 0);
            scene_setCurrentAndNext((int)net_closeSessionLoop, (SceneFn)s_3465e0);
        } else {
            FUN_0014e3f0(0x13E, 0);
            FUN_002099d0(net_categorySelectInit);
        }
    }
}
