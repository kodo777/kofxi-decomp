#include "symbols.h"

void FUN_00273a80(void);
void FUN_002099d0(SceneFn fn);
void FUN_00347280(int);

/* net_authShutdownExit 0x3125A0, 48 bytes */
/* desc: Shuts down the authentication library and moves on to the following state. */
void net_authShutdownExit(void)
{
    FUN_00273a80();
    FUN_002099d0(FUN_00347280);
}
