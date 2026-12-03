#include "symbols.h"

extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_343FF0[];

/* net_roomUnavailableInit 0x34F5A0, 64 bytes */
/* desc: Shows message 0x48 when the selected room has its status byte set, then waits for confirm and reloads the room list. */
void net_roomUnavailableInit(void)
{
    g_9bd9c0 = 0;
    net_loadMessageFile(0x48);
    task_setOrCreate(D_343FF0, 1);
    FUN_002099d0(net_searchResultConfirmLoop);
}
