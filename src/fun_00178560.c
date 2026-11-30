#include "symbols.h"

/* result_getExitScriptPos 0x178560, 96 bytes */
/* desc: Returns the saved script position once the skip flag is set or the vtrans list is exhausted. */
int result_getExitScriptPos(void)
{
    if (g_9ba798 != 0) {
        return g_9ba7a0;
    }
    return (g_9ba7b0[g_3637f8 * 2 + 1] == -1) ? g_9ba7a0 : 0;
}
