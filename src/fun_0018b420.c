#include "symbols.h"

extern struct { short v; char pad[0x246]; } g_9bdb7e[]; /* 0x9BDB7E, stride 0x248 */

/* side_isMemberFieldNonPositive 0x18B420, 64 bytes */
int side_isMemberFieldNonPositive(unsigned a)
{
    return g_9bdb7e[(a & 0xC) >> 2].v <= 0;
}
