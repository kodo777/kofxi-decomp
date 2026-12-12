#include "symbols.h"

extern int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void (*fn)(void));

/* fun_0034b0d0 0x34B0D0, 80 bytes */
/* desc: Waits for confirm after the category request is refused (reply 0x3131), then sends the request flow again. */
void net_categoryEnterFailConfirmLoop(void)
{
    if (pad_readButtons(3, 0, 0x2000)) {
        FUN_0014e3f0(0x126, 0);
        FUN_002099d0(FUN_00348740);
    }
}
