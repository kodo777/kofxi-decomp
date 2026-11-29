#include "symbols.h"

/* stage_playCameraAnimOnce 0x30D630, 80 bytes */
/* desc: Clears the stopped flag and sets the one-shot flag on the animation of each node in the stage camera list. */
void stage_playCameraAnimOnce(void)
{
    L30d680 *p;
    for (p = g_1d34778; p != 0; p = p->next) {
        p->node->flags &= 0xEFFFFFFF;
        p->node->flags |= 0x20000000;
    }
}
