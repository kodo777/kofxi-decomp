#include "symbols.h"

/* actor_clearShake 0x1619B0, 32 bytes */
/* desc: zeroes the counter, amplitudes and offsets of the actor+0x5f8 record that actor_stepShake steps as an alternating offset */
void actor_clearShake(short *p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    *(int *)(p + 4) = 0;
    *(int *)(p + 6) = 0;
}
