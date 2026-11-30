#include "symbols.h"

extern void FUN_002099d0(void *p);

/* net_netcnfRequestEntryInit 0x344C70, 48 bytes */
/* desc: Resets the entry index to 0 and installs net_netcnfRequestEntry as the next state. */
void net_netcnfRequestEntryInit(void)
{
    g_1dfbe90 = 0;
    FUN_002099d0((void *)net_netcnfRequestEntry);
    net_netcnfRequestEntry();
}
