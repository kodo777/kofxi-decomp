#include "symbols.h"

/* fun_00343180 0x343180, 80 bytes */
/* desc: Returns 1 if the interface id is valid and its state is no longer 4. */
int net_isLinkLost(void)
{
    if (g_1ddfe25 != 0xFF) {
        if (FUN_00221a58(g_3d40a8) != 4) {
            return 1;
        }
    }
    return 0;
}
