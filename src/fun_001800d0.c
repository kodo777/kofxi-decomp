#include "symbols.h"

/* actor_markType2Contact 0x1800D0, 32 bytes */
/* desc: Sets the flags494 bits that mark a successful type 2 contact on the attacking actor. */
void actor_markType2Contact(int *p)
{
    p[0x494 / 4] |= 0x01800000;
}
