#include "symbols.h"

extern void FUN_0019f300(char *s);
extern void FUN_0032c8e0(int);
extern void FUN_0018f5a0(void);

/* fun_001370b0 0x1370B0, 128 bytes */
void FUN_001370b0(void)
{
    task_initPool();
    slots_releaseAll();
    slots_resetGlobals();
    FUN_0019f300(s_35d838);
    FUN_0032c8e0(2);
    g_415930 = 0;
    g_415934 = 0;
    g_415938 = 0;
    g_41593c = 0;
    g_415940 = 0;
    g_415944 = 0;
    g_415948 = 0;
    FUN_0018f5a0();
}
