#include "symbols.h"

extern unsigned short actor_checkHitStunCommands(void *);

/* FUN_001880b0 0x1880B0, 96 bytes */
short FUN_001880b0(void *arg0)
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
