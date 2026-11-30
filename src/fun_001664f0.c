#include "symbols.h"

extern int actor_isCmdSlotWaiting(void *p, int n);

/* fun_001664f0 0x1664F0, 112 bytes */
/* desc: Checks both stored command slots and returns bits saying whether each occupied one is still waiting or ready. */
int actor_pollCmdSlots(unsigned char *p)
{
    int r = 0;
    if (p[0x3c3] != 0) {
        if (actor_isCmdSlotWaiting(p, 0) != 0) {
            r |= 1;
        } else {
            r |= 2;
        }
    }
    if (p[0x3df] != 0) {
        if (actor_isCmdSlotWaiting(p, 1) != 0) {
            r |= 4;
        } else {
            r |= 8;
        }
    }
    return r;
}
