#include "symbols.h"

/* scene_GamePlayLoadCommonPack 0x32D170, 96 bytes */
/* desc: Loads the compressed common pack chosen by the first settings option and installs it in pack slot 5. */
int scene_GamePlayLoadCommonPack(void)
{
    g_1dcf368 = file_loadCompressedToNewBlock(g_3d1820 + g_settings.opt0 * 20, 0x400000);
    file_setPackSlot(5, g_1dcf368);
    return 1;
}
