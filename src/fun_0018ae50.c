#include "symbols.h"

extern unsigned char FUN_00189e50(void);
extern struct { unsigned short v; char pad[0x246]; } g_9bdb62[]; /* stride 0x248 */

/* FUN_0018ae50 0x18AE50, 80 bytes */
unsigned short FUN_0018ae50(void)
{
    return g_9bdb62[FUN_00189e50()].v;
}
