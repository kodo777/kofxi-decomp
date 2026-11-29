#include "symbols.h"

/* actor_clearShake 0x1619B0, 32 bytes */
void actor_clearShake(short *p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    *(int *)(p + 4) = 0;
    *(int *)(p + 6) = 0;
}
