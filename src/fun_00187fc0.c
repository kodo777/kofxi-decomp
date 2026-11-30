#include "symbols.h"

/* actor_takeQueuedMoveF4 0x187FC0, 64 bytes */
/* desc: State check that returns and clears the queued move id at 0xf4 unless flag 0x8000000 of 0x494 is set. */
int actor_takeQueuedMoveF4(char *p)
{
    unsigned short old;
    if (!(*(unsigned *)(p + 0x494) & 0x8000000)) {
        old = *(unsigned short *)(p + 0xf4);
        if (old != 0xffff) {
            *(unsigned short *)(p + 0xf4) = 0xffff;
            return (short)old;
        }
    }
    return -1;
}
