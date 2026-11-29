#include "symbols.h"

extern int g_1dfbe80;
extern void FUN_002099d0(void (*fn)(void));

/* net_startFightSync 0x351940, 48 bytes */
/* desc: stores the next state, resets the timeout and starts the pre-fight data exchange after loading */
void net_startFightSync(int a0)
{
    g_1dfbe80 = a0;
    net_resetTimeout();
    FUN_002099d0(net_sendWinStreakLoop);
}
