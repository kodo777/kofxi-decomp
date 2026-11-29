#include "symbols.h"

/* stage_stopCameraAnim 0x30D680, 64 bytes */
/* desc: Sets the animation-stopped flag on each node in the stage camera list. */
void stage_stopCameraAnim(void)
{
    L30d680 *p;
    for (p = g_1d34778; p != 0; p = p->next) {
        p->node->flags |= 0x10000000;
    }
}
