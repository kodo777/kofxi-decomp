#include "symbols.h"

extern void FUN_002099d0(void *p);

/* FUN_00344c70 0x344C70, 48 bytes */
void FUN_00344c70(void)
{
    g_1dfbe90 = 0;
    FUN_002099d0((void *)net_netcnfRequestEntry);
    net_netcnfRequestEntry();
}
