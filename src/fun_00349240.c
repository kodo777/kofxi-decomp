#include "symbols.h"

extern int g_1dfbe88;
extern void net_startScreenEnter(void (*fn)(void));

/* net_listMenuReturnInit 0x349240, 64 bytes */
/* desc: Re-enters the list menu with the cursor on the previously chosen list. */
void net_listMenuReturnInit(void)
{
    g_1de4378 = g_1dfbe88;
    task_setOrCreate(net_listMenuDraw, 1);
    net_startScreenEnter(net_listMenuLoop);
}
