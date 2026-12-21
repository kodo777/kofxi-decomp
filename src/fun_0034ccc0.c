#include "symbols.h"

extern int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void net_startScreenExit(void *);

/* FUN_0034ccc0 0x34CCC0, 80 bytes */
void FUN_0034ccc0(void)
{
    if ((unsigned short)pad_readButtons(3, 2, 0) & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        net_startScreenExit(net_lobbyMenuInit);
    }
}
