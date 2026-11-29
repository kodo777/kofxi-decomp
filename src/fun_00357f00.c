#include "symbols.h"

#pragma push
#pragma opt_propagation off

/* unlock_queueAllRemaining 0x357F00, 48 bytes */
/* desc: adds every not-yet-unlocked flag in the low 14 bits to the pending unlock mask */
void unlock_queueAllRemaining(void)
{
    unsigned short m = 0x3FFF;
    unsigned short v = m ^ g_9bec80;
    g_9e9718 |= v & 0x3FFF;
}

#pragma pop
