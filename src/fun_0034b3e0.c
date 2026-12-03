#include "symbols.h"
extern void net_startScreenEnter(void (*fn)(void));
extern void net_lobbyMenuDraw(void);
extern void net_lobbyMenuLoop(void);

/* net_lobbyMenuInitTop 0x34B3E0, 64 bytes */
/* desc: Like net_lobbyMenuInit but resets the cursor to 0 first. */
void net_lobbyMenuInitTop(void)
{
    g_1de4378 = 0;
    task_setOrCreate(net_lobbyMenuDraw, 1);
    net_startScreenEnter(net_lobbyMenuLoop);
}
