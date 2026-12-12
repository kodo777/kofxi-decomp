#include "symbols.h"

extern unsigned short pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void *);
extern unsigned short g_1dfbe96;

/* desc: Yes/no confirmation that adds the selected recent entry to a registered list. */
void net_recentAddConfirmLoop(void)
{
    unsigned int s = pad_readButtons(3, 0, 0);
    if (s & 0xA0) {
        FUN_0014e3f0(0x125, 0);
        g_1de4378 = (g_1de4378 != 0) ^ 1;
    }
    if (s & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        if (g_1de4378 == 0) {
            net_recentAddToList();
        }
        g_1de4378 = g_1dfbe96;
        FUN_002099d0(net_recentListSelectInit);
    }
}
