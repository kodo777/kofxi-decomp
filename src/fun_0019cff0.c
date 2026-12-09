#include "symbols.h"

/* actor_clearVisibleFlag_4 0x19CFF0, 32 bytes */
/* desc: identical body to actor_clearVisibleFlag: clears byte 0xF7 and sets flag 0x40 in the word at 0x498. */
void actor_clearVisibleFlag_4(char *a)
{
    a[0xf7] = 0;
    *(int *)(a + 0x498) |= 0x40;
}
