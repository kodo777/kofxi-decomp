#include "symbols.h"

extern int g_1de42f8;
extern void FUN_002099d0(void (*fn)(void));

/* net_netcnfNextEntry 0x344D10, 96 bytes */
/* desc: Advances the netcnf entry index, requesting the next entry or moving on to net_netcnfCheckEntries. */
void net_netcnfNextEntry(void)
{
    volatile unsigned short *t = (volatile unsigned short *)&g_1dfbe90;
    int v = *t + 1;
    if (v >= g_1de42f8) {
        FUN_002099d0(net_netcnfCheckEntries);
    } else {
        *t = v;
        FUN_002099d0(net_netcnfRequestEntry);
        net_netcnfRequestEntry();
    }
}
