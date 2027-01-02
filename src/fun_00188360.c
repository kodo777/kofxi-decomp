#include "symbols.h"

extern unsigned short actor_checkRollCommands(void *a0);

/* actor_checkRollMove 0x188360, 96 bytes */
/* desc: State check that returns the roll move chosen by actor_checkRollCommands unless restrict flags forbid it. */
short actor_checkRollMove(void *arg0)
{
    unsigned short r;
    if (*(unsigned int *)((char *)arg0 + 0x49c) & 0x08000100) {
        return -1;
    }
    r = actor_checkRollCommands(arg0);
    if (r == 0xffff) {
        return -1;
    }
    return r;
}
