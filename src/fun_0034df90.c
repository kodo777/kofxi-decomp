#include "symbols.h"
extern void FUN_0034d4d0(int);
extern int g_1ddfe50;

/* net_resultAwaitSecondReply 0x34DF90, 128 bytes (incl. callback FUN_0034dfa0) */
/* desc: After the reply to the 0x1160 packet, waits for one more reply before continuing. */
void net_resultAwaitSecondReply(void)
{
    net_setAwaitReplyNext((void *)FUN_0034dfa0);
}

void FUN_0034dfa0(void)
{
    g_9e9478 = 0x1000000;
    if (g_1ddfe50 == 2) {
        scene_setCurrentAndNext((int)net_closeSessionLoop, FUN_0034d4d0);
    } else {
        scene_setCurrentAndNext((int)net_closeSessionLoop, scene_WinQuote_B);
    }
}
