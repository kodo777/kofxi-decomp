#include "symbols.h"

extern char s_360d70[];
extern char g_9b4108[], g_9b4110[], g_9b4114[], g_9b4118[], g_9b411c[], g_9b4120[];
void debug_nameStub(char *s);

/* FUN_0015e550 0x15E550, 128 bytes */
void FUN_0015e550(void)
{
    debug_nameStub(s_360d70);
    file_freeExtraBlocks();
    file_releaseMesData();
    FUN_0019adb0();
    FUN_0018f420((int *)g_9b4108);
    FUN_0018f420((int *)g_9b4110);
    FUN_0018f420((int *)g_9b4114);
    FUN_0018f420((int *)g_9b4118);
    FUN_0018f420((int *)g_9b411c);
    FUN_0018f420((int *)g_9b4120);
}
