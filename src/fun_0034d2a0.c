#include "symbols.h"

extern unsigned int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void *);
extern void net_setPendingScene(void *, void *);
extern void net_startScreenExit(void *);
extern void FUN_0034cf10(void);
extern void FUN_0034d490(void);

/* FUN_0034d2a0 0x34D2A0, 240 bytes */
void FUN_0034d2a0(void)
{
    unsigned short pad = pad_readButtons(3, 0, 0);

    if (pad & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        net_setPendingScene(net_closeSessionLoop, FUN_0034d490);
        net_startScreenExit(net_gotoPendingScene);
    } else if (pad & 0x200) {
        FUN_0014e3f0(0x125, 0);
        g_1de4370 = (g_1de4370 == 4) ? 0 : g_1de4370 + 1;
        FUN_002099d0(FUN_0034cf10);
    } else if (pad & 0x100) {
        FUN_0014e3f0(0x125, 0);
        g_1de4370 = (g_1de4370 == 0) ? 4 : g_1de4370 - 1;
        FUN_002099d0(FUN_0034cf10);
    }
}
