#include "symbols.h"

/* actor_checkDefenderBoxFlag 0x1970D0, 32 bytes */
/* desc: returns -1 when the flag in the current defender's box data is set */
int actor_checkDefenderBoxFlag(void)
{
    int r;
    if (g_9bd0c8->flag != 0) {
        r = -1;
    }
    return r;
}
