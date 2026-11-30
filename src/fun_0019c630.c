#include "symbols.h"

/* actor_setVisibleFlag 0x19C630, 32 bytes */
/* desc: Sets byte 0xF7 to 1 and sets flag 0x40 in the dirty-flags word at 0x498. */
void actor_setVisibleFlag(char *a)
{
    a[0xf7] = 1;
    *(int *)(a + 0x498) |= 0x40;
}
