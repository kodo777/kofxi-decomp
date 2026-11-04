#include "symbols.h"
extern void pool_freeBlockCoalesce(int p);

/* FUN_0019adb0 0x19ADB0, 64 bytes */
void FUN_0019adb0(void)
{
    G9bd500 *g = &g_9bd500;
    if (g_9bd514 != 0) {
        pool_freeBlockCoalesce(g->p14);
        g->p14 = 0;
    }
}
