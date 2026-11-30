#include "symbols.h"
extern void array_setS16(short *arr, int idx, short val);

/* actor_setPadSlotFlag2Entry 0x19CBB0, 80 bytes */
/* desc: Sets pad slot flag 2 for the actor's pad slot and writes entry 19 into its S16 array at 0x28c. */
void actor_setPadSlotFlag2Entry(char *a0)
{
    pad_setSlotFlags((*(unsigned *)(a0 + 0xdc) & 0xc) >> 2, 2);
    array_setS16((short *)(a0 + 652), 0, 19);
}
