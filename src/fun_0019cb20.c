#include "symbols.h"
extern void array_setS16(short *arr, int idx, short val);

/* actor_setPadSlotFlag4Entry 0x19CB20, 80 bytes */
/* desc: Sets pad slot flag 4 for the actor's pad slot and writes entry 18 into its S16 array at 0x28c. */
void actor_setPadSlotFlag4Entry(char *a0)
{
    pad_setSlotFlags((*(unsigned *)(a0 + 0xdc) & 0xc) >> 2, 4);
    array_setS16((short *)(a0 + 652), 0, 18);
}
