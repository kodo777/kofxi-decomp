#include "symbols.h"
extern void debug_nameStub(char *s);

/* stage_releaseResources 0x153870, 192 bytes */
/* desc: Frees the stage's pack slot, resource group and model data block and clears the related pointers. */
void stage_releaseResources(void)
{
    unsigned int i;
    int *p;

    file_freePackSlot(4);
    p = g_92ef90;
    i = 0;
    do {
        i += 1;
        *p = 0;
        p += 1;
    } while (i < 4);
    g_92ef68 = 0;
    g_92ef60 = 0;
    g_92ef70 = 0;
    g_92ef88 = 0;
    g_92ef80 = 0;
    g_92ef78 = 0;
    file_freeResGroup(2);
    debug_nameStub(s_35e7b8);
    debug_nameStub(s_35e7c0);
    if (g_1d31e50 != 0) {
        pool_freeBlockCoalesce(g_1d31e50);
    }
    g_1d31e50 = 0;
    stage_clearModelBufferPtr();
}
