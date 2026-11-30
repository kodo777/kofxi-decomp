#include "symbols.h"

extern char s_365bb0[];
extern int g_9bcf30;
extern void debug_nameStub(char *s);
extern void file_freeLoadSlots(void);

/* scene_Id30ARelease 0x193D10, 80 bytes */
/* desc: Resets the task pool and frees what scene 0x30A loaded. */
void scene_Id30ARelease(void)
{
    task_initPool();
    debug_nameStub(s_365bb0);
    file_freeExtraBlocks();
    file_freeLoadSlots();
    heap_freeAndClear(&g_9bcf30);
}
