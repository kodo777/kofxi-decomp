#include "symbols.h"

extern unsigned int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void *);
extern void net_startScreenExit(void *);
extern void FUN_0034c8c0(void);
extern unsigned short g_1dfbe92;

/* FUN_0034ca50 0x34CA50, 224 bytes */
void FUN_0034ca50(void)
{
    int s = g_1dfbe92;
    unsigned short pad = pad_readButtons(3, 2, 0);

    if (pad & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        net_startScreenExit(net_lobbyMenuInit);
        g_1de4378 = 1;
    } else if (pad & 0x200) {
        FUN_0014e3f0(0x125, 0);
        g_1dfbe92 = (s == 2) ? 0 : s + 1;
        FUN_002099d0(FUN_0034c8c0);
    } else if (pad & 0x100) {
        FUN_0014e3f0(0x125, 0);
        g_1dfbe92 = (s == 0) ? 2 : s - 1;
        FUN_002099d0(FUN_0034c8c0);
    }
}
