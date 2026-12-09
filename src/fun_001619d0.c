#include "symbols.h"

/* actor_startShake 0x1619D0, 112 bytes */
/* desc: Starts the actor+0x5f8 shake record with a 20-frame counter and amplitude -1 or -2 by mode and clears its offsets (the
 * counterpart of actor_clearShake). */
void actor_startShake(short *p, int mode)
{
    switch (mode) {
    case 0:
        p[0] = 20;
        p[1] = -1;
        p[2] = 0;
        break;
    case 1:
        p[0] = 20;
        p[1] = -1;
        p[2] = 0;
        break;
    case 2:
        p[0] = 20;
        p[1] = -2;
        p[2] = 0;
        break;
    }
    *(int *)(p + 4) = 0;
    *(int *)(p + 6) = 0;
}
