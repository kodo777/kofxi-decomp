#include "symbols.h"

/* actor_tickTimer 0x187000, 48 bytes */
void actor_tickTimer(char *p)
{
    if (*(short *)(p + 0x4FE) > 0) {
        *(short *)(p + 0x4FE) = *(short *)(p + 0x4FE) - 1;
    }
    if (*(short *)(p + 0x4FE) <= 0) {
        *(short *)(p + 0x4FE) = 0;
    }
}
