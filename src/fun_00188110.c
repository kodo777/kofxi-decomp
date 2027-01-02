#include "symbols.h"

extern unsigned short actor_checkBusyCancelCommands(void *a0);

/* actor_checkBusyCancelMove 0x188110, 96 bytes */
/* desc: State check that returns the roll or shift move chosen by actor_checkBusyCancelCommands unless restrict flags forbid it. */
short actor_checkBusyCancelMove(void *arg0)
{
    unsigned short r;
    if (*(unsigned int *)((char *)arg0 + 0x49c) & 0x08000100) {
        return -1;
    }
    r = actor_checkBusyCancelCommands(arg0);
    if (r == 0xffff) {
        return -1;
    }
    return r;
}
