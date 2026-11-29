#include "symbols.h"

/* bullet_cmdClearSideSlotBit10 0x147F10, 48 bytes */
/* desc: Script command that clears flag 0x10 for its side in the per-side slot table. */
int bullet_cmdClearSideSlotBit10(int a0, char *p)
{
    pad_clearSlotFlags((*(unsigned *)(p + 0xdc) & 0xc) >> 2, 16);
    return 0;
}
