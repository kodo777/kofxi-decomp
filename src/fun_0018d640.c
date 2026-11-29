#include "symbols.h"

/* scene_GamePlayBindPackEntries 0x18D640, 128 bytes */
/* desc: Stores pointers to entries 6 to 10 of pack 5 during gameplay loading. */
int scene_GamePlayBindPackEntries(void)
{
    g_9bb840 = FUN_0032c8b0(5, 6);
    g_9bb850 = FUN_0032c8b0(5, 7);
    g_9bb848 = FUN_0032c8b0(5, 8);
    g_9bbbf8 = FUN_0032c8b0(5, 9);
    g_9bbbf0 = FUN_0032c8b0(5, 10);
    return 1;
}
