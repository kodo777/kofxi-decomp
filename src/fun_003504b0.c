#include "symbols.h"
extern void FUN_002099d0(void (*fn)(void));
extern unsigned short g_1dfbe96;

/* net_matchWaitInit 0x3504b0, 64 bytes */
/* desc: Sets the 1200-frame timeout and enters the opponent wait loop. */
void net_matchWaitInit(void)
{
    net_destroyPromptTasks();
    g_1dfbe96 = 1200;
    FUN_002099d0(net_matchWaitLoop);
}
