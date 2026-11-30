#include "symbols.h"

/* FUN_001537d0 0x1537D0, 96 bytes */
int FUN_001537d0(void)
{
    char buf[32];
    FUN_001297c8(buf, s_3dd130, g_stageId - 8);
    g_1d31e50 = heap_allocFirstFit64(0x380000);
    file_loadCompressedDataSync(buf, g_1d31e50, 0x380000);
    stage_parseModelData();
    return 1;
}
