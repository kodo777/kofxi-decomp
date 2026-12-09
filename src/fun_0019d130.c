#include "symbols.h"

/* actor_setFlag49cBit4000000_2 0x19D130, 32 bytes */
/* desc: identical body to actor_setFlag49cBit4000000: ORs 0x04000000 into the actor word at 0x49C. */
void actor_setFlag49cBit4000000_2(char *a)
{
    *(int *)(a + 0x49C) |= 0x04000000;
}
