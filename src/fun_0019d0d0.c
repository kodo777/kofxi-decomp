#include "symbols.h"

/* actor_setVisibleFlag_2 0x19D0D0, 32 bytes */
/* desc: identical body to actor_setVisibleFlag: sets byte 0xF7 to 1 and flag 0x40 in the word at 0x498. */
void actor_setVisibleFlag_2(char *a)
{
    a[247] = 1;
    *(int *)(a + 1176) |= 0x40;
}
