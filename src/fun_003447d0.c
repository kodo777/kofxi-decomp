#include "symbols.h"

/* fun_003447d0 0x3447D0, 112 bytes */
/* desc: Task that draws the two netcnf entry names under the selection screen. */
void net_netcnfNamesTask(void)
{
    FUN_0020a460();
    FUN_0020e310(s_3d4880, s_3d49d0);
    FUN_0020a660(5, 0);
    net_drawTextFitWidth(0x40, 0xC0, g_3d4050);
    net_drawTextFitWidth(0x40, 0x130, g_3d4058);
}
