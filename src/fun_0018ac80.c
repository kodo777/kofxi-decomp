#include "symbols.h"

/* actor_isAirborneAboveHeight 0x18AC80, 80 bytes */
/* desc: Tests state flags, a negative field at 0x1C and a height of at least 0x220. */
int actor_isAirborneAboveHeight(Actor *p)
{
    if ((*(unsigned *)(((char *)p) + 0x498) & 0x2000) && (*(unsigned *)(((char *)p) + 0x490) & 0x2000)
        && p->i01c < 0 && p->s002 >= 0x220) {
        return 1;
    }
    return 0;
}
