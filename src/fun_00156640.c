#include "symbols.h"

extern int actor_isAnimEnd(unsigned short *p);

/* fx_scriptWaitAnimEnd 0x156640, 80 bytes */
/* desc: Effect script step that keeps running until the actor's animation ends, unless blocking state flags are set. */
int fx_scriptWaitAnimEnd(int unused, char *p)
{
    if (*(int *)(p + 0x270) & 0x49200) {
        return 0x80;
    }
    if (actor_isAnimEnd((unsigned short *)(p + 0x268)) != 0) {
        return 1;
    }
    return 0x80;
}
