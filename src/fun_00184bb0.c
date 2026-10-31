#include "symbols.h"

/* obj_clearFlagHandlers 0x184BB0, 144 bytes */
void obj_clearFlagHandlers(int *obj, unsigned flags)
{
    int i;
    obj[0xf8 / 4] &= ~flags;
    for (i = 0; i < 32; i++) {
        if (flags & (1 << i))
            g_flagClearHandlers[i](obj, (unsigned short)i);
    }
}
