#include "symbols.h"

/* actor_clearVisibleFlag_2 0x19D0F0, 32 bytes */
/* desc: identical body to actor_clearVisibleFlag: clears byte 0xF7 and sets flag 0x40 in the word at 0x498. */
void actor_clearVisibleFlag_2(char *a)
{
    a[247] = 0;
    *(int *)(a + 1176) |= 0x40;
}
