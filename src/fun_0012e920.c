#include "symbols.h"

/* actor_resetColorEffectIndex 0x12E920, 16 bytes */
/* desc: Zeroes the halfword at offset 0x292 when a color effect is being selected. */
void actor_resetColorEffectIndex(short *arg0)
{
    arg0[329] = 0;
}
