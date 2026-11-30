#include "symbols.h"

extern char s_3635c0[];
void debug_nameStub(char *s);

/* scene_CntDemoBRelease 0x171790, 48 bytes */
/* desc: release step run when leaving scene_CntDemoB */
void scene_CntDemoBRelease(void)
{
    task_initPool();
    debug_nameStub(s_3635c0);
    file_freeExtraBlocks();
}
