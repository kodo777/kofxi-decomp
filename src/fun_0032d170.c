#include "symbols.h"

/* FUN_0032d170 0x32D170, 96 bytes */
int FUN_0032d170(void)
{
    g_1dcf368 = FUN_0032cf90(g_3d1820 + g_settings.opt0 * 20, 0x400000);
    file_setPackSlot(5, g_1dcf368);
    return 1;
}
