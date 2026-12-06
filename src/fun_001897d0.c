#include "symbols.h"

extern void actor_loadVelAccel(int a, int b, int c, int d, int e);

/* actor_loadState2000VelAccel 0x1897D0, 32 bytes */
/* desc: Loads the fixed motion values used by the state 0x2000 entry handlers. */
void actor_loadState2000VelAccel(Actor *a)
{
    actor_loadVelAccel(0x1000, 0, 0xC00, 0xF092, (int)a);
}
