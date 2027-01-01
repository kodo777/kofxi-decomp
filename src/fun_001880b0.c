#include "symbols.h"

extern unsigned short actor_checkHitStunCommands(void *);

/* actor_checkHitStunMove 0x1880B0, 96 bytes */
/* desc: State check that returns the recovery or shift move chosen by actor_checkHitStunCommands unless restrict flags forbid it. */
short actor_checkHitStunMove(void *arg0)
{
    unsigned short r;
    if (*(unsigned int *)((char *)arg0 + 0x49c) & 0x08000100) {
        return -1;
    }
    r = actor_checkHitStunCommands(arg0);
    if (r == 0xffff) {
        return -1;
    }
    return r;
}
