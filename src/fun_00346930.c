#include "symbols.h"

extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_343FF0[];

/* net_linkLostErrorInit 0x346930, 64 bytes */
/* desc: Shows message 0x49 when the link is lost and switches to the leave confirmation. */
void net_linkLostErrorInit(void)
{
    net_loadMessageFile(0x49);
    task_setOrCreate(D_343FF0, 1);
    FUN_002099d0(net_errorLeaveConfirmLoop);
}
