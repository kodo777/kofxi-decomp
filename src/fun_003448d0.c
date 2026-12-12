#include "symbols.h"

extern unsigned short pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void (*fn)(void));
extern void net_netcnfLoadInit(int);

/* net_netcnfPromptLoop 0x3448D0, 192 bytes */
/* desc: Handles the yes/no choice: yes starts reading the memory-card network config, no returns to the preceding menu. */
void net_netcnfPromptLoop(void)
{
    int s = pad_readButtons(3, 0, 0) & 0xFFFF;
    if (s & 0xA0) {
        FUN_0014e3f0(0x125, 0);
        g_1de4378 = (g_1de4378 != 0) ^ 1;
    }
    if (s & 0x2000) {
        if (g_1de4378 == 0) {
            FUN_0014e3f0(0x126, 0);
            scene_setCurrentAndNext((int)net_checkMemoryCard, net_netcnfLoadInit);
        } else {
            FUN_0014e3f0(0x13E, 0);
            FUN_002099d0(net_bootMenuReturnInit);
        }
    }
}
