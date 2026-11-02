#include "symbols.h"

extern unsigned char FUN_00189e50(void);
extern struct { unsigned short v; char pad[0x246]; } g_9bdb62[]; /* stride 0x248 */

/* FUN_0018aea0 0x18AEA0, 80 bytes */
int FUN_0018aea0(int unused, unsigned short arg)
{
    g_9bdb62[FUN_00189e50()].v = arg;
    return 0;
}
