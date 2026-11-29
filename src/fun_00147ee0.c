#include "symbols.h"

/* bullet_cmdSetSideSlotBit10 0x147EE0, 48 bytes */
/* desc: Script command that sets flag 0x10 for its side in the per-side slot table through FUN_00173260. */
int bullet_cmdSetSideSlotBit10(int a0, char *p)
{
    FUN_00173260((*(unsigned *)(p + 0xdc) & 0xc) >> 2, 16);
    return 0;
}
