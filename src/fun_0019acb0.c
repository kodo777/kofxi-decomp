#include "symbols.h"
extern void debug_nameStub(char *s);
extern void pool_freeBlockCoalesce(int p);

/* file_releaseMesData 0x19ACB0, 256 bytes */
/* desc: Frees the message font and message data blocks and releases the slots. */
void file_releaseMesData(void)
{
    int *p;
    slots32_release();
    gfx_stopTextureLoadStub();
    p = (int *)&g_9bd500;
    if (g_9bd50c != 0) {
        pool_freeBlockCoalesce(p[3]);
        p[3] = 0;
    }
    if (g_9bd530 != 0) {
        debug_nameStub((char *)&g_9bd530);
        pool_freeBlockCoalesce(g_9bd530);
        g_9bd530 = 0;
        g_9bd534 = 0;
    }
    if (g_9bd520 != 0) {
        pool_freeBlockCoalesce(g_9bd520);
        g_9bd520 = 0;
    }
    if (g_9bd4d8 != 0) {
        pool_freeBlockCoalesce(g_9bd4d8);
        g_9bd4d8 = 0;
    }
    if (g_9bd4e0 != 0) {
        pool_freeBlockCoalesce(g_9bd4e0);
        g_9bd4e0 = 0;
    }
    if (g_9bd4e8 != 0) {
        pool_freeBlockCoalesce(g_9bd4e8);
        g_9bd4e8 = 0;
    }
}
