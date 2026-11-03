#include "symbols.h"

extern struct { unsigned short v; char pad[0x246]; } g_9bdb62[]; /* stride 0x248 */

/* FUN_00147c40 0x147C40, 64 bytes */
int FUN_00147c40(int a0, int a1)
{
    g_9bdb62[(*(unsigned int *)(a1 + 0xdc) & 0xc) >> 2].v |= 2;
    return 0;
}
