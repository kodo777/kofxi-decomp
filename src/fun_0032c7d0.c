#include "symbols.h"

/* file_resetSceneResources 0x32C7D0, 192 bytes */
/* desc: Clears loaded resource pointers, character resources, load buffers and resource groups. */
void file_resetSceneResources(void)
{
    g_1dcf380 = 0;
    g_1dcf384 = 0;
    g_1dcf388 = 0;
    g_1dcf38c = 0;
    g_1dcf390 = 0;
    g_1dcf394 = 0;
    g_hitReactionTable = 0;
    g_9bb850 = 0;
    g_9bb848 = 0;
    g_9bbbf8 = 0;
    g_9bbbf0 = 0;
    g_9bbc00 = 0;
    g_411d10 = 0;
    charRes_resetAll();
    g_9bd4d8 = 0;
    g_9bd4e0 = 0;
    g_415d28 = 0;
    file_clearCharaCache();
    file_clearLoadBuffers();
    file_clearResGroup(0);
    file_clearResGroup(1);
    file_clearResGroup(2);
}
