#include "symbols.h"

/* actor_clearVisibleFlag 0x19C5D0, 32 bytes */
/* desc: Clears byte 0xF7 and sets flag 0x40 in the dirty-flags word at 0x498. */
void actor_clearVisibleFlag(char *a)
{
    a[0xf7] = 0;
    *(int *)(a + 0x498) |= 0x40;
}
