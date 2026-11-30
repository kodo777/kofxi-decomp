#include "symbols.h"

/* actor_isInHitStop 0x166BA0, 32 bytes */
/* desc: Returns whether bit 0x08000000 of the actor's flags at 0x494 is set. */
int actor_isInHitStop(char *p)
{
    return (*(unsigned int *)(p + 1172) & 0x08000000) != 0;
}
