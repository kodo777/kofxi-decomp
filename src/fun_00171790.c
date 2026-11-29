#include "symbols.h"

extern char s_3635c0[];
void FUN_0019f300(char *s);

/* scene_CntDemoBRelease 0x171790, 48 bytes */
/* desc: release step run when leaving scene_CntDemoB */
void scene_CntDemoBRelease(void)
{
    task_initPool();
    FUN_0019f300(s_3635c0);
    FUN_00322a70();
}
