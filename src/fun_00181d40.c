#include "symbols.h"

/* actor_branchCondFlag498Bit20 0x181D40, 16 bytes */
/* desc: Branch condition that tests bit 0x20 of the actor's flags at 0x498. */
int actor_branchCondFlag498Bit20(char *p)
{
    return (*(unsigned int *)(p + 1176) & 0x20) != 0;
}
