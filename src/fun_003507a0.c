#include "symbols.h"

extern void FUN_0010f948(char *s);
extern void net_startScreenExitSlowFade(void (*fn)(void));
extern char s_405320[];

/* net_roomInfoAwaitReply 0x3507A0 */
/* desc: After the reply to the 0x1150 packet, waits for the reply carrying the room information. */
void net_roomInfoAwaitReply(void)
{
    net_setAwaitReplyNext(FUN_00350850);
}

/* FUN_003507b0 0x3507B0 */
void FUN_003507b0(void)
{
    FUN_0010f948(s_405320);
    net_startScreenExitSlowFade(net_roomInfoAwaitAfterFade);
}
