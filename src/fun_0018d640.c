#include "symbols.h"

/* scene_GamePlayBindPackEntries 0x18D640, 128 bytes */
/* desc: Stores pointers to entries 6 to 10 of pack 5 during gameplay loading. */
int scene_GamePlayBindPackEntries(void)
{
    g_hitReactionTable = file_getPackEntry(5, 6);
    g_9bb850 = file_getPackEntry(5, 7);
    g_9bb848 = file_getPackEntry(5, 8);
    g_9bbbf8 = file_getPackEntry(5, 9);
    g_9bbbf0 = file_getPackEntry(5, 10);
    return 1;
}
