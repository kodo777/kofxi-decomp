#include "symbols.h"

extern unsigned int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void *);
extern void net_startScreenExit(void *);
extern void FUN_0034c2c0(void);
extern unsigned short g_1dfbe92;

/* FUN_0034c4e0 0x34C4E0, 240 bytes */
void FUN_0034c4e0(void)
{
    int s = g_1dfbe92;
    unsigned short pad = pad_readButtons(3, 2, 0);

    if (pad & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        net_startScreenExit(net_lobbyMenuInit);
        g_1de4378 = g_1dfbe90;
    } else if (pad & 0x200) {
        FUN_0014e3f0(0x125, 0);
        g_1dfbe92 = (s < 4) ? s + 1 : 0;
        FUN_002099d0(FUN_0034c2c0);
    } else if (pad & 0x100) {
        FUN_0014e3f0(0x125, 0);
        g_1dfbe92 = (s != 0) ? s - 1 : 4;
        FUN_002099d0(FUN_0034c2c0);
    }
}
