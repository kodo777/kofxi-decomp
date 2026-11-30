#include "symbols.h"

/* actor_takeQueuedMoveF2 0x187F80, 64 bytes */
/* desc: State check that returns and clears the queued move id at 0xf2 unless flag 0x8000000 of 0x494 is set. */
int actor_takeQueuedMoveF2(char *p)
{
    unsigned short old;
    if (!(*(unsigned *)(p + 0x494) & 0x8000000)) {
        old = *(unsigned short *)(p + 0xf2);
        if (old != 0xffff) {
            *(unsigned short *)(p + 0xf2) = 0xffff;
            return (short)old;
        }
    }
    return -1;
}
