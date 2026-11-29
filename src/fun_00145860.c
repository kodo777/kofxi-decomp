#include "symbols.h"

/* bullet_cmdFlipFacingIfFlag2 0x145860, 48 bytes */
/* desc: Script command that flips the object's facing when the step's first-frame flag is set. */
int bullet_cmdFlipFacingIfFlag2(int a0, unsigned char *p)
{
    if (p[0x438] & 2) {
        actor_turnAround((char *)p);
    }
    return 0;
}
