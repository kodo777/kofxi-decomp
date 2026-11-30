#include "symbols.h"

/* stage_loadModelData 0x1537D0, 96 bytes */
/* desc: Loads and decompresses the BG_BIN stage file for stage ids 9 and up (numbered id - 8) and parses it as model data. */
int stage_loadModelData(void)
{
    char buf[32];
    FUN_001297c8(buf, s_3dd130, g_stageId - 8);
    g_1d31e50 = heap_allocFirstFit64(0x380000);
    file_loadCompressedDataSync(buf, g_1d31e50, 0x380000);
    stage_parseModelData();
    return 1;
}
