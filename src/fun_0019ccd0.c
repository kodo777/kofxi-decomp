#include "symbols.h"

/* actor_clearBytes2D4And2FC 0x19CCD0, 16 bytes */
/* desc: Clears the actor bytes at 0x2D4 and 0x2FC. */
void actor_clearBytes2D4And2FC(char *p)
{
    p[0x2D4] = 0;
    p[0x2FC] = 0;
}
