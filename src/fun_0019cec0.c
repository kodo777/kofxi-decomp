#include "symbols.h"

/* actor_setFlag49cBit4000000 0x19CEC0, 32 bytes */
/* desc: ORs 0x04000000 into the actor word at 0x49C. */
void actor_setFlag49cBit4000000(int *a)
{
    a[0x49c / 4] |= 0x04000000;
}
