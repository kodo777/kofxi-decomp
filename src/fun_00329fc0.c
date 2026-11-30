#include "symbols.h"

extern char s_3d16b8[];
extern void debug_nameStub(char *s);

/* scene_HowToRelease 0x329FC0, 48 bytes */
/* desc: Resets the task pool and frees what the how-to scene loaded. */
void scene_HowToRelease(void)
{
    task_initPool();
    debug_nameStub(s_3d16b8);
    file_freeExtraBlocks();
}
