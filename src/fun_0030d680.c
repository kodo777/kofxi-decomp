#include "symbols.h"

/* FUN_0030d680 0x30D680, 64 bytes */
void FUN_0030d680(void)
{
    L30d680 *p;
    for (p = g_1d34778; p != 0; p = p->next) {
        p->node->flags |= 0x10000000;
    }
}
