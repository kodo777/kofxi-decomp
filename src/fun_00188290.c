#include "symbols.h"

extern unsigned short actor_checkShiftCommands(void *a0);

/* actor_checkShiftMove 0x188290, 96 bytes */
/* desc: State check that returns the character shift move chosen by actor_checkShiftCommands unless restrict flags forbid it. */
short actor_checkShiftMove(void *arg0)
{
    unsigned short r;
    if (*(unsigned int *)((char *)arg0 + 0x49c) & 0x08000100) {
        return -1;
    }
    r = actor_checkShiftCommands(arg0);
    if (r == 0xffff) {
        return -1;
    }
    return r;
}
