#include "symbols.h"

extern unsigned short actor_checkRollCommands(void *a0);

/* FUN_00188360 0x188360, 96 bytes */
short FUN_00188360(void *arg0)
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
