#include "symbols.h"

extern char s_360d70[];
extern char g_9b4108[], g_9b4110[], g_9b4114[], g_9b4118[], g_9b411c[], g_9b4120[];
void debug_nameStub(char *s);

/* scene_WinQuoteRelease 0x15E550, 128 bytes */
/* desc: Frees the blocks, message data and buffers loaded by the win quote scene. */
void scene_WinQuoteRelease(void)
{
    debug_nameStub(s_360d70);
    file_freeExtraBlocks();
    file_releaseMesData();
    file_freeMesBuffer();
    heap_freeAndClear((int *)g_9b4108);
    heap_freeAndClear((int *)g_9b4110);
    heap_freeAndClear((int *)g_9b4114);
    heap_freeAndClear((int *)g_9b4118);
    heap_freeAndClear((int *)g_9b411c);
    heap_freeAndClear((int *)g_9b4120);
}
