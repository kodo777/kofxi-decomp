#include "symbols.h"

extern void aft_requestStop(int a);

/* actor_clearSelStopAfterimage 0x19C720, 80 bytes */
/* desc: Clears the anim script selector byte at +0xF7, sets flag 0x40, requests the AFT afterimage stop and clears the afterimage
 * flag 0x200 at +0x498. */
void actor_clearSelStopAfterimage(char *o)
{
    o[247] = 0;
    *(unsigned *)(o + 1176) |= 0x40;
    aft_requestStop(*(int *)(o + 220));
    *(unsigned *)(o + 1176) &= ~0x200;
}
