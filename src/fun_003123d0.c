#include "symbols.h"
extern void FUN_002099d0(void (*fn)(void));

/* net_authStart 0x3123D0, 64 bytes */
/* desc: Loads the first screen, creates its display task and switches to the authentication init state. */
void net_authStart(void)
{
    net_loadDnasMessageData(1);
    task_setOrCreate(net_authScreenTask, 1);
    FUN_002099d0(net_authBootInit);
}
