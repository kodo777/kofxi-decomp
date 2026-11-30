#include "symbols.h"
extern void array_setS16(short *arr, int idx, short val);

/* actor_setPadSlotFlag8Entry 0x19CC40, 80 bytes */
/* desc: Sets pad slot flag 8 for the actor's pad slot and writes entry 20 into its S16 array at 0x28c. */
void actor_setPadSlotFlag8Entry(char *a0)
{
    pad_setSlotFlags((*(unsigned *)(a0 + 0xdc) & 0xc) >> 2, 8);
    array_setS16((short *)(a0 + 652), 0, 20);
}
