#include "symbols.h"

extern char s_365bb0[];
extern int g_9bcf30;
extern void FUN_0019f300(char *s);
extern void file_freeLoadSlots(void);

/* scene_Id30ARelease 0x193D10, 80 bytes */
/* desc: Resets the task pool and frees what scene 0x30A loaded. */
void scene_Id30ARelease(void)
{
    task_initPool();
    FUN_0019f300(s_365bb0);
    FUN_00322a70();
    file_freeLoadSlots();
    FUN_0018f420(&g_9bcf30);
}
