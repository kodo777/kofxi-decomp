#include "symbols.h"

extern unsigned short pad_readButtons(int, int, int);
extern void FUN_002099d0(void (*fn)(void));
extern void net_reconnectPromptInit(void);

/* net_linkDownErrorConfirmLoop 0x3468F0, 64 bytes */
/* desc: Waits for confirm on that error, then moves to the reconnect prompt. */
void net_linkDownErrorConfirmLoop(void)
{
    if (pad_readButtons(3, 0, 0) & 0x2000) {
        FUN_002099d0(net_reconnectPromptInit);
    }
}
