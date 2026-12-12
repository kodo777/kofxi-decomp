#include "symbols.h"

extern unsigned short pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0();
extern unsigned short g_1dfbe96;

/* net_listDeleteConfirmLoop 0x34A1C0, 224 bytes */
/* desc: Yes/no confirmation that deletes the selected list entry or returns to its edit popup. */
void net_listDeleteConfirmLoop(void)
{
    unsigned int s = pad_readButtons(3, 0, 0);
    if (s & 0xA0) {
        FUN_0014e3f0(0x125, 0);
        g_1de4378 = (g_1de4378 != 0) ^ 1;
    }
    if (s & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        if (g_1de4378 == 0) {
            net_clearRecentListEntry();
            g_1de4378 = g_1dfbe96 % 20;
            FUN_002099d0(FUN_00349970, g_1dfbe96);
        } else {
            g_1de4378 = g_1dfbe96;
            FUN_002099d0(net_listEditInit);
        }
    }
}
