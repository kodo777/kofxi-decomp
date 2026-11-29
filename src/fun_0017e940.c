#include "symbols.h"

/* file_freeGamePlayBuffers 0x17E940, 64 bytes */
/* desc: Resets the entry count and frees three allocated buffers during gameplay round teardown. */
void file_freeGamePlayBuffers(void)
{
    g_9bb858 = 0;
    FUN_0018f420(&g_9bb840);
    FUN_0018f420(&g_9bb850);
    FUN_0018f420(&g_9bb848);
}
