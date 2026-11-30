#include "symbols.h"
extern void pool_freeBlockCoalesce(int p);

/* file_freeMesBuffer 0x19ADB0, 64 bytes */
/* desc: frees the loaded message data block if there is one */
void file_freeMesBuffer(void)
{
    G9bd500 *g = &g_9bd500;
    if (g_9bd514 != 0) {
        pool_freeBlockCoalesce(g->p14);
        g->p14 = 0;
    }
}
