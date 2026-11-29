#include "symbols.h"

extern char s_4053c0[];
extern void FUN_0010f948(char *);

/* net_timeoutAbortExit 0x350D90, 48 bytes */
/* desc: logs a message and aborts the session with reason 9, installed by net_tickTimeout when its limit is reached */
void net_timeoutAbortExit(void)
{
    FUN_0010f948(s_4053c0);
    net_abortSession(9);
}
