#include "symbols.h"
extern void net_startScreenEnter(void (*fn)(void));
extern char net_lobbyMenuDraw[];
extern char net_lobbyMenuLoop[];

/* net_lobbyMenuInit 0x34B3A0, 64 bytes */
/* desc: Restores the cursor, creates the lobby menu draw task and installs net_lobbyMenuLoop. */
void net_lobbyMenuInit(void)
{
    g_1de4378 = g_1dfbe90;
    task_setOrCreate((void (*)(void))net_lobbyMenuDraw, 1);
    net_startScreenEnter((void (*)(void))net_lobbyMenuLoop);
}
