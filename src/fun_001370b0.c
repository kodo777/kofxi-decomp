#include "symbols.h"

extern void FUN_0019f300(char *s);
extern void file_freeLoadSlots(void);

/* fun_001370b0 0x1370B0, 128 bytes */
/* desc: releases tasks, slots, assets and leader select globals before leaving */
void scene_LeaderSelectRelease(void)
{
    task_initPool();
    slots_releaseAll();
    slots_resetGlobals();
    FUN_0019f300(s_35d838);
    file_freePackSlot(2);
    g_415930 = 0;
    g_415934 = 0;
    g_415938 = 0;
    g_41593c = 0;
    g_415940 = 0;
    g_415944 = 0;
    g_415948 = 0;
    file_freeLoadSlots();
}
