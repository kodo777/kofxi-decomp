#include "symbols.h"

/* FUN_0030d630 0x30D630, 80 bytes */
void FUN_0030d630(void)
{
    L30d680 *p;
    for (p = g_1d34778; p != 0; p = p->next) {
        p->node->flags &= 0xEFFFFFFF;
        p->node->flags |= 0x20000000;
    }
}
