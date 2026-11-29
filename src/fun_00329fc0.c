#include "symbols.h"

extern char s_3d16b8[];
extern void FUN_0019f300(char *s);

/* scene_HowToRelease 0x329FC0, 48 bytes */
/* desc: Resets the task pool and frees what the how-to scene loaded. */
void scene_HowToRelease(void)
{
    task_initPool();
    FUN_0019f300(s_3d16b8);
    FUN_00322a70();
}
