#include "symbols.h"

/* actor_clearMoveVector 0x160FD0, 16 bytes */
/* desc: Zeroes the 140-byte movement-vector work during common actor setup. */
void actor_clearMoveVector(void *p)
{
    mem_setBytes(p, 0, 140);
}
