#include "symbols.h"

/* file_freeGamePlayBuffers 0x17E940, 64 bytes */
/* desc: Resets the entry count and frees three allocated buffers during gameplay round teardown. */
void file_freeGamePlayBuffers(void)
{
    g_9bb858 = 0;
    heap_freeAndClear(&g_hitReactionTable);
    heap_freeAndClear(&g_9bb850);
    heap_freeAndClear(&g_9bb848);
}
