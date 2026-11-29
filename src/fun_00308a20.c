#include "symbols.h"

extern void *FUN_00127120(void *d, const void *s, int n);

/* fun_00308a20 0x308A20, 96 bytes */
/* desc: Copies each texture record's 64 KB image into the buffer of its slot. */
void stage_copyTextureImages(void)
{
    N308a20 *n = g_1d347b4;
    while (n != 0) {
        FUN_00127120(n->obj->data, (void *)g_1d33b20[n->obj->idx], 0x10000);
        n = n->next;
    }
}
