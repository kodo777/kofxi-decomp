#include "symbols.h"

extern unsigned short pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void (*fn)(void));

/* net_errorLeaveConfirmLoop 0x346970, 80 bytes */
/* desc: Waits for confirm on message 0x49 after an error teardown, then leaves through the disconnect state. */
void net_errorLeaveConfirmLoop(void)
{
    if (pad_readButtons(3, 0, 0) & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        FUN_002099d0(FUN_003464b0);
    }
}
